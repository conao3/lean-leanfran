# maint/Elixir/test-boundaries.sh compiles the code that boundaries_test.exs calls.
build = Path.basename(System.get_env("MIX_BUILD_ROOT", "default"))
Code.prepend_path("test-out/#{build}/boundaries/ebin")
ExUnit.start()
