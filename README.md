# HOT4MAX

Houdini Ocean Toolkit modifier for Autodesk 3ds Max.

**Original author:**
<br>Guillaume Plourde, gplourde@gmail.com

**3ds Max 2022+ compatibility, Qt migration, project consolidation:** 
<br>Josef 'spacefrog' Wienerroither, spacefrog@frogsinspace.at

## Changes

- Version bumped to 2026.12.03
- Removed Blitz dependency ( added small replacement implementation)
- Bumps FFTW from 3.3.10 -> 3.3.11
- UI converted from Win32 to Qt (rollup and About dialog), requires 3ds Max 2018 or later
- 3ds Max 2017 support is dropped
- Project restructure
- 3ds Max 2025-2027 SDK compatibility
- 3ds Max 2023 and 3ds Max 2024 builds added
- Removed the `libfftw3f-3.dll` dependency (FFTW is now statically linked)

> **Note:** remove `libfftw3f-3.dll` from the 3ds Max root folder if you used an older version.

## Build

- The Qt SDK version depends on the 3ds Max SDK version (`maxsdk\Qt\<version>`). The version per 3ds Max release is set in `propertysheets\QtSetup.props`.
- `moc` and `uic` are run from that Qt folder (`propertysheets\QtBuildSteps.props`), the generated files are written to `src\Generated`.
- The `ADSK_3DSMAX_SDK_20XX` environment variables must point to the `maxsdk` folder of the respective SDK.

## Installation

Copy `hotOcean_Max_20XX.dlm` to your `<3ds Max>\plugins` directory.

## Usage

Apply the **Houdini_Ocean** modifier to any mesh object. For best results use a plane object with more than 100 height and width segments.

The following properties are available:

- Resolution
- Size
- Wind Speed
- Wave Height
- Shortest Wave
- Choppiness
- Wind Direction
- Damp Reflections
- Wind Align
- Ocean Depth
- Time
- Seed
- Scale
- Interpolation
- Chop
- Foam
- Foam Scale
