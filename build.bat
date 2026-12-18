
@echo off
setlocal

set "PS4SDK=C:\PS4Dev\PS4Toolchain"
set "OUTDIR=build"
set "CC=C:\Program Files\LLVM\bin\clang.exe"
set "LD=C:\Program Files\LLVM\bin\ld.lld.exe"
set "CFLAGS=-Wall -Wextra -std=c11"

if not exist "%OUTDIR%" mkdir "%OUTDIR%"

echo [1/3] Compiling...

for %%f in (src\*.c) do (
    "%CC%" --target=x86_64-pc-freebsd12-elf -fPIC -funwind-tables %CFLAGS% -I"%PS4SDK%\include" -I"%PS4SDK%\include\c++\v1" -c -o "%OUTDIR%\%%~nf.o" "%%f"
    if errorlevel 1 exit /b 1
)

echo [2/3] Linking...

"%LD%" -m elf_x86_64 -pie --script "%PS4SDK%\link.x" --eh-frame-hdr -o "%OUTDIR%\OrbisNetLauncher.elf" "-L%PS4SDK%\lib" -lc -lkernel -lc++ --verbose "%PS4SDK%\lib\crt1.o" "%OUTDIR%\main.o"

if errorlevel 1 exit /b 1

echo [3/3] Creating eboot.bin...

"%PS4SDK%\bin\windows\create-fself.exe" "%OUTDIR%\OrbisNetLauncher.elf" "%OUTDIR%\eboot.bin"

if errorlevel 1 exit /b 1

echo.
echo Build completed!
endlocal
