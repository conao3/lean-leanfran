# Sourced by maint/test-csimp.sh in a fresh temporary project.
export LEANFRAN_RUBY_LIB="$root/langs/Ruby/lib"
sample="$root/langs/Ruby/samples/verified-clamp"
cp "$sample"/{leanfran.toml,main.rb} .
cp "$sample"/lean/Proofs/Pricing.lean lean/Proofs/
expect 0 sync
if grep -q 'RT.bridge' _lean/facts.rb; then fail 'unproved replacement'; fi
expect 0 check --require proved
grep -Fq 'RT.bridge("Pricing.clamp"' _lean/facts.rb || fail 'missing proved replacement'
ruby -I "$LEANFRAN_RUBY_LIB" -r./_lean/facts <<'RUBY'
block = Leanfran::Blocks.const_get(Leanfran::Blocks.constants.first)
begin
  block.facts_twice(5)
  raise 'unloaded host'
rescue NameError => e
  raise unless e.message.include?('unloaded Ruby model')
end
class Parent
  def self.clamp = 0
end
class Child < Parent; end
begin
  Leanfran::Verify.host('Child.clamp')
  raise 'inherited method'
rescue NameError
end
require_relative 'main'
raise unless Pricing.check_model
def Pricing.clamp(x, _lo, _hi) = x + 42
raise unless block.facts_twice(5) == 94
raise if Pricing.check_model
Pricing.model :clamp, refines: "facts.clamp", params: { x: :int8, lo: :int, hi: :int }, returns: :int
raise unless block.facts_twice(128) == 200
def Pricing.clamp(*) = raise('host exception')
begin
  block.facts_twice(5)
  raise 'unexpected fallback'
rescue RuntimeError => e
  raise unless e.message == 'host exception'
end
def Pricing.clamp(*) = -1
begin
  Leanfran::RT.bridge('Pricing.clamp', nil, [[[:int], :borrow]] * 3, [:nat], [1, 2, 3])
  raise 'negative Nat'
rescue Leanfran::ValidationError
end
RUBY
sed -i 's/x < lo ? lo/x < lo ? x/' main.rb
expect 1 status
grep -Fq 'Pricing.clamp [refines]: stale' out || fail 'changed method'
expect 0 sync
if grep -q 'RT.bridge' _lean/facts.rb; then fail 'stale replacement'; fi
echo 'test-csimp.sh: ruby passed'
exit 0
