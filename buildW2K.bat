@echo off
rem Builds all the Windows 2000 drivers: viostor, NetKVM (NDIS5) and vioserial.
rem
rem Run it in the "Windows 2000 x86 Free (or Checked) Build Environment"
rem window of WDK 6001.18002. The 2003 DDK can build viostor and NetKVM, but
rem not vioserial, which needs KMDF.
rem
rem All drivers are built even if one fails. The exit code is the number of
rem drivers that failed.
rem
rem No labels here: cmd can miss them in a file with LF line endings.
setlocal EnableExtensions EnableDelayedExpansion

if not defined BUILD_ALT_DIR (
  echo ERROR: not in a WDK build environment.
  echo Open the Windows 2000 build environment of WDK 6001 and run this again.
  exit /b 1
)
if /i "!BUILD_ALT_DIR:w2k=!"=="!BUILD_ALT_DIR!" (
  echo ERROR: this is not the Windows 2000 build environment: !BUILD_ALT_DIR!
  exit /b 1
)
if not exist "!BASEDIR!\inc\api\warning.h" (
  echo ERROR: WDK 6001 is needed, but this kit looks like the 2003 DDK: !BASEDIR!
  exit /b 1
)

pushd "%~dp0"
if not "!CD: =!"=="!CD!" (
  echo ERROR: the build tool does not support spaces in the path: !CD!
  popd
  exit /b 1
)

set FAILED=0

rem directory with the "dirs" file : driver directory in it : driver name
for %%D in (
  viostor\w2k:driver:viostor
  NetKVM\NDIS5:wxp:netkvm
  vioserial\w2k:driver:vioser
) do for /f "tokens=1-3 delims=:" %%A in ("%%D") do (
  echo.
  echo ===== %%C.sys: %%A
  set "SYS=%%A\%%B\obj!BUILD_ALT_DIR!\i386\%%C.sys"
  set "LOG=%%A\build!BUILD_ALT_DIR!"
  set RESULT=OK

  rem Remove old output, so that it cannot pass for the result of this build
  if exist "!SYS!" del /f "!SYS!"
  if exist "!LOG!.err" del /f "!LOG!.err"

  pushd %%A
  build.exe -cZ
  if errorlevel 1 set RESULT=FAILED
  popd

  if exist "!LOG!.err" set RESULT=FAILED
  if not exist "!SYS!" set RESULT=FAILED

  if "!RESULT!"=="OK" (
    set "OUT_%%C=OK      !SYS!"
  ) else (
    set "OUT_%%C=FAILED  %%C.sys, see !LOG!.log"
    set /a FAILED+=1
  )
)

echo.
echo ===== Windows 2000 drivers, !BUILD_ALT_DIR!
for %%C in (viostor netkvm vioser) do echo !OUT_%%C!
popd
exit /b !FAILED!
