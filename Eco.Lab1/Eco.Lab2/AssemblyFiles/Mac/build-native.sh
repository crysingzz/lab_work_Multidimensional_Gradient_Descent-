#!/bin/sh
set -eu

project_dir=$(CDPATH= cd -- "$(dirname -- "$0")/../.." && pwd)
root_dir=$(CDPATH= cd -- "$project_dir/.." && pwd)
framework_dir="$root_dir/../Eco.Framework"
lab1_dir="$root_dir"
calculator_dir="$lab1_dir/DependenciesFiles/Eco.Calculators"
output_dir="$project_dir/BuildFiles/Mac/arm64/NativeRelease"
lab1_output_dir="$lab1_dir/BuildFiles/Mac/arm64/NativeRelease"
calculator_library="$calculator_dir/BuildFiles/Mac/arm64/NativeRelease/libEcoCalculators.a"
common_flags="-arch arm64 -std=c89 -O2 -Wall -Wextra -Werror -fno-stack-protector -DECO_APPLE -DECO_AARCH64 -DECO_LIB -DUGUID_UTILITY"
include_flags="-I$project_dir/SharedFiles -I$lab1_dir/SharedFiles -I$lab1_dir/HeaderFiles -I$calculator_dir/SharedFiles -I$calculator_dir/HeaderFiles -I$calculator_dir/UnitTestFiles/HeaderFiles -I$framework_dir/Eco.Core1/SharedFiles -I$framework_dir/Eco.InterfaceBus1/SharedFiles -I$framework_dir/Eco.MemoryManager1/SharedFiles -I$framework_dir/Eco.System1/SharedFiles"

sh "$lab1_dir/AssemblyFiles/Mac/build-native.sh"
mkdir -p "$output_dir"
clang $common_flags $include_flags -c "$project_dir/SourceFiles/CEcoLab2.c" \
    -o "$output_dir/CEcoLab2.o"
ar rcs "$output_dir/libEcoLab2.a" "$output_dir/CEcoLab2.o"
clang $common_flags $include_flags -c \
    "$project_dir/UnitTestFiles/SourceFiles/EcoLab2.c" \
    -o "$output_dir/EcoLab2Test.o"
clang $common_flags $include_flags -c \
    "$project_dir/UnitTestFiles/SourceFiles/EcoLab2Failures.c" \
    -o "$output_dir/EcoLab2Failures.o"
clang -arch arm64 -o "$output_dir/EcoLab2Test" "$output_dir/EcoLab2Test.o" \
    "$output_dir/EcoLab2Failures.o" \
    "$output_dir/libEcoLab2.a" \
    "$lab1_output_dir/lib72A5C4F19CE74A6B8F1EEE6C9907DB59.a" \
    "$calculator_library" \
    "$framework_dir/Eco.System1/BuildFiles/Mac/arm64/StaticRelease/lib00000000000000000000000053595333.a" \
    "$framework_dir/Eco.InterfaceBus1/BuildFiles/Mac/arm64/StaticRelease/lib00000000000000000000000042757331.a" \
    "$framework_dir/Eco.MemoryManager1/BuildFiles/Mac/arm64/StaticRelease/lib0000000000000000000000004D656D31.a" \
    "$framework_dir/Eco.FileSystemManagement1/BuildFiles/Mac/arm64/StaticRelease/lib00000000000000000000000046534D31.a"
"$output_dir/EcoLab2Test"
clang $common_flags $include_flags -DLAB2_NEGATIVE_CONTROL -c \
    "$project_dir/UnitTestFiles/SourceFiles/EcoLab2.c" \
    -o "$output_dir/EcoLab2Negative.o"
clang -arch arm64 -o "$output_dir/EcoLab2Negative" \
    "$output_dir/EcoLab2Negative.o" "$output_dir/EcoLab2Failures.o" \
    "$output_dir/libEcoLab2.a" \
    "$lab1_output_dir/lib72A5C4F19CE74A6B8F1EEE6C9907DB59.a" \
    "$calculator_library" \
    "$framework_dir/Eco.System1/BuildFiles/Mac/arm64/StaticRelease/lib00000000000000000000000053595333.a" \
    "$framework_dir/Eco.InterfaceBus1/BuildFiles/Mac/arm64/StaticRelease/lib00000000000000000000000042757331.a" \
    "$framework_dir/Eco.MemoryManager1/BuildFiles/Mac/arm64/StaticRelease/lib0000000000000000000000004D656D31.a" \
    "$framework_dir/Eco.FileSystemManagement1/BuildFiles/Mac/arm64/StaticRelease/lib00000000000000000000000046534D31.a"
if "$output_dir/EcoLab2Negative"; then
    printf '%s\n' 'LAB2_NEGATIVE_CONTROL_UNEXPECTED_SUCCESS'
    exit 1
fi
printf '%s\n' 'LAB2_NEGATIVE_CONTROL_FAILED_AS_EXPECTED'
printf '%s\n' 'LAB2_NATIVE_BUILD_AND_TEST_OK'
