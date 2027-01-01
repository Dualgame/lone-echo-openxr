# Lone Echo for Quest 3, arm64 Android. port/android/build.sh configures and builds it.
# Sources are found by folder; the files of a platform are known by their names.
cmake_minimum_required(VERSION 3.22)
project(lone_echo_openxr_quest C CXX)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_EXTENSIONS ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
get_filename_component(ROOT ${CMAKE_CURRENT_SOURCE_DIR}/../.. ABSOLUTE)
set(LEQ_SDK ${ROOT}/build/quest/sdk CACHE PATH "what port/android/sdk.sh makes: DXVK, the OpenXR loader")
set(LEQ_WWISE ${ROOT}/sdk/wwise-2015.1.5-android CACHE PATH "your copy of Wwise 2015.1.5: include, and lib from Android arm64-v8a Release")
set(THIRD ${ROOT}/third_party)

file(GLOB_RECURSE LEQ_ALL CONFIGURE_DEPENDS ${ROOT}/src/engine/*.cpp ${ROOT}/src/game/*.cpp)
# PC and console platform files; their Android / Vulkan twins stand next to them (_android, _linux_android, _vk) or in port/src.
list(FILTER LEQ_ALL EXCLUDE REGEX "(_win7?|_win_xb1|_xb1|_dinput|_xinput|_d3d11|_x86)[_.]")
# The renderer keeps the D3D11 code of the PC build; DXVK (a D3D11 implementation on Vulkan, patches/android/dxvk.patch) carries it on the device.
file(GLOB LEQ_GS CONFIGURE_DEPENDS ${ROOT}/src/engine/libs/gs/*_win*.cpp ${ROOT}/src/engine/libs/gs/compute/*_win*.cpp)
# LEQ_VK: the native Vulkan renderer. The files with D3D11 calls stay out; *_vk.cpp and port/vk take their place, and port/vk/stubs.S everything
# that is not written yet: a weak function for each that logs its name once. The port's own D3D11 files (leq_ovr, leq_test ...) still link with DXVK.
option(LEQ_VK "native Vulkan renderer instead of D3D11 on DXVK" OFF)
if(LEQ_VK)
  list(FILTER LEQ_GS EXCLUDE REGEX "/(cgbuffer|cgdepthstencilstate|cgrasterizerstate|cgrendertargetallocator|cgs|cgstatecache|cgsurfacemanager|cgtextureresource)_win7\\.cpp$|/cgs_win_xb1\\.cpp$")
else()
  list(FILTER LEQ_ALL EXCLUDE REGEX "_vk\\.cpp$")
endif()
# Files with a Windows name and no Windows call
list(APPEND LEQ_ALL ${LEQ_GS} ${ROOT}/src/engine/libs/essentials/cmemory_win_xb1.cpp ${ROOT}/src/engine/libs/engine/cengineconfig_win_xb1.cpp
  ${ROOT}/src/engine/libs/os/utilities/csyssavedata_win.cpp ${ROOT}/src/engine/libs/os/utilities/csysservice_win.cpp ${ROOT}/src/engine/libs/os/utilities/csysusers_win.cpp
  ${ROOT}/src/engine/libs/os/input/csysmotion_win_xb1.cpp ${ROOT}/src/engine/libs/os/input/csysmotioncontroller_win_xb1.cpp ${ROOT}/src/engine/libs/os/input/csystouchpad_win_xb1.cpp
  ${ROOT}/src/engine/libs/os/network/csysnet_win_xb1.cpp ${ROOT}/src/engine/libs/os/network/csystcpip_win_xb1.cpp ${ROOT}/src/engine/libs/network/cwebsocket_win_ps4.cpp
  ${ROOT}/src/engine/libs/audio/wwise/cwwiseengine_win_xb1.cpp
  # LibOVR client code; port/src/leq_ovr.cpp gives it LibOVR over OpenXR
  ${ROOT}/src/engine/libs/vr/cvr_win.cpp)
file(GLOB_RECURSE LEQ_PORT CONFIGURE_DEPENDS ${ROOT}/port/src/*.cpp)
# Files with the engine's headers; the others use the C++ library and no engine header
set(LEQ_PORT_ENGINE ${LEQ_PORT})
list(FILTER LEQ_PORT_ENGINE INCLUDE REGEX "leq_(missing|game|gs_vendor|oodle|prof_engine|pieces|simplify)")
list(REMOVE_ITEM LEQ_PORT ${LEQ_PORT_ENGINE})

add_library(leq_flags INTERFACE)
# The processor of the Quest 3: six Cortex-A78C. The features are those that Android reports (/proc/cpuinfo); -mcpu would add pointer authentication, which it does not.
add_compile_options(-march=armv8.2-a+lse+rcpc+dotprod+fp16 -mtune=cortex-a78c -mno-outline-atomics)
foreach(d port/include port/android/include port/android/include/winsock src src/externals src/engine/libs src/game src/game/r14 src/game/r14net src/game/rx)
  target_include_directories(leq_flags INTERFACE ${ROOT}/${d})
endforeach()
target_include_directories(leq_flags SYSTEM INTERFACE ${THIRD}/sse2neon ${THIRD}/jansson-2.9 ${THIRD}/elephant/Include ${LEQ_WWISE}/include ${THIRD}/zlib ${THIRD}/imgui
  ${ROOT}/src/engine/libs/physics/tetgen ${LEQ_SDK}/dxvk/include/native ${LEQ_SDK}/dxvk/include/native/windows ${LEQ_SDK}/dxvk/include/native/directx)
target_include_directories(leq_flags INTERFACE ${ROOT}/build/tables)   # the number tables: tools/tables.py
target_compile_definitions(leq_flags INTERFACE LE_BUILD_QUEST3)
target_compile_options(leq_flags INTERFACE -w -fms-extensions -fno-strict-aliasing -fwrapv -fno-delete-null-pointer-checks -fno-strict-return "SHELL:-Xclang -fms-volatile" -fsigned-char -ffunction-sections -fdata-sections
  -ferror-limit=40 $<$<COMPILE_LANGUAGE:CXX>:-fno-exceptions -fno-rtti -fdelayed-template-parsing>)

set_source_files_properties(${ROOT}/src/engine/libs/io/cfiletypes.cpp PROPERTIES COMPILE_DEFINITIONS PlatformName_=win7)  # the folder of the PC data
add_library(leq_game OBJECT ${LEQ_ALL} ${LEQ_PORT_ENGINE})
target_link_libraries(leq_game PUBLIC leq_flags)
target_include_directories(leq_flags SYSTEM INTERFACE ${LEQ_SDK}/openxr/include ${THIRD})
set(LEQ_GLUE ${ANDROID_NDK}/sources/android/native_app_glue)
target_include_directories(leq_game PRIVATE ${LEQ_GLUE})
target_precompile_headers(leq_game PRIVATE ${ROOT}/port/include/leq_port.h)

add_library(leq_portlib OBJECT ${LEQ_PORT})
if(LEQ_VK)
  target_compile_definitions(leq_flags INTERFACE LEQ_VK)
  target_include_directories(leq_flags BEFORE INTERFACE ${ROOT}/port/vk/include)  # d3d11.h: the recorder in the place of the device context
  target_compile_definitions(leq_portlib PRIVATE LEQ_VK)
  enable_language(ASM)
  target_sources(leq_portlib PRIVATE ${ROOT}/port/vk/stubs.S ${ROOT}/port/vk/leq_vk_missing.cpp ${ROOT}/port/vk/leq_vk_device.cpp ${ROOT}/port/vk/leq_vk_frame.cpp ${ROOT}/port/vk/leq_vk_objects.cpp
    ${ROOT}/port/vk/leq_vk_states.cpp ${ROOT}/port/vk/leq_vk_shader.cpp ${ROOT}/port/vk/leq_vk_shaderfile.cpp ${ROOT}/port/vk/leq_vk_recorder.cpp)
  # The compiler DXBC -> SPIR-V, until the packages hold SPIR-V. DXVK carries it: port/android/sdk.sh clones, patches and builds both
  set(LEQ_DXBC ${LEQ_SDK}/dxvk/subprojects/dxbc-spirv CACHE PATH "source of dxbc-spirv")
  set(LEQ_DXBC_LIB ${LEQ_SDK}/dxvkbuild/subprojects/dxbc-spirv/libdxbc_spv.a CACHE FILEPATH "dxbc-spirv for arm64")
  set_source_files_properties(${ROOT}/port/vk/leq_vk_shader.cpp PROPERTIES INCLUDE_DIRECTORIES "${LEQ_DXBC};${LEQ_DXBC}/submodules/spirv_headers/include"
    COMPILE_DEFINITIONS "DXBC_SPV_ENABLE_SM5;DXBC_SPV_ENABLE_SM3;DXBC_SPV_ENABLE_SPIRV")
endif()
target_include_directories(leq_portlib PRIVATE ${ROOT}/port/include ${LEQ_GLUE} ${LEQ_SDK}/openxr/include
  ${LEQ_SDK}/dxvk/include/native ${LEQ_SDK}/dxvk/include/native/windows ${LEQ_SDK}/dxvk/include/native/directx)
target_compile_options(leq_portlib PRIVATE -O2 -std=c++17 -w -fms-extensions -fno-strict-aliasing -fsigned-char)

# Third-party code as source
enable_language(ASM)
add_library(leq_vendor STATIC ${THIRD}/zlib/adler32.c ${THIRD}/zlib/crc32.c ${THIRD}/zlib/inflate.c ${THIRD}/zlib/inftrees.c ${THIRD}/zlib/inffast.c
  ${THIRD}/zlib/uncompr.c ${THIRD}/zlib/zutil.c ${ROOT}/src/externals/lz4/lz4.c
  ${THIRD}/meshoptimizer/simplifier.cpp ${THIRD}/meshoptimizer/allocator.cpp ${THIRD}/meshoptimizer/vcacheoptimizer.cpp)
file(GLOB LEQ_JANSSON ${THIRD}/jansson/src/*.c)
add_library(leq_jansson STATIC ${LEQ_JANSSON})
target_include_directories(leq_jansson PRIVATE ${THIRD}/jansson-2.9)
target_compile_definitions(leq_jansson PRIVATE HAVE_STDINT_H HAVE_UNISTD_H HAVE_SYS_TIME_H HAVE_FCNTL_H HAVE_GETTIMEOFDAY HAVE_GETPID HAVE_OPEN HAVE_READ HAVE_CLOSE _strtoi64=strtoll)
file(GLOB LEQ_ELEPHANT ${THIRD}/elephant/Source/*.cpp ${THIRD}/elephant/Source/Android/*.cpp)
add_library(leq_elephant STATIC ${LEQ_ELEPHANT})
target_include_directories(leq_elephant PRIVATE ${THIRD}/elephant/Include ${THIRD}/elephant/Source)
target_compile_options(leq_elephant PRIVATE -w -fno-exceptions -fno-rtti)
add_library(leq_imgui STATIC ${THIRD}/imgui/imgui.cpp ${THIRD}/imgui/imgui_draw.cpp)
target_include_directories(leq_imgui PRIVATE ${THIRD}/imgui)
target_compile_options(leq_imgui PRIVATE -w)
file(GLOB_RECURSE LEQ_EMBREE ${ROOT}/src/externals/embree-1.0/*.cpp)
add_library(leq_embree STATIC ${LEQ_EMBREE})
target_link_libraries(leq_embree PRIVATE leq_flags)
target_include_directories(leq_embree PRIVATE ${ROOT}/src/externals/embree-1.0 ${ROOT}/src/externals/embree-1.0/common ${ROOT}/src/externals/embree-1.0/rtcore)
if(NOT LEQ_VK)
  target_sources(leq_game PRIVATE ${ROOT}/src/externals/directxtex_february_2016/ddstextureloader/ddstextureloader.cpp)
endif()

add_library(loneecho SHARED $<TARGET_OBJECTS:leq_game> $<TARGET_OBJECTS:leq_portlib> ${LEQ_GLUE}/android_native_app_glue.c)
set(LEQ_AK AkMusicEngine AkSoundEngine AkMemoryMgr AkStreamMgr AkVorbisDecoder AkSilenceSource AkSineSource AkToneSource AkPeakLimiterFX AkMatrixReverbFX
  AkParametricEQFX AkDelayFX AkExpanderFX AkFlangerFX AkCompressorFX AkGainFX AkMeterFX AkStereoDelayFX AkTremoloFX AkHarmonizerFX AkPitchShifterFX
  AkTimeStretchFX AkGuitarDistortionFX AkRoomVerbFX AkConvolutionReverbFX AkAudioInputSource AkSynthOne AkSoundSeedImpactFX AkSoundSeedWind AkSoundSeedWoosh
  McDSPFutzBoxFX McDSPLimiterFX)
list(TRANSFORM LEQ_AK PREPEND ${LEQ_WWISE}/lib/lib)
list(TRANSFORM LEQ_AK APPEND .a)
target_link_libraries(loneecho PRIVATE leq_game leq_vendor leq_jansson leq_elephant leq_imgui leq_embree -Wl,--start-group ${LEQ_AK} -Wl,--end-group
  ${LEQ_SDK}/lib/libdxvk_d3d11.so ${LEQ_SDK}/lib/libdxvk_dxgi.so ${LEQ_SDK}/lib/libopenxr_loader.so $<$<BOOL:${LEQ_VK}>:${LEQ_DXBC_LIB}> $<$<BOOL:${LEQ_VK}>:vulkan> android log OpenSLES EGL GLESv2 m dl)
target_link_options(loneecho PRIVATE -u ANativeActivity_onCreate -Wl,--no-undefined -Wl,--gc-sections -Wl,-z,muldefs -Wl,--error-limit=0 -Wl,--build-id
  -Wl,-Bsymbolic -Wl,--pack-dyn-relocs=relr -Wl,--use-android-relr-tags)  # -Bsymbolic: the calls of our own functions go straight there and not through a table

