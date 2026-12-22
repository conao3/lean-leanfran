# Checks the public functions of Contract.lean.
alias Compare, as: Api

invalid = fn path, function ->
  try do
    function.()
  rescue
    error in Leanfran.ValidationError -> ^path = error.path
  else
    _ -> raise "accepted invalid input at #{path}"
  end
end

huge = 10 ** 400
row = Api.Row.new(label: "🍎\0", active: true, count: huge, delta: -huge)
^row = Api.record(row)
^row = Api.Row.from_json!(Api.Row.to_json(row))
choice = Api.Choice.Row.new(value: row)
^choice = Api.variant(choice)
^choice = Api.Choice.from_json!(Api.Choice.to_json(choice))
:empty = Api.variant(:empty)
:empty = Api.Choice.from_json!(Api.Choice.to_json(:empty))
[[:none, {:some, 255}]] = Api.containers([[:none, {:some, 255}]])
invalid.("$.x[0][0].value", fn -> Api.containers([[{:some, 256}]]) end)
invalid.("$.x", fn -> Api.finite(256) end)
255 = Api.finite(255)
{max, min} = {2 ** 64 - 1, -(2 ** 63)}
{255, {-128, {^max, ^min}}} = Api.widths(255, -128, max, min)
{:some, {:some, 3}} = Api.alias_result(3)
{:some, :unit} = Api.optional_unit({:some, :unit})
:none = Api.optional_unit(:none)

for {x, json} <- [
      {:none, "{}"},
      {{:some, :none}, ~s({"value":{}})},
      {{:some, {:some, 0}}, ~s({"value":{"value":0}})}
    ] do
  patch = Api.Patch.new(value: x)
  ^x = Api.nested(x)
  ^patch = Api.patch_value(patch)
  text = ~s({"value":#{json}})
  ^text = Api.Patch.to_json(patch)
  ^patch = Api.Patch.from_json!(text)
end

invalid.("$.value", fn -> Api.Patch.from_json!("{}") end)
invalid.("$.value", fn -> Api.Patch.from_json!(~s({"value":null})) end)
invalid.("$.x", fn -> Api.refined(5) end)
4 = Api.refined(4)
ticket = Api.Ticket.new(count: 2, label: "é猫🌱")
^ticket = Api.checked(ticket)
^ticket = Api.Ticket.from_json!(Api.Ticket.to_json(ticket))
invalid.("$.short", fn -> Api.Ticket.new(count: 2, label: "abcd") end)

for {path, text} <- [
      {"$.allowed", ~S({"count":4,"label":"ok"})},
      {"$.count", ~S({"count":1,"co\u0075nt":2,"label":""})},
      {"$.label", ~S({"count":1,"label":"\ud800"})},
      {"$.count", ~S({"count":1e0,"label":""})},
      {"$.extra", ~S({"count":1,"label":"","extra":0})}
    ] do
  invalid.(path, fn -> Api.Ticket.from_json!(text) end)
end

bytes = Leanfran.Bytes.new(<<0, 255>>)
^bytes = Api.binary(bytes)
^huge = Api.basic(huge)
IO.puts(Api.Ticket.json_schema())
