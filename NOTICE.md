# Notice

This is an unofficial, experimental project. It is not made, approved or supported by Ready At Dawn, Meta or any other
company named here. All names and trademarks belong to their owners.

## src/, port/ and config/

`src/` is source code written again from the shipped program of the game Lone Echo, as published in
[lone-echo-decomp](https://github.com/Dualgame/lone-echo-decomp), with the changes of this port. The game, its design, its
texts and its name belong to their owners. **No licence is given for `src/`, `port/` and `config/`**: they are published
for study, preservation and interoperability, and nothing here allows you to distribute the game or a program built from it.

Constants, strings and small tables in `src/` were read from the shipped program; see the notice of lone-echo-decomp.
`config/game.json` holds SHA-256 values and the size of the game's files. No machine code of the game is in this repository,
and no asset. The screenshots in `docs/` show the game and belong to its owners; no licence is given for them.

## Ownership of the game

On PC the game asks the Meta app whether the account owns it. The port does not change that. The Quest has no such service,
so `src/engine/libs/os/csysmodule_android.cpp` answers in its place. All data comes from your own copy of the PC game, and
`tools/convert.py` only accepts a complete one.

## patches/

`python tools/build.py fetch` downloads the originals and their licences (`third_party/licenses/`) and applies the files in
`patches/`. A `.json` patch says which parts of the original to copy and holds only the text that is new. Each falls under
the licence of its library. **TetGen is free for private, research and educational use only**; commercial use needs the
permission of its author.

| library | version | licence | used for |
|---|---|---|---|
| zlib | 1.2.11 | zlib | library |
| Dear ImGui | 1.49, changed | MIT | library and headers |
| jansson | 76760011, changed; headers of 2.9 | MIT | library and headers |
| DirectXTex | February 2016, changed | MIT | library and two loaders |
| Elephant Memory Manager | commit b33a029c, changed back to 1.7.3 | MIT | library and headers |
| Embree | 1.1.0, changed back to 1.0 | Apache-2.0 | part of the source tree |
| TetGen | 1.4.3, changed | see above | part of the source tree |
| LZ4 | 1.7.5 | BSD-2-Clause | part of the source tree, converter |
| dxbc-spirv | commit 2ecf5bc9, changed | MIT | converter of the shaders |
| SPIR-V headers | commit c8ad050f | MIT | converter of the shaders |
| Vulkan headers | 1.4.370 | Apache-2.0 or MIT | headers |
| OpenXR headers and loader | 1.1.65 | Apache-2.0 or MIT | headers, `openxr_loader.dll` |
| sse2neon | 1.9.1 | MIT | Quest |
| meshoptimizer | 0.25 | MIT | Quest |
| DXVK | 3.2.1, changed (`patches/android/dxvk.patch`) | zlib | Quest, downloaded by `port/android/sdk.sh` |

Public data, downloaded as well: the HYG star database, version 3 (stars), and the coefficients that Habel, Mustata and
Wimmer offer with "Efficient Spherical Harmonics Lighting with the Preetham Skylight Model" (2008).

## Not in this repository

The Microsoft compiler and Windows SDKs, Wwise and NVAPI belong to their owners. You need your own copies under their
licences. AMD AGS, BugSplat and Oodle are DLLs of the game; `config/link.json` holds the names of the functions the program
calls.
