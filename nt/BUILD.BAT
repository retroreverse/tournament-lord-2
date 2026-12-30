@echo off
rem Native Windows NT (Win32) build script for tlord2 (RTSLORD2.DLL)
rem No Python required. Override tool paths via environment variables:
rem   set BC5_DIR=C:\BC5
rem   set WG_INC=C:\WGSDEV\INC
rem   set WG_LIB=C:\WGSDEV\LIB

if "%BC5_DIR%"=="" set BC5_DIR=C:\BC5
if "%WG_INC%"=="" set WG_INC=vendor\inc
if "%WG_LIB%"=="" set WG_LIB=vendor\lib

if not exist obj mkdir obj
if not exist out mkdir out

echo Building NT target RTSLORD2.DLL using %BC5_DIR%\BIN\BCC32.EXE ...
%BC5_DIR%\BIN\BCC32.EXE -c -w- -3 -a8 -WM -D_RTLDLL -DGCWINNT -d -K -k- -N- -Od -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\RTSLORD.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -c -w- -3 -a8 -WM -D_RTLDLL -DGCWINNT -d -K -k- -N- -Od -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\RTSLORD2.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -c -w- -3 -a8 -WM -D_RTLDLL -DGCWINNT -d -K -k- -N- -Od -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\RTSLORD3.C
if errorlevel 1 goto fail

echo Generating TLINK32 response file obj\link32.rsp ...
echo -Tpd -ap -c -m -V3.10 %BC5_DIR%\LIB\c0d32.obj + > obj\link32.rsp
echo obj\RTSLORD.obj + >> obj\link32.rsp
echo obj\RTSLORD2.obj + >> obj\link32.rsp
echo obj\RTSLORD3.obj + >> obj\link32.rsp
echo , out\RTSLORD2.DLL, out\RTSLORD2.map, %WG_LIB%\wgserver.lib %WG_LIB%\galgsbl.lib %BC5_DIR%\LIB\import32.lib %BC5_DIR%\LIB\cw32mti.lib, ..\src\RTSLORD.DEF >> obj\link32.rsp
%BC5_DIR%\BIN\TLINK32.EXE @obj\link32.rsp
if errorlevel 1 goto fail
echo SUCCESS: Built out\RTSLORD2.DLL
goto end

:fail
echo ERROR: NT build of RTSLORD2.DLL failed.
exit /b 1

:end
