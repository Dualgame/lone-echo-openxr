# Lone Echo with OpenXR and Vulkan (experimental)

**Work in progress. Only a few things have been tested, and a lot is broken or missing.** Do not expect to play the game
through with this.

A port of the PC game **Lone Echo** (Ready At Dawn, 2017) to OpenXR and Vulkan, for PC and for Quest 3. It is built on
[lone-echo-decomp](https://github.com/Dualgame/lone-echo-decomp), the source that reproduces the shipped program byte for
byte. This repository changes that source, so **its program is not byte-identical to anything**. Use the other repository
for that.

**There are no game files here and no ready-made program.** You need your own copy of the PC game, for the Quest as well.

## Quest 3 next to the PC

Left the original PC game, right this port on a Quest 3 with its native Vulkan renderer: same camera, same graphics settings
(low, as the Quest needs them). The pictures are cut to the part that both show.

![The table on the bridge of the station, PC and Quest 3](docs/bridge-table.jpg)
![The bridge with the door to the galley, PC and Quest 3](docs/bridge-door.jpg)
![Window at the airlock, PC and Quest 3](docs/airlock-window.jpg)

These are stills of a stopped scene. In motion the station runs far below the rate of the headset, and the Quest loses some
fine detail, such as the floor grid in the first picture.

## State

| | PC | Quest 3 |
|---|---|---|
| start, menu, new game | works with a simulated headset | works |
| tutorial, station | single scenes | single scenes, 24 to 26 frames a second in the station |
| renderer | Direct3D 11 or Vulkan; same picture in nine test scenes | Direct3D 11 through DXVK; a native Vulkan renderer in progress |
| sound | not tested | none |
| real headset | **never tested** | yes |
| whole game | not tested | not tested |

The Quest column describes the working copy this repository was made from. From here the Quest app has been compiled, but it
has not run from here yet.

PC and Quest share the game code, the Vulkan renderer, the OpenXR layer and the shader file, so they live in one repository.

| folder | content |
|---|---|
| `src/` | the game and its engine, with the changes of the port; `*_vk.cpp` Vulkan, `*_android.cpp` Quest |
| `port/` | new code: `vk` (Vulkan), `src` (OpenXR and more), `win` (PC only), `android` (Quest only) |
| `config/`, `patches/`, `tools/` | the build |

## Build for PC

You need 64-bit Windows, Python 3.10 or later, and **old Microsoft compilers and SDKs that you must find yourself**. Put them
into `sdk/` as [lone-echo-decomp](https://github.com/Dualgame/lone-echo-decomp#what-you-need) describes, without
`LibOVR.lib`, but with `delayimp.lib` and `libconcrt.lib` from the folder of `libcmt.lib`.
[`config/inputs.sha256`](config/inputs.sha256) is the full list.

```
git clone https://github.com/Dualgame/lone-echo-openxr
cd lone-echo-openxr
python tools/build.py
```

The result is `build/bin/win7/lone_echo_openxr.exe` and `openxr_loader.dll`. Copy both into `bin\win7` of your game, next to
`loneecho.exe`. They replace nothing.

Check your copy of the game first. It has to be the final release:

```
python tools/convert.py --game "C:\path\to\ready-at-dawn-lone-echo" check
```

For Vulkan, make the shader file out of your copy and put `build/data/shaders.leqspv` next to the folder `_data`. This
needs [Visual Studio 2022 Build Tools](https://aka.ms/vs/17/release/vs_BuildTools.exe) with "Desktop development with C++".

```
python tools/convert.py --game "C:\path\to\ready-at-dawn-lone-echo" shaders
```

| option of the program | does |
|---|---|
| `-vulkan`, `-d3d11` | choose the renderer; also in the game's graphics settings |
| `-novr` | no headset, a flat window |

Start `lone_echo_openxr.exe`. VR needs an active OpenXR runtime. The game still asks the Meta app whether your account owns
it, as the original does.

The port keeps its saved games apart, in `_local\saves-openxr`. It shares the graphics settings with the original. It also
writes `leq.log` and, with Vulkan, `pipelines.vkcache` next to `_data`. Unlike the original it sends no crash reports.

## Build for Quest 3

See [port/android/README.md](port/android/README.md). It is harder to build than the PC version and less complete.

## Changes from lone-echo-decomp

`git remote add upstream https://github.com/Dualgame/lone-echo-decomp`, then `git diff upstream/main` shows the whole port.

## Legal

Unofficial, not connected with Ready At Dawn or Meta. The MIT licence covers the tools and documents only, not `src/`,
`port/`, `config/` and `patches/`. See [NOTICE.md](NOTICE.md).
