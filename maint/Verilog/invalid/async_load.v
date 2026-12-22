module async_load (
    input wire clk,
    input wire rst_n,
    input wire [3:0] init_state,
    input wire [3:0] d,
    output reg [3:0] q
);
    always @(posedge clk or negedge rst_n)
        if (!rst_n) q <= init_state;
        else q <= d;
endmodule
