#!/bin/sh
set -eu

project_dir=$(CDPATH= cd -- "$(dirname -- "$0")/../.." && pwd)
root_dir=$(CDPATH= cd -- "$project_dir/.." && pwd)
lab1_dir="$root_dir"
calculator_dir="$lab1_dir/DependenciesFiles/Eco.Calculators"

if rg -n '\[!output|\[!if' \
    "$calculator_dir/SourceFiles" "$calculator_dir/HeaderFiles" \
    "$calculator_dir/SharedFiles" "$calculator_dir/UnitTestFiles" \
    "$lab1_dir/SourceFiles" "$lab1_dir/HeaderFiles" \
    "$lab1_dir/SharedFiles" "$lab1_dir/UnitTestFiles" \
    "$project_dir/SourceFiles" "$project_dir/SharedFiles" \
    "$project_dir/UnitTestFiles"; then
    exit 1
fi
if rg -n '\b(malloc|free|realloc|calloc|memcpy|memmove|memset|strlen|printf|fprintf|sprintf|snprintf|sqrt|fabs|isnan|isfinite)[[:space:]]*\(' \
    "$calculator_dir/SourceFiles" "$lab1_dir/SourceFiles" \
    "$project_dir/SourceFiles"; then
    exit 1
fi
undefined_symbols=$(nm -u \
    "$calculator_dir/BuildFiles/Mac/arm64/NativeRelease/CEcoCalculators.o" \
    "$lab1_dir/BuildFiles/Mac/arm64/NativeRelease/CEcoVector.o" \
    "$lab1_dir/BuildFiles/Mac/arm64/NativeRelease/CEcoLab1.o" \
    "$lab1_dir/BuildFiles/Mac/arm64/NativeRelease/CEcoLab1Factory.o" \
    "$project_dir/BuildFiles/Mac/arm64/NativeRelease/CEcoLab2.o")
if printf '%s\n' "$undefined_symbols" | rg '(^|[[:space:]])_+(malloc|free|realloc|calloc|memcpy|memmove|memset|strlen|printf|fprintf|sprintf|snprintf|sqrt|fabs|isnan|isfinite|stack_chk_fail|stack_chk_guard)$'; then
    exit 1
fi
printf '%s\n' 'LAB2_COMPONENTS_NO_LIBC_OR_TEMPLATE_MARKERS_OK'
