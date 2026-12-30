@echo off
set PATH=B:\BIN
BCC @COMPILE.CFG RTSLORD.C > RTSLORD.LOG
if errorlevel 1 goto end
BCC @COMPILE.CFG RTSLORD2.C > RTSLORD2.LOG
if errorlevel 1 goto end
BCC @COMPILE.CFG RTSLORD3.C > RTSLORD3.LOG
if errorlevel 1 goto end
TLINK @BUILD.LNK > LINK.LOG
if errorlevel 1 goto end
echo ok > LINK.OK
:end
