@echo off
rem Native Windows Borland C++ 5.0 (BCC32 + TLINK32) build for LOGSAS.DLL (Worldgroup 3.x NT)
if "%BC5%"=="" set BC5=C:\BC5
if "%WGDEV%"=="" set WGDEV=C:\WGDEV
if not exist obj mkdir obj
if not exist out mkdir out
set CFLAGS=-c -3 -Od -k- -a4 -K -w- -DGCWINNT -DIS30 -DBTVFILE=DFAFILE -Dfar= -D_far= -D__far= -Dnear= -Dhuge=
%BC5%\BIN\BCC32 %CFLAGS% -I. -I..\. -I%WGDEV%\INC -I%BC5%\INCLUDE -oobj\LOGSAS.obj ..\.\LOGSAS.C
if errorlevel 1 exit /b 1
%BC5%\BIN\BCC32 %CFLAGS% -I. -I..\. -I%WGDEV%\INC -I%BC5%\INCLUDE -oobj\SASCHAR.obj ..\.\SASCHAR.C
if errorlevel 1 exit /b 1
%BC5%\BIN\BCC32 %CFLAGS% -I. -I..\. -I%WGDEV%\INC -I%BC5%\INCLUDE -oobj\SASCMD.obj ..\.\SASCMD.C
if errorlevel 1 exit /b 1
%BC5%\BIN\BCC32 %CFLAGS% -I. -I..\. -I%WGDEV%\INC -I%BC5%\INCLUDE -oobj\SASFIGHT.obj ..\.\SASFIGHT.C
if errorlevel 1 exit /b 1
%BC5%\BIN\BCC32 %CFLAGS% -I. -I..\. -I%WGDEV%\INC -I%BC5%\INCLUDE -oobj\SASFLOOR.obj ..\.\SASFLOOR.C
if errorlevel 1 exit /b 1
%BC5%\BIN\BCC32 %CFLAGS% -I. -I..\. -I%WGDEV%\INC -I%BC5%\INCLUDE -oobj\SASITEM.obj ..\.\SASITEM.C
if errorlevel 1 exit /b 1
%BC5%\BIN\BCC32 %CFLAGS% -I. -I..\. -I%WGDEV%\INC -I%BC5%\INCLUDE -oobj\SASMAGIC.obj ..\.\SASMAGIC.C
if errorlevel 1 exit /b 1
%BC5%\BIN\BCC32 %CFLAGS% -I. -I..\. -I%WGDEV%\INC -I%BC5%\INCLUDE -oobj\SASMIND.obj ..\.\SASMIND.C
if errorlevel 1 exit /b 1
%BC5%\BIN\BCC32 %CFLAGS% -I. -I..\. -I%WGDEV%\INC -I%BC5%\INCLUDE -oobj\SASSHOP.obj ..\.\SASSHOP.C
if errorlevel 1 exit /b 1
%BC5%\BIN\BCC32 %CFLAGS% -I. -I..\. -I%WGDEV%\INC -I%BC5%\INCLUDE -oobj\SASTABLE.obj ..\.\SASTABLE.C
if errorlevel 1 exit /b 1
%BC5%\BIN\BCC32 %CFLAGS% -I. -I..\. -I%WGDEV%\INC -I%BC5%\INCLUDE -oobj\SASTEXT.obj ..\.\SASTEXT.C
if errorlevel 1 exit /b 1
%BC5%\BIN\BCC32 %CFLAGS% -I. -I..\. -I%WGDEV%\INC -I%BC5%\INCLUDE -oobj\SASVIEW.obj ..\.\SASVIEW.C
if errorlevel 1 exit /b 1
%BC5%\BIN\BCC32 %CFLAGS% -I. -I..\. -I%WGDEV%\INC -I%BC5%\INCLUDE -oobj\SASWALK.obj ..\.\SASWALK.C
if errorlevel 1 exit /b 1
%BC5%\BIN\TLINK32 -V3.10 -Tpd -ap -m -s -L%BC5%\LIB %BC5%\LIB\c0d32.obj obj\LOGSAS.obj+obj\SASCHAR.obj+obj\SASCMD.obj+obj\SASFIGHT.obj+obj\SASFLOOR.obj+obj\SASITEM.obj+obj\SASMAGIC.obj+obj\SASMIND.obj+obj\SASSHOP.obj+obj\SASTABLE.obj+obj\SASTEXT.obj+obj\SASVIEW.obj+obj\SASWALK.obj,out\LOGSAS.DLL,out\LOGSAS.MAP,%BC5%\LIB\cw32mti.lib+%BC5%\LIB\import32.lib+%WGDEV%\LIB\wgserver.lib+%WGDEV%\LIB\galgsbl.lib,LOGSAS.DEF
if errorlevel 1 exit /b 1
if exist *.MSG %WGDEV%\BIN\WGSMSX.EXE *.MSG
echo Built out\LOGSAS.DLL
