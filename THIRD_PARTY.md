# Sources and licenses

## Enhanced Trucks

Vehicle Hauling is a modified version of [Enhanced Trucks](https://github.com/GrandBirdWatch/enhanced-trucks) 0.9.67 by GrandBirdWatch, licensed under [GPL-3.0-only](LICENSE). Changed from 2027-01-01, see [CHANGELOG.md](CHANGELOG.md). Vehicle Hauling uses the same license.

## VISE and ViceHook

`src/SteelSpawn.h` follows the game task layout and lifetime handling of these projects:

- `core/src/object_spawn.cpp` and `plugins/vise-menu/src/scarlett_runtime.cpp` from [VISE 0.8.0](https://github.com/letilav0/VISE/tree/v0.8.0)
- `src/spawn.cpp` from [ACDevkit/ViceHook](https://github.com/ACDevkit/ViceHook/blob/main/src/spawn.cpp)

The mod menu page follows the [VISE SDK custom menu example](https://github.com/letilav0/VISE/blob/v0.8.0/sdk/examples/custom_menu_plugin.cpp). The plugin calls the game through VISE and needs no separate ViceHook.

Native signatures reference [ScriptHook VI NativeDB](https://github.com/modpapi/scripthook-vi) under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/).

## Game resources

The optional reversing beep and the optional wide basket are made from the player's own game files. They belong to their owners, are not covered by the code license and are not part of this repository.

## MIT License

Copyright (c) 2026 letilav0

Copyright (c) 2026 Ethan Aldrich

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
