#!/bin/zsh
# Lansează pilotul local prin UE 5.9. Folosește --editor pentru a edita harta.
emulate -L zsh
setopt NULL_GLOB
cd -- "${0:A:h}" || exit 1
export DEVELOPER_DIR="${DEVELOPER_DIR:-/Applications/Xcode.app/Contents/Developer}"
project="$PWD/CraiovaCentru.uproject"
failed=0
if [[ -n "$1" && "$1" != "--check" && "$1" != "--editor" && "$1" != "--build" ]]; then
    print 'Utilizare: ./Porneste.command [--check | --editor | --build]'
    exit 2
fi
print 'Craiova Centru  ·  verificare locală'
if ! xcodebuild -version; then
    print 'Lipsește Xcode sau nu este configurat. Verifică DEVELOPER_DIR și deschide Xcode pentru configurarea inițială.'
    failed=1
elif ! xcodebuild -checkFirstLaunchStatus; then
    print 'Finalizează configurarea inițială în Xcode.'
    failed=1
fi
if xcrun metal --version >/dev/null 2>&1; then
    print 'Metal Toolchain disponibil.'
else
    print 'Compilatorul Metal nu este disponibil. Verifică Xcode → Settings → Components → Metal Toolchain.'
    failed=1
fi
for asset in "$project" Content/Centru/PiataMihaiViteazul.umap Content/Centru/Materials/M_Centru.uasset Content/Centru/Meshes/SM_Palace.uasset Source/CraiovaCentru/Centru.cpp; do
    if [[ ! -s "$asset" ]]; then
        print "Lipsește fișierul $asset"
        failed=1
    fi
done
typeset -a roots
if [[ -n "$UE_ROOT" ]]; then
    roots=("$UE_ROOT")
else
    roots=("$HOME/Documents/UE5"/UE_5.9(N) "/Users/Shared/Epic Games"/UE_5.9(N) "/Applications/Epic Games"/UE_5.9(N) /Users/Shared/UE_5.9(N))
fi
build=''
editor=''
for root in "${roots[@]}"; do
    candidate="$root/Engine/Binaries/Mac/UnrealEditor.app/Contents/MacOS/UnrealEditor"
    [[ -x "$candidate" ]] || continue
    for script in "$root/Engine/Build/BatchFiles/Mac/Build.sh" "$root/Engine/Build/BatchFiles/Build.sh"; do
        if [[ -x "$script" ]]; then
            build="$script"
            editor="$candidate"
            print "Unreal Engine găsit în $root"
            break 2
        fi
    done
done
if [[ -z "$editor" ]]; then
    print 'Nu găsesc o instalare completă de Unreal Engine 5. Verifică Epic Games Launcher → Unreal Engine → Library sau setează UE_ROOT conform README.md din rădăcina repository-ului.'
    failed=1
fi
if (( failed )); then
    print 'Verificarea a eșuat. Compilarea nu a pornit.'
    exit 1
fi
if [[ "$1" == "--check" ]]; then
    print 'Proiect, editor și unelte găsite. Acest mod verifică doar instalarea.'
    exit 0
fi

if [[ ! -s Binaries/Mac/libUnrealEditor-CraiovaCentru.dylib || "$1" == "--build" || "$1" == "--editor" ]]; then
    print 'Compilez modulul CraiovaCentruEditor.'
    "$build" CraiovaCentruEditor Mac Development "-Project=$project" -WaitMutex -MaxParallelActions=4 -NoHotReloadFromIDE || exit $?
fi
if [[ "$1" == "--editor" ]]; then
    print 'Harta se va deschide în Unreal Editor. Apasă Play pentru explorare.'
    exec "$editor" "$project" -NoSplash
fi
print 'Craiova Centru    ·    WASD pentru mers, V pentru panoramă, Esc pentru ieșire.'
exec "$editor" "$project" -game -windowed -ResX=1440 -ResY=810 -NoSplash -NoLiveCoding -NoAnalytics
