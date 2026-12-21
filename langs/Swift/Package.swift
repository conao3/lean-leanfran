// swift-tools-version: 6.0
import PackageDescription

let package = Package(
    name: "leanfran-swift",
    products: [.library(name: "Leanfran", targets: ["Leanfran"]),
               .library(name: "LeanfranTesting", targets: ["LeanfranTesting"]),
               .executable(name: "leanfran-swift", targets: ["LeanfranCLI"])],
    targets: [.target(name: "Leanfran", exclude: ["lean"]),
              .target(name: "LeanfranTesting", dependencies: ["Leanfran"]),
              .executableTarget(name: "LeanfranCLI", dependencies: ["Leanfran"])]
)
