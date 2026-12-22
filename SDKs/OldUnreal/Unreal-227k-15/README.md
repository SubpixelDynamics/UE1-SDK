# Unreal Public Source Distribution

This is OldUnreal's updated version of the original Unreal Public Source
Distribution (PubSrc224v).

## What is included in this SDK?

* UnrealScript source code for the following original UPackages: Core, Editor,
  Engine, Fire, IpServer, Render, UBrowser, UDSDemo, UMenu, UPak, UWindow,
  UnrealI, UnrealShare. This source code is included merely for convenience as
  it can also be exported directly from the corresponding .u files.

* C++ headers and Windows .lib/resource files for native packages that were
  included in PubSrc224v: Core, Engine

* C++ headers and Windows .lib/resource files for native packages that were
  previously released by Ion Storm: Editor, IpDrv, Fire

* C++ headers and Windows .lib files required to build other packages:
  Render

* Full C++ source code for video renderers that were included in Unreal
  Tournament's PubSrc432: D3DDrv

* Full C++ source code for some of the audio drivers and video renderers
  developed for or contributed to the OldUnreal Community Patches: ALAudio
  (OldUnreal version), D3D8Drv (OldUnreal version) D3D9Drv (OldUnreal version),
  OpenGLDrv (OldUnreal version), XOpenGLDrv, and ICBINDx11Drv. Note that
  OldUnreal's D3D8Drv, D3D9Drv, and OpenGLDrv are based on Chris Dohnal's UTGLR
  Renderers.

* Full C++ source code for native packages that were included in PubSrc224v:
  Setup, Launch, UCC

* Full C++ source code for native packages that were included in OpenUT: SDLDrv
  (OldUnreal/UTPG version), SDLLaunch (OldUnreal/UTPG version)

* Full C++ source code for packages OldUnreal got permission to release:
  UnrealEd, Window, WinDrv

## What is not included in this SDK?

* C++ source code for core engine packages: Core, Engine, Editor, Fire, Render,
  IpDrv, UPak

* C++ source code for older audio drivers and renderers: Galaxy, SoftDrv,
  GlideDrv, MetalDrv, ...

## Building C++ packages included in the SDK

Before building, you should copy the contents of this repository into your
Unreal root folder. To build on Windows, you will need a fairly recent version
of Visual Studio (we recommend version 2022) with the CMake tools installed. On
Linux, you will need clang and CMake.

#### Windows

This SDK works for Windows 7 and up. To build the packages included in the SDK,
you should open a Visual Studio command prompt and run CMake as follows

```
cd /path/to/Unreal/

REM Configure the 32-bit build (This is very slow, but you only need to do this once)
cmake --preset msvc-x86

REM Run the 32-bit build
cmake --build --preset msvc-x86-release --target install --parallel 16

REM Configure the 64-bit build (This is very slow, but you only need to do this once)
cmake --preset msvc-x64-release

REM Run the 64-bit build
cmake --build --preset msvc-x64-release --target install --parallel 16
```

Note: our build system supports several other presets, but not all of them will work with the SDK.
To see available configure presets, you can run:
```
cmake --list-presets
```

To see available build presets, you should run:
```
cmake --build --list-presets
```

#### Linux

On Linux, we **highly** recommend that you use our build environment. You can
find the setup instructions in linux-build-environment.md. Once you've built and
launched our Docker container, the build process is very similar to the process
for Windows:

```
cd /path/to/Unreal
scripts/launch-docker-container.sh

echo Configure the build. This is very slow, but only needs to be done once
echo If you want to build for x86 or arm64, you should use the -cross- preset!
echo For x64, use linux-x64-release.
cmake --preset linux-x86-cross-release

echo Run the build
cmake --build --preset linux-x86-cross-release --target install --parallel 16
```

Several other configure and build presets are available. You can see them by running:
```
echo List all configure presets
cmake --list-presets

echo List all build presets
cmake --build --list-presets
```

## Building UnrealScript packages included in the SDK

The UnrealScript packages included in this SDK are core packages. They should
not be rebuilt, as doing so **WILL** break network compatibility.

## License/Copyright

See LICENSE.md