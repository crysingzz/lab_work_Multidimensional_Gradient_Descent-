#!/bin/sh
set -eu

project_dir=$(CDPATH= cd -- "$(dirname -- "$0")/../.." && pwd)
framework_dir=$(CDPATH= cd -- "$project_dir/../Eco.Framework" && pwd)
output_dir="$project_dir/BuildFiles/Mac/arm64/NativeRelease"
include_flags="-I$project_dir/SharedFiles -I$project_dir/HeaderFiles -isystem $framework_dir/Eco.Core1/SharedFiles -I$framework_dir/Eco.InterfaceBus1/SharedFiles -I$framework_dir/Eco.MemoryManager1/SharedFiles -I$framework_dir/Eco.FileSystemManagement1/SharedFiles -I$framework_dir/Eco.System1/SharedFiles"
common_flags="-arch arm64 -std=c89 -O2 -Wall -Wextra -Werror -fno-stack-protector -DECO_APPLE -DECO_AARCH64 -DECO_LIB -DUGUID_UTILITY"

case "$#:${1-}" in
    0:) modes="Events EventsNegative" ;;
    1:--animate) modes=EventsAnimation ;;
    *) echo "Usage: $0 [--animate]" >&2; exit 2 ;;
esac

sh "$project_dir/AssemblyFiles/Mac/build-native.sh"
client_src="$project_dir/UnitTestFiles/SourceFiles"
clang $common_flags $include_flags -c "$client_src/EcoLab1EventsFailures.c" -o "$output_dir/EcoLab1EventsFailures.o"
for mode in $modes; do
    case "$mode" in
        Events) flag= ;;
        EventsNegative) flag=-DLAB3_NEGATIVE_CONTROL ;;
        EventsAnimation) flag=-DLAB3_TERMINAL_ANIMATION ;;
    esac
    clang $common_flags $include_flags $flag -c "$client_src/EcoLab1Events.c" -o "$output_dir/EcoLab1$mode.o"
    clang -arch arm64 -o "$output_dir/EcoLab1$mode" "$output_dir/EcoLab1$mode.o" "$output_dir/EcoLab1EventsFailures.o" \
    "$output_dir/lib72A5C4F19CE74A6B8F1EEE6C9907DB59.a" \
    "$framework_dir/Eco.System1/BuildFiles/Mac/arm64/StaticRelease/lib00000000000000000000000053595333.a" \
    "$framework_dir/Eco.InterfaceBus1/BuildFiles/Mac/arm64/StaticRelease/lib00000000000000000000000042757331.a" \
    "$framework_dir/Eco.MemoryManager1/BuildFiles/Mac/arm64/StaticRelease/lib0000000000000000000000004D656D31.a" \
    "$framework_dir/Eco.FileSystemManagement1/BuildFiles/Mac/arm64/StaticRelease/lib00000000000000000000000046534D31.a"
done

demo_dir=$(mktemp -d "$output_dir/events.XXXXXX")
trap '
    rm -f "$demo_dir/Lab3-events.txt"
    if [ -d "$demo_dir/blocked" ]; then
        rmdir "$demo_dir/blocked/Lab3-events.txt" "$demo_dir/blocked"
    fi
    rmdir "$demo_dir"
' EXIT
cd "$demo_dir"

if [ "$modes" = EventsAnimation ]; then
    "$output_dir/EcoLab1EventsAnimation"
    frame_break=$(printf '\f')
    frame=
    played=0
    while IFS= read -r line; do
        if [ "$line" != "$frame_break" ]; then
            frame="$frame$line
"
            continue
        fi
        if [ -t 1 ] && [ "${TERM:-dumb}" != dumb ]; then
            if [ "$played" -ne 0 ]; then
                sleep 0.85
            fi
            printf '\033[H\033[2J'
        fi
        printf '%s' "$frame"
        frame=
        played=1
    done < Lab3-events.txt
    exit 0
fi

mkdir -p blocked/Lab3-events.txt
"$output_dir/EcoLab1Events"
cat Lab3-events.txt

status=0
(cd blocked && "$output_dir/EcoLab1Events") || status=$?
if [ "$status" -ne 135 ]; then
    echo "Output failure returned $status, expected 135" >&2
    exit 1
fi
echo LAB3_OUTPUT_ERROR_OK

status=0
(cd blocked && "$output_dir/EcoLab1EventsNegative") || status=$?
if [ "$status" -ne 73 ]; then
    echo "Negative control returned $status, expected 73" >&2
    exit 1
fi
echo LAB3_NEGATIVE_CONTROL_OK
echo LAB3_EVENTS_OK
