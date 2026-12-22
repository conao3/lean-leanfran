"""Write a testbench that replays the lines of verilog-oracle on generated modules.

usage: testbench.py verilator|icarus <output directory> <summary>...
"""

import json
import sys
from pathlib import Path


def modules(summaries):
    for summary in summaries:
        for job in json.loads(Path(summary).read_text()):
            yield from job["data"]["modules"]


def split(module):
    ports = [p for p in module["ports"] if p["name"] != "clk"]
    inputs = [p for p in ports if p["direction"] == "input"]
    outputs = [p for p in ports if p["direction"] == "output"]
    return inputs, outputs


def connect(ports, bus):
    """Connect the ports to consecutive bits of a bus of at least 96 bits, which Verilator stores as words."""
    connections, offset = [], 0
    for port in ports:
        end = offset + port["width"] - 1
        connections.append(f".{port['name']}({bus}[{end}:{offset}])")
        offset = end + 1
    return connections, max(offset, 96)


def verilator(directory, entries):
    ports, instances, table = [], [], []
    for i, module in enumerate(entries):
        inputs, outputs = split(module)
        clocked = module["kind"] == "sequential"
        ins, in_width = connect(inputs, f"in{i}")
        outs, out_width = connect(outputs, f"out{i}")
        ports += [
            f"input wire clk{i}",
            f"input wire [{in_width - 1}:0] in{i}",
            f"output wire [{out_width - 1}:0] out{i}",
        ]
        used = sum(p["width"] for p in outputs)
        if used < out_width:
            instances.append(f"    assign out{i}[{out_width - 1}:{used}] = 0;")
        clock = [f".clk(clk{i})"] if clocked else []
        instances.append(
            f"    {module['name']} m{i} ({', '.join(clock + ins + outs)});"
        )

        def widths(ports):
            return "{" + ", ".join(str(p["width"]) for p in ports) + "}"

        table.append(
            f'        {{"{module["name"]}", {{&top.clk{i}, top.in{i}.data(), top.out{i}.data(), '
            f"{str(clocked).lower()}, {widths(inputs)}, {widths(outputs)}}}}},"
        )
    top = (
        "module top (\n    "
        + ",\n    ".join(ports)
        + "\n);\n"
        + "\n".join(instances)
        + "\nendmodule\n"
    )
    (directory / "top.v").write_text(top)
    (directory / "main.cpp").write_text(
        """#include "Vtop.h"
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

struct Module {
    CData* clock;
    EData* in;
    EData* out;
    bool clocked;
    std::vector<int> inputs, outputs;
};

static void store(EData* bus, int offset, int width, const std::string& hex) {
    for (int i = 0; i < width; ++i) {
        int digit = static_cast<int>(hex.size()) - 1 - i / 4;
        int value = digit < 0 ? 0 : std::stoi(hex.substr(digit, 1), nullptr, 16);
        int bit = offset + i;
        bus[bit / 32] = (bus[bit / 32] & ~(1u << (bit % 32))) | (((value >> (i % 4)) & 1u) << (bit % 32));
    }
}

static std::string load(const EData* bus, int offset, int width) {
    std::string hex;
    for (int low = (width - 1) / 4 * 4; low >= 0; low -= 4) {
        int value = 0;
        for (int i = 0; i < 4 && low + i < width; ++i) {
            int bit = offset + low + i;
            value |= ((bus[bit / 32] >> (bit % 32)) & 1) << i;
        }
        if (value || !hex.empty() || low == 0) hex += "0123456789abcdef"[value];
    }
    return hex;
}

int main() {
    Vtop top;
    std::unordered_map<std::string, Module> modules = {
"""
        + "\n".join(table)
        + """
    };
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream words(line);
        std::string name, counts, word;
        words >> name >> counts;
        const Module& module = modules.at(name);
        std::cout << name << ' ' << counts;
        int offset = 0;
        for (int width : module.inputs) {
            words >> word;
            store(module.in, offset, width, word);
            offset += width;
            std::cout << ' ' << word;
        }
        top.eval();
        offset = 0;
        for (int width : module.outputs) {
            std::cout << ' ' << (counts == "1" ? load(module.out, offset, width) : "0");
            offset += width;
        }
        std::cout << '\\n';
        if (module.clocked) {
            *module.clock = 1;
            top.eval();
            *module.clock = 0;
            top.eval();
        }
    }
    top.final();
}
"""
    )


def icarus(directory, entries):
    out = [
        "module testbench;",
        "    integer file, fields, vectors, unknown, wrong;",
        "    reg counts;",
        "    initial begin vectors = 0; unknown = 0; wrong = 0; end",
    ]
    steps = []
    for i, module in enumerate(entries):
        inputs, outputs = split(module)
        clocked = module["kind"] == "sequential"
        connections = []
        if clocked:
            out.append(f"    reg clk{i} = 0;")
            connections.append(f".clk(clk{i})")
        for j, port in enumerate(inputs):
            out.append(f"    reg [{port['width'] - 1}:0] in{i}_{j};")
            connections.append(f".{port['name']}(in{i}_{j})")
        for j, port in enumerate(outputs):
            out.append(f"    wire [{port['width'] - 1}:0] out{i}_{j};")
            out.append(f"    reg [{port['width'] - 1}:0] expected{i}_{j};")
            connections.append(f".{port['name']}(out{i}_{j})")
        out.append(f"    {module['name']} m{i} ({', '.join(connections)});")
        targets = [f"in{i}_{j}" for j in range(len(inputs))] + [
            f"expected{i}_{j}" for j in range(len(outputs))
        ]
        form = " ".join(["%h"] * (1 + len(targets)))
        steps += [
            f'        file = $fopen("{directory}/{module["name"]}.vectors", "r");',
            f'        fields = $fscanf(file, "{form}\\n", counts, {", ".join(targets)});',
            f"        while (fields == {1 + len(targets)}) begin",
            "            #1;",
            "            if (counts) begin",
            "                vectors = vectors + 1;",
        ]
        for j, port in enumerate(outputs):
            where = f'"{module["name"]}.{port["name"]}"'
            steps += [
                f"                if (^out{i}_{j} === 1'bx) begin",
                f'                    unknown = unknown + 1; $display("%s is %b", {where}, out{i}_{j});',
                f"                end else if (out{i}_{j} !== expected{i}_{j}) begin",
                f'                    wrong = wrong + 1; $display("%s is %h, expected %h", {where}, out{i}_{j}, expected{i}_{j});',
                "                end",
            ]
        steps.append("            end")
        if clocked:
            steps.append(f"            clk{i} = 1; #1; clk{i} = 0; #1;")
        steps += [
            f'            fields = $fscanf(file, "{form}\\n", counts, {", ".join(targets)});',
            "        end",
            "        $fclose(file);",
        ]
    out += ["    initial begin", "        #1;", *steps]
    out += [
        '        $display("vectors %0d unknown %0d wrong %0d", vectors, unknown, wrong);',
        "        $finish;",
        "    end",
        "endmodule",
    ]
    (directory / "testbench.v").write_text("\n".join(out) + "\n")


def main():
    kind, directory, *summaries = sys.argv[1:]
    write = {"verilator": verilator, "icarus": icarus}[kind]
    write(Path(directory), list(modules(summaries)))


main()
