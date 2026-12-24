cmake_minimum_required(VERSION 3.20)
project(leanfran_cpp VERSION 0.28.1 LANGUAGES CXX)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

file(GLOB LEANFRAN_CPP_RUNTIME_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_library(leanfran_cpp STATIC ${LEANFRAN_CPP_RUNTIME_SOURCES})
add_library(leanfran::cpp ALIAS leanfran_cpp)

target_compile_features(leanfran_cpp PUBLIC cxx_std_20)
set_target_properties(leanfran_cpp PROPERTIES
  CXX_STANDARD 20
  CXX_STANDARD_REQUIRED ON
  CXX_EXTENSIONS OFF
  EXPORT_NAME cpp
)

target_include_directories(leanfran_cpp
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang|AppleClang")
  target_compile_options(leanfran_cpp PRIVATE -ffp-contract=off)
endif()

add_library(leanfran_cpp_testing INTERFACE)
add_library(leanfran::testing ALIAS leanfran_cpp_testing)
target_link_libraries(leanfran_cpp_testing INTERFACE leanfran_cpp)
set_target_properties(leanfran_cpp_testing PROPERTIES EXPORT_NAME testing)

install(TARGETS leanfran_cpp leanfran_cpp_testing
  EXPORT leanfran_cpp_targets
  ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
  LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
  RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
)

install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/include/leanfran"
  DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
)

install(EXPORT leanfran_cpp_targets
  FILE leanfran_cpp-targets.cmake
  NAMESPACE leanfran::
  DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/leanfran_cpp"
)

configure_package_config_file(
  "${CMAKE_CURRENT_SOURCE_DIR}/cmake/leanfran-config.cmake.in"
  "${CMAKE_CURRENT_BINARY_DIR}/leanfran_cpp-config.cmake"
  INSTALL_DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/leanfran_cpp"
)

write_basic_package_version_file(
  "${CMAKE_CURRENT_BINARY_DIR}/leanfran_cpp-config-version.cmake"
  VERSION "${PROJECT_VERSION}"
  COMPATIBILITY SameMajorVersion
)

install(FILES
  "${CMAKE_CURRENT_BINARY_DIR}/leanfran_cpp-config.cmake"
  "${CMAKE_CURRENT_BINARY_DIR}/leanfran_cpp-config-version.cmake"
  DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/leanfran_cpp"
)

# The prefix of the pkg-config file is relative to the file, so `cmake --install --prefix` can change it. Only
# an absolute library directory, which does not move with the prefix, needs the configured one.
if(IS_ABSOLUTE "${CMAKE_INSTALL_LIBDIR}")
  set(LEANFRAN_PC_PREFIX "${CMAKE_INSTALL_PREFIX}")
  set(LEANFRAN_PC_LIBDIR "${CMAKE_INSTALL_LIBDIR}")
else()
  file(RELATIVE_PATH LEANFRAN_PC_PREFIX "/prefix/${CMAKE_INSTALL_LIBDIR}/pkgconfig" "/prefix")
  string(REGEX REPLACE "/$" "" LEANFRAN_PC_PREFIX "\${pcfiledir}/${LEANFRAN_PC_PREFIX}")
  set(LEANFRAN_PC_LIBDIR "\${prefix}/${CMAKE_INSTALL_LIBDIR}")
endif()
if(IS_ABSOLUTE "${CMAKE_INSTALL_INCLUDEDIR}")
  set(LEANFRAN_PC_INCLUDEDIR "${CMAKE_INSTALL_INCLUDEDIR}")
else()
  set(LEANFRAN_PC_INCLUDEDIR "\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}")
endif()
configure_file(
  "${CMAKE_CURRENT_SOURCE_DIR}/leanfran-cpp.pc.in"
  "${CMAKE_CURRENT_BINARY_DIR}/leanfran-cpp.pc"
  @ONLY
)

install(FILES "${CMAKE_CURRENT_BINARY_DIR}/leanfran-cpp.pc"
  DESTINATION "${CMAKE_INSTALL_LIBDIR}/pkgconfig"
)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../../LICENSE")
  install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/../../LICENSE"
    DESTINATION "${CMAKE_INSTALL_DOCDIR}"
  )
endif()
