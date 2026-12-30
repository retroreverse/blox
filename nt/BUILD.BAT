@echo off
rem Native Windows NT (Win32) build script for blox (SFABLX.DLL)
rem No Python required. Override tool paths via environment variables:
rem   set BC5_DIR=C:\BC5
rem   set WG_INC=C:\WGSDEV\INC
rem   set WG_LIB=C:\WGSDEV\LIB

if "%BC5_DIR%"=="" set BC5_DIR=C:\BC5
if "%WG_INC%"=="" set WG_INC=vendor\inc
if "%WG_LIB%"=="" set WG_LIB=vendor\lib

if not exist obj mkdir obj
if not exist out mkdir out

echo Building NT target SFABLX.DLL using %BC5_DIR%\BIN\BCC32.EXE ...
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\SFABLX.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\DATETIME.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\ROTATE.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\NEWFILE.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\REPROMPT.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\ERRMSG.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\SHA.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\PRODUCT.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\SHOWFILE.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\RANDOM.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\AUDLINE.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\REGCHECK.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\ANSIRSTR.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\SPR2.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\LOGLINE.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\UPTEXT.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\REGLABEL.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\MSGUTIL.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\VSPR2.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\KEYS.C
if errorlevel 1 goto fail

echo Generating TLINK32 response file obj\link32.rsp ...
echo -V3.10 -Tpd -ap -m %BC5_DIR%\LIB\c0d32.obj + > obj\link32.rsp
echo obj\SFABLX.obj + >> obj\link32.rsp
echo obj\DATETIME.obj + >> obj\link32.rsp
echo obj\ROTATE.obj + >> obj\link32.rsp
echo obj\NEWFILE.obj + >> obj\link32.rsp
echo obj\REPROMPT.obj + >> obj\link32.rsp
echo obj\ERRMSG.obj + >> obj\link32.rsp
echo obj\SHA.obj + >> obj\link32.rsp
echo obj\PRODUCT.obj + >> obj\link32.rsp
echo obj\SHOWFILE.obj + >> obj\link32.rsp
echo obj\RANDOM.obj + >> obj\link32.rsp
echo obj\AUDLINE.obj + >> obj\link32.rsp
echo obj\REGCHECK.obj + >> obj\link32.rsp
echo obj\ANSIRSTR.obj + >> obj\link32.rsp
echo obj\SPR2.obj + >> obj\link32.rsp
echo obj\LOGLINE.obj + >> obj\link32.rsp
echo obj\UPTEXT.obj + >> obj\link32.rsp
echo obj\REGLABEL.obj + >> obj\link32.rsp
echo obj\MSGUTIL.obj + >> obj\link32.rsp
echo obj\VSPR2.obj + >> obj\link32.rsp
echo obj\KEYS.obj + >> obj\link32.rsp
echo , out\SFABLX.DLL, out\SFABLX.map, %WG_LIB%\wgserver.lib %WG_LIB%\galgsbl.lib %BC5_DIR%\LIB\import32.lib %BC5_DIR%\LIB\cw32mti.lib, ..\src\SFABLX.DEF >> obj\link32.rsp
%BC5_DIR%\BIN\TLINK32.EXE @obj\link32.rsp
if errorlevel 1 goto fail
echo SUCCESS: Built out\SFABLX.DLL
goto end

:fail
echo ERROR: NT build of SFABLX.DLL failed.
exit /b 1

:end
