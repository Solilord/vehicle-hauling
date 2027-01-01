# Build Vehicle Hauling

Use Windows x64, PowerShell 7.2+ and Python 3.11+ with pip.

```powershell
.\Setup.ps1
.\Setup.ps1 -Zig 'D:\Tools\zig.exe' -Sdk 'D:\Tools\VISE-0.8.0\sdk'
```

The first command downloads the verified Zig 0.14.1 wheel and [VISE 0.8.0 source](https://github.com/letilav0/VISE/releases/tag/v0.8.0) to `build/`. The second uses local tools. Both run the offline tests and write `build/VehicleHauling.asi`. Nothing is installed. Run `python -m unittest discover -s tests` for the text catalog.

## Names

- `vehicle_hauling_v1` is exported so that `src/Conflict.h` can tell generations of this plugin from Enhanced Trucks.
- `gbw_benson_workshop_v1` is the interface SprayGate uses to reserve a truck. The name is part of that protocol and stays as in Enhanced Trucks.
- Enhanced Trucks is recognized by its file name, also as a VISE shadow copy, or by the workshop export. The check runs when the script starts and every two seconds, because plugins load in alphabetical order and can be hot loaded.

## Warning sound

The plugin plays `plugins/VehicleHauling-assets/ramp-warning.wav` if it is there, otherwise only the truck's own reversing sound. The file is made from game data, so never commit or publish it.

## Releases

There are no installer, packaging or workflow scripts. Those of Enhanced Trucks checked and replaced that mod's files, receipts and hashes. Keep game files, exports, logs and built files out of the repository.
