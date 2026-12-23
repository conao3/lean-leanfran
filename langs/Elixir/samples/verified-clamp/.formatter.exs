[
  import_deps: [:leanfran],
  inputs: ["mix.exs" | Path.wildcard("{lib,test}/**/*.{ex,exs}")] -- Path.wildcard("lib/**/_lean/*.ex")
]
