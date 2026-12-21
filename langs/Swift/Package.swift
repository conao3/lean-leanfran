// swift-tools-version: 6.0
import PackageDescription

let package = Package(
    name: "leanfran-swift",
    products: [.library(name: "Leanfran", targets: ["Leanfran"])],
    targets: [.target(name: "Leanfran")]
)
