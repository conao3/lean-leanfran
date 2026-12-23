[
  import_deps: [:leanfran],
  inputs: ["mix.exs" | Path.wildcard("lib/**/*.{ex,exs}")] -- Path.wildcard("lib/**/_lean/*.ex")
]
