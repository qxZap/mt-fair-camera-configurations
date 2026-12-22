# Fair Camera Configurations

Motor Town's camera cycle has a view that hides the vehicle's body, so you can see straight through your own cab. Fair Camera Configurations removes it. Pressing C steps through third person, far third person and first person.

## What you get

- No see-through view on C: third person, far, first person.
- A game saved in the see-through view starts in first person instead.

## Good to know

- Only your own camera changes. Each player installs it for themselves; the server needs nothing.

Works on Motor Town 0.7.21.

## Install

Needs [Plugin Loader](https://github.com/qxZap/mt-plugin-loader) (`version.dll`) in
`MotorTown\Binaries\Win64\`. Put `mt_plugin_FairCameraConfigurations.dll` in `MotorTown\Binaries\Win64\plugins\`.

Settings are in MotorTown\Binaries\Win64\plugins\fair_camera_configurations.ini, created on first launch. Disabled=1 under [General] turns the plugin off.

## Build

`build.bat` (MSVC 2022, x64) writes `out\mt_plugin_FairCameraConfigurations.dll`.
