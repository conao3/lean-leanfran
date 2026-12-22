module testbench;
    reg clk, rst_n, en, request;
    wire red, amber, green, valid;
    integer cycle, failures;
    reg [2:0] expected;

    controller dut (
        .clk(clk), .rst_n(rst_n), .en(en), .request(request),
        .out_red(red), .out_amber(amber), .out_green(green), .valid_out(valid)
    );

    always #5 clk = ~clk;

    initial begin
        clk = 0; rst_n = 0; en = 1; request = 1; failures = 0;
        @(negedge clk);
        if ({red, amber, green, valid} !== 4'b0000) failures = failures + 1;
        rst_n = 1;
        // The light ignores the request of cycle 0, in which `en` is low. The lamps follow the phase by one cycle.
        for (cycle = 0; cycle < 10; cycle = cycle + 1) begin
            en = cycle != 0;
            request = cycle < 2;
            @(negedge clk);
            expected = cycle == 0 ? 3'b000 : cycle < 2 ? 3'b100 : cycle < 6 ? 3'b001 : cycle < 8 ? 3'b010 : 3'b100;
            $display("cycle %0d: red %b amber %b green %b valid %b", cycle, red, amber, green, valid);
            if ({red, amber, green} !== expected || valid !== en) failures = failures + 1;
        end
        if (failures == 0) $display("traffic: passed");
        else $display("traffic: %0d failures", failures);
        $finish;
    end
endmodule
