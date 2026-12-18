#!/bin/bash

# Usage: setup_build.sh {target} [meson setup options]
target=$1

case $target in
    arm)
        shift
        cd -- "$(dirname -- "$0")" || exit
        ./scripts/download_metroskrew.sh || exit
        exec meson setup build_arm -Dbuild_target=arm --cross-file meson/arm.ini "$@"
        ;;
    prospero)
        ./scripts/download_prospero_dependencies.sh
        meson setup build_$target -Dbuild_target=$target --cross-file $PS5_PAYLOAD_SDK/toolchain/prospero.ini
        ;;
    *)
        meson setup build_$target -Dbuild_target=$target
        ;;
esac
