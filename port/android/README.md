# Lone Echo on Quest 3 (experimental)

**Very much in progress:** no sound, 24 to 26 frames a second in the station where 72 are needed, the whole game never
played. A native Vulkan renderer is to replace DXVK and is not finished; `LEQ_VK=1` builds it.

The app cannot ask whether you own the game: the service that answers on a PC does not exist on the headset. You need
your own copy of the PC game all the same, because all data comes from it.

## You need

- your copy of the PC game, final release, and for the packages a Windows PC with Visual Studio 2022 Build Tools
- Linux or WSL with git, cmake, ninja, meson, glslang, curl, bsdtar (package `libarchive-tools`) and Java
- the Android NDK r26d, and build-tools and `android.jar` of API 32 from the Android SDK
- Wwise 2015.1.5 for Android: `include`, and `lib` from `Android_arm64-v8a/Release/lib`, in `sdk/wwise-2015.1.5-android/`.
  Audiokinetic may not offer this old version to everybody, and without it the game does not link.
- a Quest 3 or 3S in developer mode

## Steps

On Windows, in the folder of this repository:

```
python tools/convert.py --game "C:\path\to\ready-at-dawn-lone-echo" quest
python tools/convert.py --game "C:\path\to\ready-at-dawn-lone-echo" shaders
```

On Linux or WSL:

```
export ANDROID_NDK=... ANDROID_TOOLS=... ANDROID_JAR=...
python3 tools/build.py fetch
bash port/android/sdk.sh
bash port/android/build.sh
bash port/android/apk.sh
adb install -r build/quest/game/loneecho.apk
bash port/android/push_data.sh build/data /path/to/ready-at-dawn-lone-echo
```
