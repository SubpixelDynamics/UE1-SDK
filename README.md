# UE1 SDK

Private development dependencies for Unreal Gold 226 and Unreal Tournament 432.
Checkout directly into the renderer's SDK directory. Its response files expect
Unreal226 and UT432 to contain Core and Engine, with Inc and Lib under each.
DirectX contains the DirectX 6 ddraw.h used by both builds. No ATI SDK,
game executables, runtime DLLs or game assets are included.

## Checks

From this checkout in a Windows command prompt, with Python 3 on PATH and
a sibling VC6-SP6 checkout, run

```bat
python ci\verify.py
call ci\test.cmd ..\VC6-SP6
```

The test checks both manifests and compiles two x86 DLLs. Each imports a Core
and an Engine symbol. The DLLs are link tests only and are never loaded.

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

The payload matches the SDK tree used by CIFDrv 2.3.21. The source archives
match [the historical mirror](https://github.com/kosumosu/unreal-headers-and-libs/tree/b6a8396b130c529a2902a256a007de2b789e3f93/_origSource).
The SHA-256 digests below identify the input ZIPs, which are excluded here.

| Archive | SHA-256 |
| --- | --- |
| UnrealGoldPubSrc.zip | f15a71cfb9d3e556766f6900697344350d1936c953245670e79fa3308403fc91 |
| ut432pubsrc.zip | bb4b1284673cb435dea6cef0158a8a49f2d9c8907138e81153306bdc44cc7395 |
| DxHeaders.zip | e720b0f072b49f25f6b59a8f3569c66c856564300efe11fdcbeb6e68ef3eb151 |

Unreal Gold references Engine/Inc/ULevelSummary.h but omits it. The copy here
matches UT432 and DxHeaders.zip. Unreal226 Core/Inc/UnCoreNet.h and
Engine/Inc/Engine.h differ from the archive only in line termination.
The DirectDraw header comes from DirectX6/Inc in DxHeaders.zip.

Epic's public source readmes are preserved in notices. The retail licence
terms and non-commercial restrictions apply. Microsoft retains rights to
the DirectX header. Keep dependencies private and out of release artifacts.
This snapshot grants no additional rights.
