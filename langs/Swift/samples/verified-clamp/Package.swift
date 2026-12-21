// swift-tools-version: 6.0
import PackageDescription

let package = Package(
  name: "Example",
  dependencies: [.package(name: "leanfran-swift", path: "../..")],
  targets: [
    .executableTarget(name: "Example", dependencies: [
      .product(name: "LeanfranTesting", package: "leanfran-swift"),
      .product(name: "Leanfran", package: "leanfran-swift")
    ])
  ])
