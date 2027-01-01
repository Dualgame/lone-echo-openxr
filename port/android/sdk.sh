#!/usr/bin/env bash
# sdk.sh - builds DXVK 3.2.1 (with patches/android/dxvk.patch) and the OpenXR loader 1.1.65 for arm64 Android into build/quest/sdk.
# Needs git, cmake, ninja, meson, glslang and the NDK r26d (ANDROID_NDK). MESON and GLSLANG name others. Run "python3 tools/build.py fetch" first.
set -e
R=$(cd "$(dirname "$0")/../.." && pwd); S=${LEQ_SDK:-$R/build/quest/sdk}; B=${ANDROID_NDK:?the folder of the NDK r26d}/toolchains/llvm/prebuilt/linux-x86_64; mkdir -p "$S/lib"
if [ ! -d "$S/dxvk" ]; then
  rm -rf "$S/dxvk.new"                                              # of a run that failed
  git clone -q --depth 1 -b v3.2.1 --recurse-submodules --shallow-submodules https://github.com/doitsujin/dxvk "$S/dxvk.new"
  git -C "$S/dxvk.new" apply "$R/patches/android/dxvk.patch"
  cp "$R/third_party/dxbc-spirv/spirv/spirv_builder.cpp" "$S/dxvk.new/subprojects/dxbc-spirv/spirv/"   # the same commit, with our patch
  mv "$S/dxvk.new" "$S/dxvk"
fi
cat > "$S/cross.ini" <<I
[binaries]
c = '$B/bin/aarch64-linux-android29-clang'
cpp = '$B/bin/aarch64-linux-android29-clang++'
ar = '$B/bin/llvm-ar'
strip = '$B/bin/llvm-strip'
glslang = '${GLSLANG:-$(command -v glslang || command -v glslangValidator)}'
[built-in options]
cpp_link_args = ['-static-libstdc++', '-llog', '-landroid']
c_args = ['-march=armv8.2-a+lse+rcpc+dotprod+fp16', '-mtune=cortex-a78c', '-mno-outline-atomics']
cpp_args = ['-march=armv8.2-a+lse+rcpc+dotprod+fp16', '-mtune=cortex-a78c', '-mno-outline-atomics']
[host_machine]
system = 'android'
cpu_family = 'aarch64'
cpu = 'aarch64'
endian = 'little'
I
[ -f "$S/dxvkbuild/build.ninja" ] || ${MESON:-meson} setup "$S/dxvkbuild" "$S/dxvk" --cross-file "$S/cross.ini" --buildtype release -Denable_d3d8=false -Denable_d3d9=false -Denable_d3d10=false
ninja -C "$S/dxvkbuild"
find "$S/dxvkbuild/src" -name 'libdxvk_*.so' -exec cp {} "$S/lib/" \;
[ -d "$S/openxr" ] || git clone -q --depth 1 -b release-1.1.65 https://github.com/KhronosGroup/OpenXR-SDK "$S/openxr"
cmake -S "$S/openxr" -B "$S/xrbuild" -G Ninja -DCMAKE_TOOLCHAIN_FILE="$ANDROID_NDK/build/cmake/android.toolchain.cmake" -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-29 \
  -DANDROID_STL=c++_static -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTS=OFF -DBUILD_API_LAYERS=OFF -DBUILD_CONFORMANCE_TESTS=OFF -DDYNAMIC_LOADER=ON > /dev/null
ninja -C "$S/xrbuild" openxr_loader
find "$S/xrbuild" -name libopenxr_loader.so -exec cp {} "$S/lib/" \;
ls -l "$S/lib"
