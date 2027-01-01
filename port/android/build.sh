#!/usr/bin/env bash
# build.sh [ninja arguments] - compiles the game for arm64 Android: build/quest/game/libloneecho.so.
#   LEQ_VK=1 build.sh     the native Vulkan renderer, in build/quest/game-vk
set -euo pipefail
R=$(cd "$(dirname "$0")/../.." && pwd); O=${LEQ_OUT:-$R/build/quest/game${LEQ_VK:+-vk}}
[ -f "$O/build.ninja" ] || cmake -S "$R/port/android" -B "$O" -G Ninja -DCMAKE_TOOLCHAIN_FILE="${ANDROID_NDK:?the folder of the NDK r26d}/build/cmake/android.toolchain.cmake" \
  -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-29 -DANDROID_STL=c++_static -DCMAKE_BUILD_TYPE=RelWithDebInfo ${LEQ_VK:+-DLEQ_VK=ON} ${LEQ_SDK:+-DLEQ_SDK="$LEQ_SDK"} ${LEQ_WWISE:+-DLEQ_WWISE="$LEQ_WWISE"}
ninja -C "$O" "$@"
