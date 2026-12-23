int separators = 1'000'000 + 0x1p-3 + 1e+5 + .5e-1f + 0b1010'1010u; // 'comment' "quotes"
char quote = '\''; auto wide = L'"'; auto u8c = u8'a'; auto u16 = u"\"x"; auto u32 = U"y"_suffix;
/* block ' comment
   # if 0 */ auto s = u8"text // not a comment /* nor this */";
auto raw = R"(// not a comment
#if 0
/* " ' */ \
backslash at the end of the line stays)";
auto delimited = u8R"sixteen_chars_ok(a)" )sixteen_chars" )sixteen_chars_ok"sv;
auto spliced = "a\
b"; int na\
me = 1; // a comment that goes on \
int hidden;
auto notRaw = OR"(x)"; int R = 2; auto 変数 = "日本語"; int after = 3;
int digraph<:2:> = <% 1, 2 %>; bool b = a<::c>::d; x <<= 1; y->*z; p >>= q <=> r;
