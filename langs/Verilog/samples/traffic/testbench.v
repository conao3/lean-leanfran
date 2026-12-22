module testbench;
    reg clk, rst_n, valid_in, request;
    wire red, amber, green;
    integer cycle, failures;
    reg [2:0] expected;

    controller dut (
        .clk(clk), .rst_n(rst_n), .init_state_light(2'd0), .init_state_timer(8'd0), .valid_in(valid_in),
        .request(request), .out_red(red), .out_amber(amber), .out_green(green)
    );

    always #5 clk = ~clk;

    initial begin
        clk = 0; rst_n = 0; valid_in = 0; request = 0; failures = 0;
        @(negedge clk);
        rst_n = 1;
        // The light ignores the request of cycle 0, whose input is not valid.
        for (cycle = 0; cycle < 10; cycle = cycle + 1) begin
            valid_in = cycle != 0;
            request = cycle < 2;
            #1;
            expected = cycle < 2 ? 3'b100 : cycle < 6 ? 3'b001 : cycle < 8 ? 3'b010 : 3'b100;
            $display("cycle %0d: red %b amber %b green %b", cycle, red, amber, green);
            if ({red, amber, green} !== expected) failures = failures + 1;
            @(negedge clk);
        end
        if (failures == 0) $display("traffic: passed");
        else $display("traffic: %0d failures", failures);
        $finish;
    end
endmodule
