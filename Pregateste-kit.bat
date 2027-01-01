@echo off
setlocal EnableExtensions DisableDelayedExpansion
pushd "%~dp0" || exit /b 1
title Craiova Underground - Kit Win64 0.36
set "KIT=Craiova-Underground-0.36-Kit-Win64.zip"
set "DIGEST=fb9a5d22c9b47856feca9c55a6f55ab87c774387e675129702a2f4234fd0f1f3"
set "PARTIAL=Kit-Win64-%RANDOM%-%RANDOM%.partial"
if exist "Craiova036" goto :already
if exist "%KIT%" goto :verify
if exist "%PARTIAL%" goto :failure
echo [1/3] Reunesc cele 14 parti ale kitului...
for %%N in (001 002 003 004 005 006 007 008 009 010 011 012 013 014) do if not exist "Kit-Win64\Kit.zip.%%N" goto :missing
copy /b "Kit-Win64\Kit.zip.001"+"Kit-Win64\Kit.zip.002"+"Kit-Win64\Kit.zip.003"+"Kit-Win64\Kit.zip.004"+"Kit-Win64\Kit.zip.005"+"Kit-Win64\Kit.zip.006"+"Kit-Win64\Kit.zip.007"+"Kit-Win64\Kit.zip.008"+"Kit-Win64\Kit.zip.009"+"Kit-Win64\Kit.zip.010"+"Kit-Win64\Kit.zip.011"+"Kit-Win64\Kit.zip.012"+"Kit-Win64\Kit.zip.013"+"Kit-Win64\Kit.zip.014" "%PARTIAL%" >nul
if errorlevel 1 goto :failure
set "CANDIDATE=%PARTIAL%"
goto :checksum
:verify
echo [1/3] Am gasit arhiva existenta.
set "CANDIDATE=%KIT%"
:checksum
echo [2/3] Verific SHA-256...
powershell.exe -NoProfile -NonInteractive -Command "$ErrorActionPreference='Stop'; if ((Get-FileHash -LiteralPath $env:CANDIDATE -Algorithm SHA256).Hash -ne $env:DIGEST) {exit 1}"
if errorlevel 1 goto :invalid
if "%CANDIDATE%"=="%KIT%" goto :extract
ren "%PARTIAL%" "%KIT%"
if errorlevel 1 goto :failure
:extract
echo [3/3] Extrag kitul in Craiova036...
powershell.exe -NoProfile -NonInteractive -Command "$ErrorActionPreference='Stop'; Add-Type -AssemblyName System.IO.Compression.FileSystem; [System.IO.Compression.ZipFile]::ExtractToDirectory((Join-Path $PWD.Path $env:KIT), $PWD.Path)"
if errorlevel 1 goto :failure
if not exist "Craiova036\Compileaza-Win64.bat" goto :failure
if not exist "Craiova036\Unelte\Proiect.zip" goto :failure
echo Kit verificat si extras. Urmeaza instructiunile din INCEPE-AICI.txt.
echo Pentru build, porneste Compileaza-Win64.bat din folderul Craiova036.
start "" explorer.exe "%CD%\Craiova036"
popd
exit /b 0
:already
echo Folderul Craiova036 exista deja. Fisierele au fost pastrate.
echo Daca pregatirea a reusit deja, porneste Craiova036\Compileaza-Win64.bat.
echo Pentru o extragere noua, foloseste un folder gol.
goto :stop
:missing
echo Lipseste cel putin o parte. Descarca si extrage tot branchul.
goto :stop
:invalid
echo Verificarea SHA-256 a esuat. Verifica arhiva si instalarea PowerShell.
echo Extrage o copie completa a branchului intr-un folder nou.
goto :stop
:failure
echo Pregatirea nu a reusit. Verifica spatiul liber si permisiunile folderului.
echo Daca arhiva este completa, o poti extrage si manual.
:stop
pause
popd
exit /b 1
