@echo off
setlocal EnableExtensions DisableDelayedExpansion
pushd "%~dp0" || exit /b 1
set "PROJECT=%CD%\CraiovaCentru.uproject"
set "UE=%ProgramFiles%\Epic Games\UE_5.9"
if not "%~1"=="" set "UE=%~1"
set "BUILD=%UE%\Engine\Build\BatchFiles\Build.bat"
set "UAT=%UE%\Engine\Build\BatchFiles\RunUAT.bat"
set "EDITOR=%UE%\Engine\Binaries\Win64\UnrealEditor.exe"
if not exist "%PROJECT%" goto :missing
if not exist "%CD%\Content\Centru\PiataMihaiViteazul.umap" goto :missing
if not exist "%CD%\Source\CraiovaCentru\Centru.cpp" goto :missing
if not exist "%CD%\Testare.txt" goto :missing
if not exist "%BUILD%" goto :engine
if not exist "%UAT%" goto :engine
if not exist "%EDITOR%" goto :engine
echo.
echo CRAIOVA CENTRU  /  PIATA MIHAI VITEAZUL  /  UE 5.9
echo.
echo 1. Compileaza si joaca pe acest PC folosind Unreal Editor
echo 2. Creeaza jocul Win64 si arhiva pentru tester
echo 3. Iesi
echo.
choice /C 123 /N /M "Alege 1, 2 sau 3: "
if errorlevel 3 goto :done
if not errorlevel 1 goto :done
set "MODE=%ERRORLEVEL%"
set "STEP=compilarea modulului C++ pentru editor"
call "%BUILD%" CraiovaCentruEditor Win64 Development -Project="%PROJECT%" -WaitMutex -NoHotReloadFromIDE
if errorlevel 1 goto :failed
cd /d "%~dp0"
if "%MODE%"=="2" goto :package
set "STEP=pornirea jocului"
start "" "%EDITOR%" "%PROJECT%" -game -windowed -ResX=1440 -ResY=810 -NoSplash -NoLiveCoding
if errorlevel 1 goto :failed
goto :done

:package
set "STEP=crearea folderului de iesire"
set "OUT=%CD%\Rezultat\%RANDOM%-%RANDOM%"
if exist "%OUT%" goto :failed
mkdir "%OUT%"
if errorlevel 1 goto :failed
set "STEP=compilarea si impachetarea jocului Win64"
call "%UAT%" BuildCookRun -project="%PROJECT%" -target=CraiovaCentru -platform=Win64 -clientconfig=Development -installed -nop4 -utf8output -unattended -skipbuildeditor -build -cook -map=/Game/Centru/PiataMihaiViteazul -stage -pak -package -prereqs -nodebuginfo -archive -archivedirectory="%OUT%"
if errorlevel 1 goto :failed
cd /d "%~dp0"
set "STEP=verificarea fisierelor Win64"
set "GAME=%OUT%"
for /d %%G in ("%OUT%\*") do if exist "%%~fG\CraiovaCentru.exe" set "GAME=%%~fG"
if not exist "%GAME%\CraiovaCentru.exe" goto :failed
if not exist "%GAME%\CraiovaCentru\Content\Paks\*.pak" goto :failed
if not exist "%GAME%\Engine\" goto :failed
copy /Y "%~dp0Testare.txt" "%GAME%\Testare.txt" >nul
if errorlevel 1 goto :failed
if /I "%OUT%"=="%GAME%" goto :manual
set "DESTZIP=%OUT%\CraiovaCentru-Win64.zip"
powershell.exe -NoProfile -NonInteractive -Command "$ErrorActionPreference='Stop'; Add-Type -AssemblyName System.IO.Compression.FileSystem; [System.IO.Compression.ZipFile]::CreateFromDirectory($env:GAME,$env:DESTZIP,[System.IO.Compression.CompressionLevel]::Fastest,$true)"
if errorlevel 1 goto :manual
if not exist "%DESTZIP%" goto :manual
echo.
echo Arhiva pentru tester este gata:
echo "%DESTZIP%"
echo Verifica mai intai jocul dintr-o copie extrasa separat.
start "" explorer.exe "%OUT%"
pause
goto :done

:manual
echo Jocul a fost creat. Arhivarea automata nu a reusit.
echo Creeaza manual un ZIP nou cu intregul folder:
echo "%GAME%"
start "" explorer.exe "%OUT%"
goto :stop

:missing
echo Extrage toata arhiva inainte de a porni Windows.bat.
goto :stop

:engine
echo Nu am gasit Unreal Engine 5.9 pentru Windows in "%UE%".
echo Pentru alta cale, ruleaza de exemplu din Command Prompt:
echo Windows.bat "D:\Epic Games\UE_5.9"
echo Vezi Citeste-ma.txt pentru cerinte.
goto :stop

:failed
echo.
echo Eroare la %STEP%. Verifica prima eroare de mai sus.
echo Inchide editorul si jocul, apoi verifica UE 5.9, Visual Studio si SDK.
echo Vezi Citeste-ma.txt pentru detalii.
:stop
pause
popd
exit /b 1
:done
popd
exit /b 0
