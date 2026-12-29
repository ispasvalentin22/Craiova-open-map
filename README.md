# Craiova Centru · Piața Mihai Viteazul

Pilot pietonal în Unreal Engine 5.9 pentru Windows și macOS. Proiectul C++ se află în [CraiovaCentru](CraiovaCentru). Cele două versiuni HTML din rădăcină funcționează separat de Unreal.

![Vedere din joc spre Palace și Prefectură pe macOS](CraiovaCentru/Capturi-UE5/Piata.png)

[Vezi piața la apus](CraiovaCentru/Capturi-UE5/Apus.png)

## Test pe Windows

Dacă ai primit **CraiovaCentru-Win64.zip**, extrage tot ZIP-ul, păstrează subfolderele împreună și rulează **CraiovaCentru.exe**. Urmează [turul de două minute](CraiovaCentru/Testare.txt). Jocul compilat poate rula fără editor și Visual Studio.

### Pornire din surse sau pregătirea pachetului pentru un tester

1. Pe un PC cu Windows 11 x64, instalează UE 5.9 și Visual Studio 2022 17.14 actualizat cu *Game development with C++*, MSVC v143 și Windows 11 SDK. Verifică [versiunile și căile de instalare](CraiovaCentru/Citeste-ma.txt).
2. Descarcă acest branch prin **Code → Download ZIP** și extrage-l într-o cale scurtă sau clonează-l cu Git.
3. Deschide [Windows.bat](CraiovaCentru/Windows.bat) din folderul **CraiovaCentru**. Alege **1** pentru compilare și rulare pe PC sau **2** pentru a crea direct pachetul Win64 în configurația Development.
4. După opțiunea 2 caută **CraiovaCentru-Win64.zip** în subfolderul nou din **CraiovaCentru/Rezultat**. Extrage arhiva separat și testează lansarea înainte să o trimiți.

Arhiva pe care o descarci de pe GitHub conține sursele. Compilarea și rularea pe Windows necesită validare pe PC.

## Pornire pe macOS

Instalează UE 5.9, Xcode și Metal Toolchain. Deschide Terminal în rădăcina acestui repository și rulează

```sh
cd CraiovaCentru
./Porneste.command --check
./Porneste.command --build
```

Dacă ai motorul în altă locație, setează variabila `UE_ROOT` la calea către folderul `UE_5.9` înainte de a porni scriptul. Pentru editare, rulează `./Editeaza.command` din același folder. Pentru recompilare după modificări în C++, folosește din nou `./Porneste.command --build`.

## Comenzi

| Control | Acțiune |
|---|---|
| W A S D și mouse | Deplasare și orientare |
| Shift stânga | Alergare |
| Space | Săritură |
| 1 · 2 · 3 | Palace · Prefectură · Mercur |
| V | Alternare între mers și camera aeriană |
| Q · E | Coborâre și urcare în zbor |
| T | Zi sau apus |
| H | Ascunde sau arată ghidul de comenzi |
| F | Afișează sau ascunde numărul de cadre pe secundă |
| Esc | Ieșire din joc sau oprirea sesiunii Play |

## Editarea scenei

Deschide [CraiovaCentru.uproject](CraiovaCentru/CraiovaCentru.uproject) după compilare. Harta de pornire este `/Game/Centru/PiataMihaiViteazul`. Caută Palace, Prefectura sau Mercur în World Outliner, selectează obiectul și apasă **F** pentru a-l încadra.

- [Content/Centru](CraiovaCentru/Content/Centru) conține nivelul, 67 de modele, 9 materiale și 5 texturi native Unreal.
- [Source/CraiovaCentru](CraiovaCentru/Source/CraiovaCentru) conține deplasarea, camera, iluminarea, interfața și fundalul generat în timpul jocului.
- Pilotul folosește resursele importate în Unreal. Fișierele Blender, datele intermediare de conversie și executabilele rămân în afara branch-ului.

## Ce acoperă prototipul

Suprafața de explorare are aproximativ 320 × 320 m. Clădirile provin din geometria fișierului „Craiova open map (1).html”. Fundalul include 1.061 de contururi de clădiri cu volum simplificat. Înălțimile și fațadele sunt aproximative. Fundalul, stropii de la cele două fântâni mici și reglajul luminii din joc se activează la Play.

Coliziunile folosesc volume simplificate. Dacă muți o clădire în editor, verifică și volumele din actorul **Coliziuni**. Mașinile sunt parcate. Prototipul se concentrează pe explorarea spațiului public, fără condus, trafic, pietoni animați sau interioare.

Date cartografice © [contribuitorii OpenStreetMap](https://www.openstreetmap.org/copyright) (ODbL).
