<img src="docs/brand/banner.svg" width="100%" alt="Vehicle Hauling">

# Vehicle Hauling

Load, tie down and haul cars on the trucks of GTA VI story mode.

**Based on [Enhanced Trucks](https://github.com/GrandBirdWatch/enhanced-trucks) by GrandBirdWatch, changed from 2027-01-01.** This is a separate mod and not supported by GrandBirdWatch. Please report problems here, not there. What changed is in [CHANGELOG.md](CHANGELOG.md).

Needs GTA VI 1.0.2.1 on 64-bit Windows with [VISE](https://github.com/letilav0/VISE/releases).

## Do not run it together with Enhanced Trucks

Both mods use the same parts of the game. If Enhanced Trucks is loaded, Vehicle Hauling stays off and writes a line to `vise.log`. Keep only one of the two in the `plugins` folder.

## Install

Back up your saves. Download the ZIP from [Releases](https://github.com/Solilord/vehicle-hauling/releases). Close the game, copy `VehicleHauling.asi` from it into the VISE `plugins` folder and remove `EnhancedTrucks.asi` from it. To uninstall, unload your truck, close the game and delete the file.

## Loading a car

| Body | How the car gets up | How it is held |
| --- | --- | --- |
| Sliding bed | Lower the bed at a rear lever | Native hitch |
| Empty flat bed | Steel ramp at the rear lever, or with <kbd>U</kbd> in the truck's cab | Four straps |
| Empty box, open rear | Steel ramp, can be turned off in the settings | Four straps |
| MB2-10 bed with folding ramps | Its own ramps | Four straps |
| Open body with high walls | No ramp | |

The steel ramp slides out from under the deck, comes up to its edge and tips down to the road. Wait until it has stopped.

Park, drive the car on and stop. It is secured by itself. To unload, bring out the ramp first, it does not react from inside a car. Then get into the car. Off the sliding bed, press the button shown by the unhook prompt at the bottom right (D-pad right on a controller), then back down.

Trucks: '97 Benson and JoBuilt MB2-10 with any of these bodies. Mule, D7700, Yankee, Biff and Rubble with the sliding bed.

Checked in the game so far: the MB2-10 with steel ramp, straps and unhook prompt, and with the sliding bed. The other bodies and trucks have been tested less or not at all.

The mod also keeps the forklift pallet handling and the D7700 cherry picker controls of Enhanced Trucks.

## Settings

<kbd>F4</kbd> → Extensions & Custom Menus → Vehicle Hauling. Saved in `VehicleHauling.ini` next to the running game program. Without that menu, create the file yourself and restart the game.

| Menu | INI, section `[Modules]` | Default |
| --- | --- | --- |
| Enable mod | `Enabled` | 1 |
| Steel ramp on box bodies | `BoxRamp` | 1 |
| Steel ramp plate (1 full width, 2 truck width, 3 other sheet) | `RampPlate` | 1 |

With the box ramp off, a deployed ramp can still be stowed and a car in the box still gets a ramp to leave.

## Build

See [docs/DEVELOPMENT.md](docs/DEVELOPMENT.md).

## Credits

- **[GrandBirdWatch](https://github.com/GrandBirdWatch)** and the contributors of **[Enhanced Trucks](https://github.com/GrandBirdWatch/enhanced-trucks)**: the base of this mod. The sliding bed controls, the steel ramp, the forklift handling and the cherry picker controls come from there.
- **[letilav0](https://github.com/letilav0)** for [VISE](https://github.com/letilav0/VISE) and its SDK.
- **[ACDevkit](https://github.com/ACDevkit)** for [ViceHook](https://github.com/ACDevkit/ViceHook) and the authors of [ScriptHook VI NativeDB](https://github.com/modpapi/scripthook-vi).

Unofficial fan project, not affiliated with Rockstar Games or Take-Two. No game files are included.

## License

[GPL-3.0-only](LICENSE). Sources and notices are in [THIRD_PARTY.md](THIRD_PARTY.md).
