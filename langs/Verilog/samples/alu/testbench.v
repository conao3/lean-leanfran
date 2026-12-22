module testbench;
    reg [2:0] op;
    reg [15:0] a, b;
    wire [15:0] value;
    wire zero, negative;
    integer failures;

    alu dut (.op(op), .a(a), .b(b), .out_value(value), .out_flags_zero(zero), .out_flags_negative(negative));

    task check(input [2:0] code, input [15:0] x, input [15:0] y, input [15:0] expected);
        begin
            op = code; a = x; b = y; #1;
            $display("op %0d: %h %h -> %h zero %b negative %b", op, a, b, value, zero, negative);
            if (value !== expected || zero !== (expected == 0) || negative !== expected[15])
                failures = failures + 1;
        end
    endtask

    initial begin
        failures = 0;
        check(0, 16'hffff, 16'h0002, 16'h0001);
        check(1, 16'h1234, 16'h1234, 16'h0000);
        check(2, 16'hf0f0, 16'h3333, 16'h3030);
        check(3, 16'hf0f0, 16'hffff, 16'h0f0f);
        check(4, 16'h0003, 16'h000f, 16'h8000);
        check(5, 16'h8000, 16'h0004, 16'hf800);
        if (failures == 0) $display("alu: passed");
        else $display("alu: %0d failures", failures);
        $finish;
    end
endmodule
