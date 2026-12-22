@echo off
setlocal
if "%~1"=="" (
    echo Usage: call ci\test.cmd path-to-VC6-SP6
    exit /b 1
)
call "%~f1\activate.cmd" || exit /b 1
python "%CIFVSDIR%\ci\verify.py" || exit /b 1
python "%~dp0verify.py" || exit /b 1
for %%I in ("%~dp0..") do set "SDK=%%~fI"
if not exist "%SDK%\build" mkdir "%SDK%\build" || exit /b 1
pushd "%SDK%\build" || exit /b 1
rem UnRender.h includes the adjacent UnRenDev.h. Search the 225f pair first.
cl /nologo /LD /MD /GX /O2 /Zp4 /vd0 /DWIN32 /DNDEBUG /D_WINDOWS /DUNICODE /D_UNICODE /DThisPackage=SDKProbe /DPROBE225 ^
    /I"%SDK%\Unreal225\Engine\Inc" /I"%SDK%\Unreal226\Core\Inc" /I"%SDK%\Unreal226\Engine\Inc" /I"%SDK%\DirectX" ^
    "%~dp0smoke.cpp" "%SDK%\Unreal226\Core\Lib\Core.lib" "%SDK%\Unreal225\Engine\Lib\Engine.lib" ^
    /FeUnreal225.dll /link /machine:I386 || goto fail
for %%G in (Unreal226 UT432) do (
    cl /nologo /LD /MD /GX /O2 /Zp4 /vd0 /DWIN32 /DNDEBUG /D_WINDOWS /DUNICODE /D_UNICODE /DThisPackage=SDKProbe ^
        /I"%SDK%\%%G\Core\Inc" /I"%SDK%\%%G\Engine\Inc" /I"%SDK%\DirectX" ^
        "%~dp0smoke.cpp" "%SDK%\%%G\Core\Lib\Core.lib" "%SDK%\%%G\Engine\Lib\Engine.lib" ^
        /Fe%%G.dll /link /machine:I386 || goto fail
)
rem Probe the original Win32 packages. Modern and VS2008 variants require separate toolchains.
for %%S in (Archive Hanfling Upstream) do (
    for /D %%G in ("%SDK%\SDKs\%%S\*") do call :probe "%%~fG" "%%S-%%~nxG" || goto fail
)
popd
exit /b 0

:probe
setlocal
set "CHARSET=/DUNICODE /D_UNICODE"
set "EXTRA="
if "%~2"=="Hanfling-KlingonHonorGuard-1.1" set "CHARSET="
rem The original Gold archive omits ULevelSummary.h.
if "%~2"=="Archive-UnrealGold-226" set EXTRA=/I"%SDK%\Unreal226\Engine\Inc"
cl /nologo /LD /MD /GX /O2 /Zp4 /vd0 /DWIN32 /DNDEBUG /D_WINDOWS %CHARSET% /DThisPackage=SDKProbe ^
    /I"%~1\Core\Inc" /I"%~1\Engine\Inc" /I"%SDK%\DirectX" %EXTRA% ^
    "%~dp0smoke.cpp" "%~1\Core\Lib\Core.lib" "%~1\Engine\Lib\Engine.lib" ^
    /Fe"%~2.dll" /link /machine:I386 || exit /b 1
exit /b 0
:fail
popd
exit /b 1
