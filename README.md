Original Author:
Guillaume Plourde, gplourde@gmail.com

3ds Max 2022+ compatibility, Qt migration, project consolidation: 
Josef 'spacefrog' Wienerroither, spacefrog@frogsinspace.at


Changes
    Version bumped to 2026.12.02.0
    UI converted from Win32 to Qt (rollup and About dialog), requires 3ds Max 2018 or later.
    3ds Max 2017 support is dropped.
    Project restructure.
	3ds Max 2025-2027 SDK compatibility.
	3ds Max 2023 and 3ds Max 2024 builds added
    removed libfftw3f-3.dll dependency (now statically linked )
    Note: remove libfftw3f-3.dll from 3ds Max root folder ...

Build

    The Qt UI is built with the Qt version that ships with the 3ds Max SDK (maxsdk\Qt\<version>), the version per 3ds Max release is set in propertysheets\QtSetup.props.
    moc and uic are run from that Qt folder (propertysheets\QtBuildSteps.props), the generated files are written to src\Generated.
    The ADSK_3DSMAX_SDK_20XX environment variables must point to the maxsdk folder of the respective SDK.

Installation
    Copy hotOcean_Max_20XX.dlm to your <3ds Max>\plugins directory

Usage
Apply the Houdini_Ocean modifier to any mesh object. For best result use a plane object with over 100 heigth and width segments. The following properties are avialable,

    Resolution
    Size
    Wind speed
    Wave height
    Shortest wave
    Choppiness
    Wind direction
    Damp Reflection
    Wind Align
    Ocean depth
    Time
    Seed
    Interpolation
