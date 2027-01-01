# Craiova Underground · Carieră 0.36

**[Descarcă tot kitul pentru Windows](https://github.com/ispasvalentin22/Craiova-open-map/archive/refs/heads/ue5/craiova-underground-036-win64.zip)** · [Ghid de compilare](Ghid/INCEPE-AICI.txt) · [Catalogul jocului](Ghid/Functionalitati.md) · [Ghid pentru jucători](Ghid/Cum-joci.txt)

Explorează Craiova, livrează primul plic între Prefectură și Mercur și investește câștigurile în afaceri locale. Ediția 0.36 adaugă trei firme care continuă să adune bonusuri pe măsură ce termini contracte.

![Misiunea din centrul Craiovei, versiunea 0.36 pe macOS](Ghid/Comanda36.png)

> **Ce descarci**
>
> Această ramură conține proiectul C++ pentru Unreal Engine 5.9, harta, resursele și instrumentele pentru un build **Win64 Shipping**. Executabilul se generează pe Windows. Dacă ai primit deja `Craiova-Underground-0.36-Win64.zip` de la persoana care a compilat jocul, treci direct la [Pornirea jocului](#pornirea-jocului).

## Cum pregătești kitul pe Windows

1. Descarcă [arhiva acestei ramuri](https://github.com/ispasvalentin22/Craiova-open-map/archive/refs/heads/ue5/craiova-underground-036-win64.zip) sau alege **Code → Download ZIP** pe ramura `ue5/craiova-underground-036-win64`. Transferul este de aproximativ 710 MB.
2. Extrage tot conținutul. Pune fișierul `Pregateste-kit.bat` și directoarele de lângă el împreună într-o cale scurtă, de exemplu `C:\CRV`.
3. Dă dublu clic pe **`Pregateste-kit.bat`**. Scriptul reunește cele 14 părți din `Kit-Win64`, verifică [suma SHA-256](Craiova-Underground-0.36-Kit-Win64.zip.sha256) și extrage kitul în `Craiova036`. La final se deschide folderul cu lansatorul de compilare.

Dacă folosești Git, poți înlocui primii doi pași cu o clonare într-un director nou.

```powershell
git clone --single-branch --depth 1 --branch ue5/craiova-underground-036-win64 https://github.com/ispasvalentin22/Craiova-open-map.git C:\CRV
cd C:\CRV
.\Pregateste-kit.bat
```

Dacă ai deja fișierul complet `Craiova-Underground-0.36-Kit-Win64.zip`, extrage-l o singură dată și continuă cu instalarea. Păstrează arhiva interioară `Unelte\Proiect.zip` intactă. Scriptul de compilare o verifică și o extrage automat.

## Compilarea pe PC

| Componentă | Configurație recomandată |
|---|---|
| Sistem | Windows 11 x64 actualizat, drivere video actualizate |
| Motor | Unreal Engine 5.9 pentru Windows, din Epic Games Launcher |
| Visual Studio | Visual Studio 2022 17.14 actualizat, cu **Game development with C++** |
| Compilator și SDK | MSVC v143 x64/x86 din seria 14.44, minimum 14.44.35211, și Windows 11 SDK 10.0.26100.0 |
| Spațiu | Rezervă recomandată de 30 GB pe SSD după instalarea instrumentelor |

Poți importa [Unreal-2022.vsconfig](Ghid/Unreal-2022.vsconfig) în Visual Studio Installer. Scriptul folosește Python inclus în Unreal.

1. Închide editorul și jocul. În `Craiova036`, rulează **`Compileaza-Win64.bat`**. Dacă ți se cere calea motorului, indică folderul care conține `Engine`, de exemplu `D:\Epic Games\UE_5.9`.
2. Așteaptă compilarea modulului pentru editor și a jocului Win64 Shipping. La prima rulare, pregătirea shaderelor poate dura. Fiecare încercare primește un folder nou în `Craiova036\Rezultate` și propriul fișier `Compilare.log`.
3. Pe un PC cu placă video, răspunde **d** pentru proba automată. Aceasta extrage jocul separat, folosește un profil temporar și verifică misiunea, bonusul firmei, două salvări și șase capturi. Pe un server fără placă video poți omite proba cu **Enter**.
4. Extrage arhiva rezultată separat și încearcă jocul. După verificare, transmite jucătorilor **`Craiova-Underground-0.36-Win64.zip`** din folderul ultimei rulări. Include întregul ZIP, cu bibliotecile și resursele lui.

Dacă pregătirea se oprește la verificarea SHA-256, descarcă ramura completă într-un folder nou. Dacă eșuează compilarea, verifică prima eroare din `Compilare.log` și [instrucțiunile de diagnostic](Ghid/INCEPE-AICI.txt).

## Pornirea jocului

Extrage arhiva finală, păstrează împreună folderele `Engine` și `CraiovaCentru` și deschide **`Craiova036\CraiovaCentru.exe`**. Jucătorii pot rula versiunea compilată fără Unreal Editor sau Visual Studio. Dacă lipsesc bibliotecile Visual C++, instalatorul x64 este în `Engine\Extras\Redist\en-us`.

| Control | Acțiune |
|---|---|
| **W A S D**, mouse, **Shift**, **Spațiu** | Mers, privire, alergare și săritură |
| **E** | Urcă sau coboară din vehicul |
| **G**, **Backspace** | Interacțiune sau abandonarea activității |
| **M**, clic dreapta | Hartă și alegerea destinației |
| **Enter**, apoi **Spațiu** | Contacte în explorare liberă |
| **Q**, **Y** | Selectarea armei și magazin |
| **Tab**, **Esc** | Comenzi și meniu de pauză |

**Prima probă pe un profil nou.** În Piața Mihai Viteazul cumpără „Curierul de seară” din **Esc → Afaceri**. Confirmă de două ori cu **Enter**. Din 300 lei rămâi cu 60 lei. Folosește **G** pentru a începe „Plicul albastru”, ridică plicul de la Prefectură și predă-l la Mercur. După livrare ai 240 lei. Încasează bonusul din **Afaceri** și verifică după repornire că firma îți aparține și că ai **280 lei**.

## Ce poți face în joc

*Craiova Underground* este un joc pentru un singur jucător. Începi cu 300 de lei și poți investi chiar de la primul contract.

### Afaceri în versiunea 0.36

Din **Esc → Afaceri** poți cumpăra toate cele trei firme. Fiecare adună până la opt bonusuri pentru activitățile eligibile pe care le termini după cumpărare. Revino în meniu și apasă **Enter** pentru a încasa banii.

| Firmă | Investiție | Bonus pe activitate | Activități eligibile |
| --- | ---: | ---: | --- |
| Curierul de seară | 240 lei | 40 lei | Poveste, taxi, curierat, autobuzul C4 |
| Pistonul verde | 650 lei | 100 lei | Misiunile Mirei, ale lui Iris și ale lui Luca, duelul cu Radu, ambulanța |
| Studioul Nord | 980 lei | 145 lei | Filmări cu Daria, fotografii pentru Ana, radio cu Doru, arhiva Marei |

### Explorează Craiova

- Mergi pe jos la persoana întâi sau a treia. Deschide harta cu **M** și fixează o destinație cu clic dreapta. GPS-ul te ghidează pe jos și la volan.
- Descoperă centrul, Craiovița Nouă, Rovine, Brazda lui Novac, 1 Mai, Valea Roșie și Lăpuș. Orașul păstrează geografia hărții HTML, bazată pe date OpenStreetMap.
- La **Stadionul Ion Oblemenco**, treci pe lângă autocarul CSU Craiova, urcă la cele 42 de loje prin intrarea VIP și vizitează vestiarele prin tunelul de pe gazon.
- Urmărește cum se aprind luminile stradale la lăsarea serii. Poți schimba vremea între cer senin, ploaie și furtună.

### Alege următoarea activitate

- Joacă sau reia cele **șase contracte de poveste**, de la primul plic livrat între Prefectură și Mercur până la urmărirea de trei stele din „Drumul spre casă”.
- Deschide agenda celor **12 contacte** cu **Enter → Spațiu**. Poți urmări discret un sedan, apăra relee, conduce ambulanța sau prelua călători pe linia C4.
- Câștigă bani din taxi și curierat. Întrece-te cu Radu pe Ilie Balaci sau concurează la sprinturi cu o mașină care reproduce cel mai bun timp al tău.
- Adună cele zece vederi ale Marei, aleargă pe pasaj și încearcă ambele poligoane.

### Gestionează riscurile și câștigurile

- Alege dintre patru arme și cumpără o vestă și pansamente. Poliția te urmărește pe jos și cu mașina. La cinci stele poate interveni elicopterul. Între misiuni, dacă ai 1–3 stele, te poți preda pentru o amendă redusă.
- Condu prin intersecții cu semafoare care pot prelungi verdele pentru autobuze. Pietonii așteaptă la treceri, iar șoferii pot face loc ambulanței când aud sirena.
- Înregistrează o mașină personală, repară avariile, schimbă vopseaua și îmbunătățește motorul, frânele și șasiul.
- Cumpără locuințe la patru adrese, alege dintre șase ținute și păstrează bani în seif. După deces revii la locuința activă sau la Palace.
- Poți salva manual din meniul de pauză. Jocul salvează și automat, inclusiv recordurile și bonusurile neîncasate. După repornire trebuie să începi din nou contractul rămas neterminat.

### Grafică, trafic și sunet

- Ziua și noaptea se succed în 24 de minute. Farurile, iluminatul stradal, ferestrele și vitrinele urmăresc ora din joc. Pe ploaie asfaltul se udă și apar reflexii.
- Ai trei profiluri grafice, **Performanță**, **Echilibrat** și **Cinema**. Orașul se încarcă pe sectoare. Personajele au schelet procedural, iar poziția tălpilor se adaptează la pantă.
- Autobuzele și tramvaiele au opriri temporizate. Pe linia C4 conduci de la gară spre centru și răspunzi de orar, îmbarcare și confortul călătorilor.
- Motorul, anvelopele, ploaia și sirenele au sunete sintetizate. Poziția jucătorului și distanța față de sursă influențează ce auzi.

[Consultă toate cele 14 capitole ale catalogului, cu misiuni, prețuri, comenzi și limitele simulării.](Ghid/Functionalitati.md)

![Meniul Afaceri în versiunea 0.36 pe macOS](Ghid/Firme36.png)

## Ce a fost verificat

- **macOS** — Editorul a trecut 500 de verificări de carieră, inclusiv 12 pentru afaceri. Aplicația Shipping a trecut proba de cumpărare, livrare și încasare, plus cinci probe de repornire. Capturile din acest README provin din această versiune.
- **Kit** — Cele 519 fișiere ale proiectului corespund surselor ediției 0.36. Arhiva reconstituită are 700.209.335 de octeți.
- **Windows** — Compilarea, lansarea și performanța pe PC rămân de confirmat. Distribuția Unreal de pe Mac a respins ținta Win64.

Cele două jocuri HTML din rădăcina ramurii se pot folosi separat. Harta Unreal pornește de la geografia lor. Fațadele și unele detalii urbane sunt interpretări.

Date cartografice © [contribuitorii OpenStreetMap](https://www.openstreetmap.org/copyright) · ODbL.
