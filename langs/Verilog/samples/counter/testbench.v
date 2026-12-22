module testbench;
    reg clk, rst_n, en, clear;
    reg [7:0] step;
    wire [7:0] count;
    wire saturated, valid;
    integer failures;

    counter dut (
        .clk(clk), .rst_n(rst_n), .en(en), .x_step(step), .x_clear(clear),
        .out_count(count), .out_saturated(saturated), .valid_out(valid)
    );

    task cycle(input r, input e, input [7:0] s, input c, input [7:0] expected, input limited, input ready);
        begin
            rst_n = r; en = e; step = s; clear = c;
            #5 clk = 1;
            #1;
            $display("rst_n %b en %b step %0d clear %b -> count %0d saturated %b valid %b",
                rst_n, en, step, clear, count, saturated, valid);
            if (count !== expected || saturated !== limited || valid !== ready) failures = failures + 1;
            #4 clk = 0;
        end
    endtask

    initial begin
        clk = 0; failures = 0;
        cycle(0, 1, 8'd9, 0, 8'd0, 0, 0);
        cycle(1, 1, 8'd200, 0, 8'd200, 0, 1);
        cycle(1, 0, 8'd200, 0, 8'd200, 0, 0);
        cycle(1, 1, 8'd55, 0, 8'd255, 0, 1);
        cycle(1, 1, 8'd1, 0, 8'd255, 1, 1);
        cycle(1, 1, 8'd0, 0, 8'd255, 1, 1);
        cycle(1, 1, 8'd7, 1, 8'd0, 0, 1);
        cycle(1, 1, 8'd7, 0, 8'd7, 0, 1);
        cycle(0, 0, 8'd7, 0, 8'd0, 0, 0);
        if (failures == 0) $display("counter: passed");
        else $display("counter: %0d failures", failures);
        $finish;
    end
endmodule
