// swift-tools-version: 6.0
import PackageDescription

let package = Package(
    name: "leanfran-swift",
    products: [.library(name: "Leanfran", targets: ["Leanfran"]),
               .executable(name: "leanfran-swift", targets: ["LeanfranCLI"])],
    targets: [.target(name: "Leanfran"),
              .executableTarget(name: "LeanfranCLI", dependencies: ["Leanfran"])]
)
