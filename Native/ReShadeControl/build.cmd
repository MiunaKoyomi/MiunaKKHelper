@echo off
setlocal
if "%RESHADE_SDK%"=="" set "RESHADE_SDK=K:\Reshade\Addons\GlobalToggle\sdk"
call "D:\VS2022BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
pushd "%~dp0"
if not exist bin mkdir bin
cl /nologo /std:c++17 /EHsc /MT /O2 /LD /I"%RESHADE_SDK%" ReShadeControl.cpp /Fo:bin\ReShadeControl.obj /Fe:bin\MiunaReShadeControl.addon64 /link /IMPLIB:bin\ReShadeControl.lib
set "build_exit=%errorlevel%"
popd
exit /b %build_exit%
