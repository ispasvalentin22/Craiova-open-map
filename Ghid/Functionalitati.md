# Craiova Underground · Carieră 0.36

[Înapoi la instalare și prezentare](../README.md)

Comenzile sunt cele ale prototipului 0.36. Pentru unele acțiuni contează dacă ești pe jos, la volan sau într-o misiune. Probele automate au rulat pe macOS. Comenzile și performanța pe Windows trebuie confirmate după compilare.

1. [Orașul și orientarea](#cap1)
2. [Personajul și interfața](#cap2)
3. [Povestea principală](#cap3)
4. [Cele 12 contacte](#cap4)
5. [Curse, activități și colecții](#cap5)
6. [Arme și luptă](#cap6)
7. [Poliția, viața și revenirea](#cap7)
8. [Bani, magazine și afaceri](#cap8)
9. [Locuințe și garderobă](#cap9)
10. [Condus, garaj și avarii](#cap10)
11. [Trafic, pietoni și transport public](#cap11)
12. [Stadionul Ion Oblemenco](#cap12)
13. [Grafică, vreme și sunet](#cap13)
14. [Salvare, verificări și optimizări](#cap14)

<a id="cap1"></a>

## Orașul și orientarea

| Funcționalitate | Control | Detalii |
|---|---|---|
| Harta Craiovei | — | Orașul și periferia din jocul HTML, cu date OpenStreetMap și corecțiile originale. Cadrul hărții măsoară aproximativ 13,14 × 10,67 km. Include 30.660 de contururi de clădiri cu geometrie proprie, 43 de suprafețe de apă și 39.871 de segmente de drum și alei. |
| Centrul | 1 · 2 · 3 · 9 | Piața Mihai Viteazul, Palace, Prefectura, Mercur și Romarta. Cele 41 de clădiri ale pilotului, cele două fântâni, jardinierele, fațadele istorice, tâmplăria și vitrinele păstrează caracterul zonei. Esplanada din fața Prefecturii rămâne liberă de mesele și umbrelele adăugate în prototip. |
| Cartierele | Z · X · B / J · K · N | Blocuri diferențiate prin tencuială, ritmul ferestrelor, intrări, balcoane, logii, perdele și jaluzele. Scurtături pe jos către Craiovița Nouă, Rovine și Brazda lui Novac, respectiv 1 Mai, Valea Roșie și Lăpuș. |
| Happy Residence 3 | 8 | Patru blocuri lângă intersecția Bucovăț cu Elena Theodorini. Contururile la sol provin din jocul original. Fațadele sunt interpretări după repere vizuale. |
| Pasajul Nicolae Titulescu | — | Rampe și racorduri la stradă, suprafețe pentru mers și condus, cale de tramvai și nivel separat pentru strada de dedesubt. Acces reparat dinspre Parcul Teatrului. Probele verifică nivelul la care treci prin marcaje. |
| Alte repere | — | Parcul Nicolae Romanescu, gara, zona aeroportului, Piața Orizont, bulevardele Ilie Balaci și Carol I, Calea București și zona mallului sunt destinații pentru activități și explorare. |
| Minihartă și hartă mare | M | Nordul sus, numele locului și al străzii, poziția jucătorului, destinații și simboluri de activitate. Mărești cu rotița și deplasezi harta prin tragere. |
| GPS | Clic dreapta | Clic dreapta fixează sau șterge o destinație. Vezi traseul, distanța, următorul viraj, marcaje în lumea 3D și indicații pe jos sau la volan. La anularea misiunii reapare destinația liberă anterioară. |
| Găsirea unei mașini | Punct | La drumurile lungi poți cere o rută spre un vehicul parcat. Jocul preferă mașina lăsată în apropiere și îți permite să revii la traseul pe jos. |
| Călătorie rapidă | M + clic stânga | Clic stânga pe o stradă te mută într-o zonă accesibilă în explorare liberă. Comenzile de teleportare și zbor se suspendă în activități și urmăriri. |
| Zbor liber | V | Privești orașul de sus, cobori sau urci cu Q și E, accelerezi cu Shift. Revii în punctul de plecare când ieși din zbor. |

<a id="cap2"></a>

## Personajul și interfața

| Funcționalitate | Control | Detalii |
|---|---|---|
| Mișcare | WASD / săgeți · Shift · Spațiu | Mers, alergare, săritură, întoarcere și deplasare pe rampe, trotuare și scări. |
| Furișare | Ctrl stânga / Option sau Alt stânga | Te ghemuiești, te deplasezi discret și te ridici când ai loc deasupra capului. Poziția influențează suspiciunea, anumite interacțiuni și căutarea poliției. |
| Camera | C · mouse · rotiță | Persoana întâi și a treia pe jos. Poți roti camera, modifica distanța, ținti și urmări mașina în mers sau în marșarier. |
| Animația personajelor | — | Schelet procedural cu 15 articulații, deformare a modelului, mișcare de brațe și picioare, contactul tălpilor cu panta prin cinematică inversă. Există și un importator BVH pentru un ciclu de mers furnizat separat. |
| Interfața de joc | H · Tab ținut | Viață, vestă, bani, oră, arme și muniție, stele, distanțe, temporizatoare, obiective, viteza și starea mașinii, alerte și confirmări de plată. |
| Servicii și contacte | Enter → Spațiu | În explorare liberă, pe jos sau cu mașina oprită. Deschizi Servicii, apoi agenda. W/S schimbă persoana, A/D aleg între acceptare și Doar GPS când există un punct fix. Vezi condiții, plata și reușitele. |
| Interacțiuni | G | Accepți o activitate, ridici obiecte, vorbești cu personaje sau predai la marcaj. Jocul verifică distanța, înălțimea și, după caz, poziția, echipamentul și oprirea mașinii. |
| Anulare | Backspace | Renunți la activitate, închizi un meniu sau ștergi destinația liberă. Anularea nu șterge automat stelele deja primite. |
| Pauză | Esc · săgeți · Enter | Oprește lumea, traficul și cronometrele. Meniul include Continuă, Contracte, Obiective, Afaceri, Grafică, Blur, Sunet, salvare și ieșire cu confirmare. |

<a id="cap3"></a>

## Povestea principală

| Funcționalitate | Control | Detalii |
|---|---|---|
| Plicul albastru | G | Ridici plicul de la Prefectură și îl duci pe jos la Mercur. Recompensa este de 180 lei. |
| Ultimul bilet | — | Oprești pe Ilie Balaci, ridici biletele și le duci la autocarul CSU Craiova de pe esplanada stadionului. Primești 320 lei. |
| Sprint pe pasaj | — | Ai 90 de secunde de la primul marcaj să traversezi pasajul dinspre Teatru spre Craiovița. Primești 460 lei. |
| Trenul de seară | — | Preiei un client din Brazda lui Novac și îl duci la Gara Craiova în aceeași mașină, în patru minute. Primești 550 lei. |
| Coletul suspect | — | Ridici coletul din Rovine, scapi de o urmărire de două stele și livrezi în Valea Roșie. Primești 780 lei. |
| Drumul spre casă | — | Preiei dosarul de la accesul spre aeroport, treci pe lângă mall, scapi de trei stele, oprești lângă Romarta și revii pe jos la Palace. Primești 1.200 lei. |
| Reluări | Esc → Contracte | Cele șase contracte aduc împreună 3.490 lei înainte de bonusuri și cheltuieli. Poți repeta seria sau relua cu plată un contract deblocat fără să pierzi poziția din poveste. |

<a id="cap4"></a>

## Cele 12 contacte

| Funcționalitate | Control | Detalii |
|---|---|---|
| Daria · Ultimul cadru | Punct și virgulă | Trei filmări în piață, la stadion și la gară. Sincronizezi între una și trei duble din poziție ghemuită sau declanșezi alarma, scapi de patrule și predai caseta lui Matei. Plățile sunt 550, 800 și 1.150 lei. |
| Mara · Arhiva | — | Negativul, Cadrul lipsă și Ultimul zbor. Recuperezi obiecte de la Mercur, din Romanescu și de la aeroport, evitând paznicii și alarma. Indicator de suspiciune. Primești 350, 620 sau 950 lei și încă 100 lei pentru discreție. |
| Doru · Radio | — | Trei misiuni cu 3, 4 sau 5 reglaje de semnal și livrarea în timp limitat a benzii. Primești 280, 650 sau 890 lei și încă 120 lei pentru sincronizare perfectă. Ultimele episoade atrag poliția chiar și cu semnal perfect. |
| Iris · Contracte auto | — | Identifici mașina după numărul de înmatriculare, verifici portiera, conduci, parchezi și predai cheile. Cheia de rezervă, Fără urme și Schimbul de noapte plătesc maximum 400, 680 și 950 lei. Avariile scad plata. |
| Ana · Foto | — | Fotografiezi fântâna din centru, autocarul CSU și gara. Alegi reportaj cu un cadru sau copertă din două unghiuri. Vizor cu ghidaj și stabilizare. Primești 230–710 lei pe subiect și un bonus de 250 lei la prima serie completă de coperte. |
| Nico · Zone | — | Aperi relee în Piața Mihai Viteazul, Rovine și Piața Orizont timp de 12, 16 sau 20 s. Eviți focurile rivalilor, te retragi peste 45 m și scapi de poliție. Primești 430, 680 sau 920 lei și un bonus permanent la taxi și curierat. |
| Vlad · Diversiune | — | Alegi locul, emiți semnalul, atragi cinci stele, ții poliția ocupată 12 s și scapi în maximum 120 s. Primești 950 lei sau 1.200 lei dacă termini fără lovituri sau accidente puternice. |
| Linia C4 · Autobuz | — | Conduci autobuzul de 12 m de la gară spre centru, cu patru opriri și 13 călători. Contează orarul, îmbarcarea, coborârea și confortul. Primești maximum 540 lei. |
| Ambulanță · De gardă | — | Preiei pacientul de pe Alexandru Ioan Cuza și îl duci la punctul de prim ajutor de pe Carol I. Sirena îți poate oferi prioritate. Ai un test de sincronizare și un indicator de stabilitate. Primești maximum 720 lei. |
| Radu · Duel pe Balaci | — | Concurezi cu sedanul mov al unui rival controlat de joc pe 992 m și șase porți, în 115 s. Start cu numărătoare inversă. Rivalul devine mai rapid după primele victorii. Primești 560, 620 și apoi 680 lei. |
| Mira · Pană de curent | Enter → R la volan | Patru apeluri pe Romul, Ilie Balaci, Nicolae Bălcescu și Brazda lui Novac. Parchezi la maximum 12 m, cobori, faci diagnoza la roata din față și sincronizezi două impulsuri la cea din spate. Ai 60 s. Primești maximum 380, 440, 480 sau 520 lei. Fiecare ratare costă 40 lei. |
| Luca · Filaj | — | Urmărești sedanul portocaliu pe Ilie Balaci și Râului. Ai 120 s să acumulezi cel puțin 220 m la o distanță de 18–60 m și să termini în zona verde. Bara de risc reacționează la apropiere sau pierderea țintei. Primești 690 lei. |

<a id="cap5"></a>

## Curse, activități și colecții

| Funcționalitate | Control | Detalii |
|---|---|---|
| Taxi | Enter → Taxi | 12 puncte de preluare cu trei destinații fiecare. Clientul face semn, urcă și coboară pe partea accesibilă. Plată în funcție de distanța planificată, confort și bacșiș. Poți face 36 de variante de cursă. |
| Curierat | Enter → Curierat | 36 de variante cu două livrări succesive. Cronometru pentru fiecare etapă, colete fragile și primă în funcție de starea lor. Ocolurile nu cresc tariful. |
| Bonusurile zonelor | — | Fiecare zonă distinctă câștigată pentru Nico adaugă 25 lei pe cursă de taxi sau curierat, până la 75 lei. La curierat bonusul se acordă după ambele livrări. |
| Sprinturi auto | Enter → Sprint | Balaci, Aeroport și Rovine, cu 7, 11 și 14 puncte inclusiv startul. Sunt verificate ordinea, sensul și nivelul drumului. Bronz, argint și aur. Premiile maxime sunt 300, 540 și 660 lei. |
| Record personal | ] | La următorul sprint poți concura cu o mașină translucidă care repetă traseul celui mai bun timp. Nu are coliziuni. Vezi diferența de timp la fiecare poartă. |
| Serii de condus | — | Depășirile complete aduc 90 de puncte, derapajele controlate 140. Multiplicator până la ×3, fereastră de 4,25 s și premii de 2–20 lei. Accidentele, mersul înapoi și trecerile periculoase pe lângă pietoni întrerup seria. |
| Luminile rampei | Enter → Q pe jos | Probă pe jos pe pasaj, dinspre Parcul Teatrului. Aduni zece stele, cu întoarcere la a cincea. Aur în 55 s, argint în 75 s, bronz în 180 s. Premiile totale sunt 400, 260 și 160 lei. La îmbunătățire primești diferența și se salvează recordul la sutime. |
| Poligon clasic | 0 | 30 de secunde, câte 10 lei pentru fiecare țintă nimerită, maximum 180 lei. Muniție de antrenament și trecători protejați. |
| Caruselul Băniei | Minus | Poligon mecanic de 42 s, 18 ținte, ferestre de tragere, reîncărcare și record separat. Maximum 3.150 de puncte și 400 lei. |
| Albumul Marei | Virgulă | Zece vederi ascunse, plicuri pe hartă și GPS. Primești 60 lei pentru fiecare și încă 300 lei pentru albumul complet, în total 900 lei. |
| Obiective | Esc → Obiective | Opt recompense unice pentru primul contract, poveste, transport și ambulanță, taxi și curierat, zone și diversiune, coperte, vederi și arhivă. Totalul este 3.000 lei. Alegi obiectivul și revendici banii. |

<a id="cap6"></a>

## Arme și luptă

| Funcționalitate | Control | Detalii |
|---|---|---|
| Selectorul de arme | Q | Apăsarea scurtă schimbă echipamentul. Ține Q sau butonul din mijloc al mouse-ului pentru selectorul radial cu cinci poziții. Săgeata jos pune arma la loc. Orașul continuă să se miște cât alegi. |
| Pistol | Q ținut + ↑ | Arma de început. 12 cartușe în încărcător și 48 în rezervă. Pachet de 36 pentru 40 lei, maximum 168 în rezervă. |
| Pistol automat | Q ținut + → | Costă 650 lei. Încărcător de 24 și foc continuu. Pachet de 72 pentru 70 lei, maximum 288 în rezervă. |
| Revolver | Q ținut + ← | Costă 920 lei. Șase cartușe încărcate, 18 în rezervă. Foc individual cu recul puternic. Pachet de 18 pentru 55 lei, maximum 72 în rezervă. |
| Pușca Azur | Q ținut + R | Costă 1.400 lei cu cinci cartușe încărcate și zece în rezervă. Trage șapte traiectorii pe cartuș. Mâner animat, 0,8 s între focuri și 2,3 s la reîncărcare. Pachet de zece pentru 90 lei, maximum 40 în rezervă. |
| Țintire și tragere | Clic dreapta · clic stânga · R | Pe jos, în ambele perspective. Reticul dinamic, recul, dispersie la mișcare și rafale, efecte de foc și de impact, trasee vizuale și confirmarea loviturii. Obstacolele pot opri loviturile. |
| Paznici și rivali | — | Paznicii pot deveni suspicioși, se apropie și atacă. La releele lui Nico apar și rivali înarmați. Avertizarea ȚINTIT îți dă timp să te miști, să te apleci sau să cauți adăpost. |
| Genți cu provizii | — | Rivalii învinși în misiunile lui Nico pot lăsa muniție, până la 18 puncte de vestă sau un pansament. Le păstrezi după retragerea reușită. Dacă obiectul nu încape deloc, poți primi până la 10 lei în schimb. |

<a id="cap7"></a>

## Poliția, viața și revenirea

| Funcționalitate | Control | Detalii |
|---|---|---|
| Infracțiuni | — | Preluarea unei mașini ocupate, focurile în oraș, rănirea trecătorilor, atacarea patrulelor și anumite alarme din misiuni pot declanșa sau intensifica urmărirea. Mașinile parcate libere pot fi conduse fără alertă. |
| Nivel de urmărire | — | Între una și cinci stele, cu echipaje, girofaruri, sirene, urmărire rutieră și agenți care coboară și continuă pe jos. Poți avaria mașinile de poliție. |
| Pierderea urmăririi | — | Patrulele caută în jurul ultimei poziții observate. Urmărești cercul de căutare și timpul rămas. De la trei stele nivelul scade în etape dacă rămâi ascuns. Reapariția în câmpul vizual reia urmărirea. |
| Căutare discretă | Ctrl / Option · M | După ruperea contactului vizual, pune arma deoparte și ghemuiește-te. Miniharta și harta mare indică sectoarele de căutare și zona de detecție din apropiere. Ghemuirea sub privirile unui agent nu întrerupe urmărirea. |
| Trei stele | — | Polițiștii pot deschide focul. Își ridică arma înainte de tragere. Vehiculele de poliție și obstacolele suficient de înalte pot oferi acoperire. |
| Patru și cinci stele | — | Patrulele pot încerca să îți iasă în față și să instaleze baraje parțiale pe drumurile potrivite. Conurile și indicatoarele arată banda liberă. |
| Elicopter | — | După trei secunde la cinci stele poate interveni un elicopter cu reflector. Pe hartă vezi cercul de 9 m și când ai fost observat. Zborul durează cel mult 13 s, cu 26 s până la următoarea mobilizare. |
| Viață și protecție | — | Viața și vesta ajung la 100 de puncte fiecare. Vesta absoarbe daunele înaintea vieții. Poți fi rănit de căderi, trafic, accidente, polițiști, paznici și rivali. |
| Arestare | — | Dacă rămâi aproape nemișcat lângă o patrulă, poți fi arestat. Pierzi cel mult 120 lei din portofel și revii la Palace. |
| Predare voluntară | Ține = timp de 1,5 s | Între misiuni, la 1–3 stele, stai în picioare, nemișcat și neînarmat, în raza vizuală a unui agent pe jos la cel mult 12 m. Predarea încheiată reduce amenda la maximum 60 lei. |
| Deces | — | Pe jos, la persoana a treia, vezi animația de cădere. Ecranul de revenire arată cauza, un sfat, taxa și soldul rămas. Pierzi cel mult 75 lei. Revii la locuința activă accesibilă sau la Palace. |
| Revenire | — | Misiunea și urmărirea se încheie. După deces revii în 3,5 s cu viața refăcută, fără vestă, minimum șase cartușe în pistol și patru secunde de protecție. Armele cumpărate și banii din seif rămân. |

<a id="cap8"></a>

## Bani, magazine și afaceri

| Funcționalitate | Control | Detalii |
|---|---|---|
| Portofel | — | Începi cu 300 lei. Câștigi din contracte, servicii, probe, colecții, obiective și firme. Vezi recompensele, cheltuielile, amenzile și taxele medicale. Soldul nu coboară sub zero. |
| Magazin | Y · W/S · G | Pe jos, între misiuni, fără urmărire. Trusa medicală costă 60 lei, vesta 180 lei și pansamentul 85 lei. Armele și muniția se cumpără separat. Magazinul calculează prețul pentru cât încape dintr-un pachet. Confirmarea simultană cu G și Enter debitează o singură dată. |
| Atelierul Liei | Bara inversă (\) | Mergi la căruciorul galben de lângă mall, pe Calea București. Are simbol pe hartă, vânzătoare animată și tejghea cu coliziune. Cu mâinile libere poți cumpăra trusa la 50 lei și pansamentul la 75 lei. Reducerea se aplică la tejghea. |
| Pansamente | [ | Poți purta trei. În 1,8 s refaci până la 50 de puncte de viață. Mișcarea, o lovitură sau o nouă apăsare întrerup folosirea și păstrezi pansamentul. |
| Investiții | Esc → Afaceri | Poți cumpăra toate cele trei afaceri. Alegi cu săgețile stânga/dreapta, confirmi de două ori și revii pentru încasare cu Enter. Fiecare firmă acumulează cel mult opt bonusuri pentru activități eligibile terminate după cumpărare. Trecerea timpului nu generează bani. |
| Curierul de seară | — | Investiție de 240 lei. Primești 40 lei în firmă pentru fiecare contract de poveste, taxi, curierat sau tură C4. Capacitate de 320 lei. |
| Pistonul verde | — | Investiție de 650 lei. Câte 100 lei pentru Mira, Iris, Luca, duel cu Radu sau ambulanță. Capacitate de 800 lei. |
| Studioul Nord | — | Investiție de 980 lei. Câte 145 lei pentru misiunile Dariei, Anei, lui Doru și Marei. Capacitate de 1.160 lei. |

<a id="cap9"></a>

## Locuințe și garderobă

| Funcționalitate | Control | Detalii |
|---|---|---|
| Patru adrese | / · G de două ori | Centru, 450 lei. Rovine, 900 lei. Craiovița Nouă, 1.200 lei. Happy Residence 3, 1.550 lei. Alegi casa de pe hartă și interacționezi cu cheia de la intrare. Serviciile se folosesc din meniu, fără interioare de apartament explorabile. |
| Seif comun | — | Depui ori retragi câte 100 lei, soldul rămas sau întreaga sumă. Amenzile și costurile medicale se scad doar din portofel. |
| Odihnă și adresă | — | Odihna avansează ora cu șase ore și reface viața. Poți schimba locul unde apari după deces și la următoarea pornire sau poți alege iar Palace. |
| Șase ținute | / → Garderobă | Campus 07, Galerie inclusă cu prima locuință, Romanescu la 120 lei, Nocturn la 210 lei, Atelier la 320 lei și Premieră la 480 lei. Previzualizare din față și din spate, cumpărare, echipare și memorarea alegerii. |

<a id="cap10"></a>

## Condus, garaj și avarii

| Funcționalitate | Control | Detalii |
|---|---|---|
| Vehicule | E / F | 12 configurații de deplasare. Poți urca în autoturisme, furgonete și autobuze. Accesul verifică poziția, nivelul solului și obstacolele dintre personaj și mașină. Oprești ca să cobori. |
| Manevre | W · S · A/D · Spațiu | Accelerație, frână, mers înapoi, viraje dependente de viteză, inerție, frână de mână, derapaj, suspensie vizuală și cameră de marșarier. |
| Caroserie și roți | — | Portiere animate pe patru tipuri de mașini. Geamul, mânerul și oglinda se mișcă odată cu portiera. Roțile se învârt pe axul propriu, cu jante simplificate la viteză. Detalii la plăcuțe, stopuri și lunetă. |
| Lumini și sunet | L · Q la volan | Faruri automate la întuneric și în subteran, mod manual, lumini de frână, marșarier, semnalizare, claxon, vitezometru și indicator de stare. |
| Fizică și coliziuni | R la volan | Masă, impuls, frecare, inerție unghiulară în planul drumului și deplasarea vehiculelor parcate la impact. Înălțimea este calculată separat. Poți readuce mașina pe un drum apropiat în explorare liberă. |
| Avarii | — | Îndoituri, zgârieturi, faruri și stopuri deteriorate. La 35% stare sau mai puțin, apare fum și scade viteza maximă. La zero mai poți rula încet. Reparația costă între 8 și 180 lei. Jocul păstrează starea numerică a mașinii personale. |
| Garaj | Enter → Servicii | Înregistrezi o mașină personală. Compactă 300 lei, sedan 360, furgonetă 450, SUV 520. Înlocuirea are confirmare. Poți cere gratuit mașina sau poți primi ruta spre ea dacă este deja aproape. |
| Vopsea | — | Opt culori pentru mașina personală. Alb perlat, argintiu, antracit, roșu cireș, albastru regal, verde smarald, galben solar și violet. Schimbarea costă 85 lei. |
| Modificări mecanice | Enter → Atelier | Motor sport la 650 lei pentru 20% mai multă forță la accelerare înainte. Frâne sport la 420 lei pentru 25% în plus la frânarea cu pedala. Șasiu ranforsat la 560 lei pentru aproximativ 35% mai puține avarii. |

<a id="cap11"></a>

## Trafic, pietoni și transport public

| Funcționalitate | Control | Detalii |
|---|---|---|
| Trafic local | 6 pentru 10:30 / 17:00 | Vehiculele sunt simulate în jurul jucătorului. Urmează sensurile și benzile, ajustează distanța, frânează pentru vehiculele care intră pe bandă, țin cont de priorități și reacționează la ora din joc. |
| Intersecții | 7 pentru demonstrație | Semnale funcționale grupate în 53 de grupuri. Faze de verde, galben, roșu comun și traversare pietonală. Verdele se poate prelungi pentru o coadă sau un autobuz. La volan vezi culoarea și distanța până la linia de oprire. |
| Treceri de pietoni | — | 1.128 de treceri eligibile pe rețeaua auto. Unele folosesc faza semaforului, iar la celelalte pietonii așteaptă un interval liber. Cei intrați în traversare o termină și după schimbarea semnalului. |
| Vehicule de intervenție | — | Traficul cedează când are loc să frâneze pentru poliție sau ambulanță. Pietonii așteaptă înainte să se angajeze în traversare, iar patrulele încetinesc pentru oamenii deja pe trecere. |
| Alerte de coliziune | — | Pe jos apare o avertizare dacă îți intersectezi traiectoria cu o mașină în următoarele 1,65 s. La volanul C4 ai avertizare laterală pentru vehiculele care se apropie. |
| Pietoni | — | Mers, așteptare la stații, ocolire, reacții la trafic și focuri de armă, fugă și cădere. Există 12 modele de ținute și variații de siluetă, culoare, coafură, ochelari, rucsacuri și genți. |
| Autobuze și tramvaie | 4 · 5 pentru demonstrații | 279 de puncte de oprire pentru autobuze și 44 pentru tramvaie. Vehicule articulate, opriri temporizate și numărătoare pe ecran. Poți conduce autobuzul. Tramvaiele sunt simulate. Nu există călătorie ca pasager, condus de tramvai sau orare RAT oficiale. |

<a id="cap12"></a>

## Stadionul Ion Oblemenco

| Funcționalitate | Control | Detalii |
|---|---|---|
| Esplanada | P | Autocarul CSU Craiova cu grafică alb-albastră, statuia lui Ion Oblemenco, inscripția „CRAIOVA · CETATEA · BĂNIEI” și exteriorul Sălii Polivalente. Patru opriri de vizitare. Autocarul este static. |
| Sala Polivalentă | — | Poți urca scările și explora galeriile exterioare. Intrările în sală rămân închise. |
| Acces VIP | I | Traseu pe jos din stradă, scări exterioare, esplanadă, uși glisante automate, recepție, covor albastru, cordoane, indicatoare și scări iluminate. |
| Loje | — | 42 de loje împărțite între nivelurile 3 și 4. Poți trece de pe culoar în salon, printre fotolii și până la balconul cu vedere spre teren. |
| Vestiare | I în zona stadionului | Tunelul albastru duce de pe gazon la vestiarul gazdelor CSU Craiova și la cel al oaspeților. Fiecare are 24 de posturi, banchete și spații pentru echipament. |
| Teren | — | Gazon, marcaje, tribune, peluze, nocturnă, bănci orientate spre teren, porți de 7,32 × 2,44 m cu colțuri drepte și plase cu coliziune. Tabelele arată 0–0. Nu există simulare de meci. |
| Turul interior | O | Cinci opriri succesive pe gazon, în loja centrală, pe balcon, la mesele presei și în zona de primire de lângă restaurant. Se văd și cabinele comentatorilor. |

<a id="cap13"></a>

## Grafică, vreme și sunet

| Funcționalitate | Control | Detalii |
|---|---|---|
| Zi și noapte | T | 24 de ore în 24 de minute de simulare. Poziția soarelui, umbre, lumină lunară, ferestre, vitrine și iluminare stradală. T avansează ora cu două ore. |
| Iluminat | — | 18.812 poziții de iluminat din jocul original. Până la 12 lămpi din apropiere luminează solul simultan. Faruri dinamice pentru jucător și vehicule apropiate, inclusiv o sursă cu umbre la mașina condusă. |
| Vreme | F8 | Senin, ploaie ușoară și furtună. Norii se schimbă treptat. Picăturile fac cercuri pe sol, asfaltul se udă și se usucă. În zonele acoperite se schimbă ploaia și sunetul. |
| Vegetație | — | 214.239 de arbori și arbuști în afara zonei centrale. Frunziș cu mișcare de vânt, modele tridimensionale apropiate și siluete orientate spre cameră în depărtare. |
| Sol și materiale | — | 7.493 de sectoare de sol, asfalt granulat, fisuri, reparații, dale, marcaje, hărți de normale și rugozitate, zgomot procedural și benzi reutilizate de detalii arhitecturale. Lac transparent pentru vopsea și reflexii stilizate în geamuri. |
| Lumină și postprocesare | F7 | Umbre de contact și umbre solare filtrate, ocluzie ambientală, ceață volumetrică, reflexii în spațiul ecranului, lumini emisive cu halou, tonuri filmice ACES, corecții de contrast și culoare, estompare în mișcare opțională. |
| Profiluri de grafică | F6 · F3 | Performanță folosește 72% rezoluție internă pe axă, Echilibrat 86% și Cinema 100%. Cinema adaugă umbre PCSS și reflexie plană locală la fântânile din fața Prefecturii. Afișarea FPS se poate comuta separat. |
| Sunet | U | Sunete sintetizate pentru motor, claxon, anvelope, impacturi, arme, încasări, sirene, elicopter și ploaie. Volumul unor surse depinde de distanță, adăpost sau poziția în vehicul. |

<a id="cap14"></a>

## Salvare, verificări și optimizări

| Funcționalitate | Control | Detalii |
|---|---|---|
| Salvare automată și manuală | Esc → Salvează progresul | Portofel, seif, viață, vestă, arme și stocuri, mașina personală și modificările, proprietăți, ținute, firme, plăți neîncasate, realizări, activități, decese, arestări, colecții, recorduri, vreme și preferințe. |
| Reluarea jocului | — | Începi pe jos la adresa activă sau la Palace. Trebuie să reiei contractele neterminate. Poziția exactă a mașinii, urmărirea, gențile nepredate și geometria temporară a avariilor nu se păstrează. |
| Recuperarea salvării | — | Două fișiere alternative, revizii, sumă de control și validarea inventarului. Dacă salvarea recentă e invalidă, jocul poate folosi o copie anterioară. Importă date în ordine descrescătoare din 0.35 până la 0.18 și păstrează fișierele vechi. |
| Încărcarea orașului | — | Încărcare pe sectoare, verificarea vizibilității și a obiectelor ascunse, gruparea geometriei îndepărtate, componente reutilizate, index spațial pentru străzi, niveluri de detaliu și geometrie cuantificată pentru orizont. |
| Pregătirea drumurilor | — | Pregătește în fundal până la șase texturi a câte 4 MiB. Când o textură nu este gata la timp, se folosește încărcarea directă. Vizibilitatea cerului la sol este precalculată, iar iluminarea directă rămâne dinamică. |
| Instrumente locale | — | Proiect C++ editabil în Unreal Engine 5.9, generatoare de texturi, importator BVH, comenzi pentru Mac și Windows, tururi automate și harta interactivă Trasee.html cu probe de traseu. |
| Verificarea ediției | — | 500 de verificări de carieră trecute în editor pe Mac, dintre care 12 pentru afaceri. Aplicația Mac a trecut proba de cumpărare, livrare și încasare, plus cinci reporniri cu profiluri temporare. Versiunea Windows necesită compilare și testare pe PC. |
| Limitele simulării | — | Joc local pentru un singur jucător. Fațadele și unele detalii urbane sunt interpretări. Pot exista blocaje în trafic și imperfecțiuni la coliziuni. Fizica vehiculelor este calculată în planul drumului, fără răsturnări simulate. Animațiile incluse sunt procedurale, fără o înregistrare de motion capture. |
