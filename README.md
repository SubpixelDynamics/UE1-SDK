# UE1 SDK

Private CI dependencies for Unreal Engine 1 native renderers.
See the [version and source index](SDKs/INDEX.md) for 34 SDK variants,
source revisions, original package names and SHA-256 digests.

## Choosing a dependency

Use `SDKs/<collection>/<game>-<version>` as the include and library root.
For example, `SDKs/Archive/DeusEx-1112f` supplies `Core/Inc`, `Engine/Inc`,
`Core/Lib/Core.lib` and `Engine/Lib/Engine.lib`. Keep those four paths
within a single variant. OldUnreal 227k-15 adds an architecture directory
under each Lib directory, such as `Core/Lib/x86`.

| Collection | Contents |
| --- | --- |
| Archive | Historical packages from the mirror's original ZIPs |
| Hanfling | Rune 1.00 and four game-specific header and library packages |
| Upstream | Four snapshots from the UE1-sdks `official` branch |
| VS2008 | Modified Core and Engine sets from the historical mirror |
| Modern | Compiler adaptations from UE1-sdks, including experimental DS9 support |
| OldUnreal | Windows 227k build 15 SDK |

Versions identify packages. A suffix of `5020fc3` identifies a source
revision where the game build is uncertain. Even matching renderer headers
can have different import libraries, as in Harry Potter 1 and 2.
The snapshots retain native headers, inline includes, library files,
module definitions and accompanying notes. Deus Ex loose libraries are
grouped by module. The collection excludes game installations and SDK ZIPs.

## Existing CIFDrv targets

Checkout directly into the renderer's SDK directory. Its response files expect
Unreal226 and UT432 to contain Core and Engine, with Inc and Lib under each.
Unreal225 supplies the 225f render device declaration and Engine import
library. Search Unreal225/Engine/Inc before Unreal226/Engine/Inc and use
the Unreal226 Core headers and library. All targets use DirectX/ddraw.h. No ATI SDK,
game executables, runtime DLLs or game assets are included.

## Checks

From this checkout in a Windows command prompt, with Python 3 on PATH and
a sibling VC6-SP6 checkout, run

```bat
python ci\verify.py
call ci\test.cmd ..\VC6-SP6
```

The test checks both manifests and compiles 17 x86 DLLs covering the three
existing targets plus Archive, Hanfling and Upstream. Klingon Honor Guard
uses ANSI. Archive/UnrealGold-226 uses the existing Unreal226 headers as a
fallback for the missing ULevelSummary.h. Each DLL references Core and
Engine symbols and is never loaded. These checks establish linkability only.
The other collections receive file verification only.

## GitHub Actions

Pushes to main verify files.sha256 without a cross-repository credential.
For the additional compile job, host both repositories privately under the
same GitHub owner. Name the compiler repository VC6-SP6. In UE1-SDK add
an Actions secret named VC6_READ_TOKEN with read-only Contents access to
VC6-SP6 only. Run the validation workflow manually on main. The compiler
revision is pinned in the workflow. A missing secret fails the compile job.

Restrict workflow changes to trusted maintainers. The jobs do not upload
artifacts or cache dependencies. Pin consuming projects to a reviewed commit.

## Provenance

The original top-level dependencies match the SDK tree used by CIFDrv 2.3.21. The source archives
match [the historical mirror](https://github.com/kosumosu/unreal-headers-and-libs/tree/b6a8396b130c529a2902a256a007de2b789e3f93/_origSource).
The SHA-256 digests below identify the input ZIPs, which are excluded here.

| Archive | SHA-256 |
| --- | --- |
| UnrealPubSrc224v.zip | 997cf4aeafc0d3ceec6cf5d6d90b013bfeb45c0e03a989414a0bb1622d5474e1 |
| UnrealGoldPubSrc.zip | f15a71cfb9d3e556766f6900697344350d1936c953245670e79fa3308403fc91 |
| ut432pubsrc.zip | bb4b1284673cb435dea6cef0158a8a49f2d9c8907138e81153306bdc44cc7395 |
| DxHeaders.zip | e720b0f072b49f25f6b59a8f3569c66c856564300efe11fdcbeb6e68ef3eb151 |

Unreal225 uses UnRenDev.h and Engine.lib from UnrealPubSrc224v.zip.
UnRender.h is a byte copy of the Unreal226 header so its quoted include
selects the adjacent older device declaration. The 224v Core library
requires ConditionalDestroy, which the 225f runtime does not export.

Unreal Gold references Engine/Inc/ULevelSummary.h but omits it. The copy here
matches UT432 and DxHeaders.zip. Unreal226 Core/Inc/UnCoreNet.h and
Engine/Inc/Engine.h differ from the archive only in line termination.
The DirectDraw header comes from DirectX6/Inc in DxHeaders.zip.

Epic's public source readmes are preserved in notices. The retail licence
terms and non-commercial restrictions apply. Microsoft retains rights to
the DirectX header. Keep dependencies private and out of release artifacts.
This snapshot grants no additional rights.
