# Gesture Recognition

## Inštalácia

## Knižnica openCV

Pre inštaláciu aplikácie je potrebné mať nainštalovanú kinžnicu openCV vo verzii 4.7.0.

### Build

Pomocu príkazovej riadky vôjdite do zložky gesture-recognition/build.

```
cd /Dowloads/gesture-recognition/build
```

Následne si pomocu súboru CMakeLists.txt vytvoríte spustiteľný súbor zadaním príkazov 

```
cmake ../
```

```
make
```

Nakoniec aplikáciu sputite príkazom

```
./gesture_recognition
```


## Upozornenie

Aplikácia môže mať zhoršené prípadne až nepoužiteľné výsledky v prípade, že:

a) Nebola správne nakalibrovaná


b) Je použivaná pri zhoršených svetelnostných podmienkach


c) Pozadie prostredia, v ktorom je používaná je priliš svetlé


## Testovanie

Pred testovaním je potrebné si sťiahnut testovacie dáta:

https://drive.google.com/file/d/1kVRuZVRHe2Eo6A0IdnEZJexxH5vP_Z7W/view?usp=share_link

Testovacie dáta pozostavajú zo 6 videii formátu mp4.
Na každom z nich je predvedené jedno z gest, ktoré vie aplikácia rozpoznať.

Následne stačí predať cestu ku testovaciemu videu ako argument programu.
```
./gesture_recognition cesta/ku/videu/
```

Pri spustení týmto spôsobom aplikácia nespustí kalibráciu a namieto obrazu z kamery ako vstup berie video.

(Obrázky z videa načítava opencv pomerne pomaly, preto boli videá zrýchlené aby mohla aplikácia spracovať gestá v normálnej rýchlosti)

## Používateľský manual

### Intro

Aplikácia používateľovi dovoluje simulovať niekoľko klavesových príkazov pomocou gest predvedených rukou.
Používateľ teda pre pár často používaných príkazov nie je nútený byť v tesnej blízkosti klávesnice. 
Gesta na zvýšenie/zníženie jasu/zvuku či zmenu aktuálneho okna tak môže zadávať pohodlne opretý vo svojom kresle.


### Gesta

V rámci aplikácie existujú dva typy gest. 
Atomicé a zložené. 
Atomické gesto je určené počtom prstov, ktoré používateľ vystrčí, alebo smerom pohybu jeho ruky a existuje ich celkom 6.

Zoznam atomických gest:

| Atomické gesto                               | Kód        |
| ---                                          | ---        |
| Nula vystrčených prstov                      | zero       |
| Jeden vystrčený prst (ukazovák)              | one        |
| Dva vystrčené prsty (ukazovák a prostredník) | two        |
| Päť vystrčených prstov (všetky)              | all        |
| Pohyb do prava                               | move_right |
| Pohyb do ľava                                | move_left  |


Zloěné gestá sú kombináciou atomických gest a práve tieto gestá majú priradené príkazy. 

Zoznam zložených gest:

| Gesto                         | Postup                               |
| ---                           | ---                                  |
| Zvýšenie hlasitosti           | zero -> one -> move_right            |
| Zníženie hlasitosti           | zero -> one -> move_left             |
| Vypntie/zapnutie zvuku        | one -> two -> one                    |
| Zvýšenie jasu                 | zero -> two -> move_right            |
| Zníženie jasu                 | zero -> two -> move_left             |
| Prepínaie okien 1-krát        | zero -> all -> zero                  |
| Prepínaie okien n-krát        | zero -> all -> (two -> all)* -> zero |

\* - akcia je opakovaná viackrát


### Kalibrácia

Bezprostredne po spustení aplikácie sa začne proces kalibrácie.
Používateľovi sa zobrazí okno, kde vidí vstup z kamery a obrys ruky.
V obryse ruky sa nachádza viacero obdĺžnikov. 
Používateľ by mal zopakovaľ gesto naznačené obrysom a vložiť svoju ruku do obrysu na obazovke tak aby zakryl všetky obdĺžníky. 
Nie je problém ak ruka na obrys gesta nesedí presne, je podstatné iba aby boli prekryté všetky kalibračné obdĺžníky. 
V momente, keď sú všetky odbĺžníky prekryté, používateľ stlačí klávesu 'c'. 
Po stlačení klávesi 'c' sa proces kalibrácie ukončí a spustí sa rozpoznavánie gest.

### Rozpoznávanie gest 

V tomto momente aplikácia spracováva vstupný obraz z kamery.
V prípade, že užívateľ predvedie nejaké zo zoznamu zložených gest vykoná sa jemu priradený príkaz.
Ak používateľ vyberie svoju ruku zo záberu kamery, aplikácia prejde to tzv. idle stavu a prestane sa spracovávať vstupný obraz.
V momente, keď používateľ svoju ruku do záberu vráti, aplikácia opäť začne gestá rozpoznaváť.
Pokiaľ by chcel používateľ aplikáciu rekalibrovať, môže tak učiniť opätovným stlačením klávesi 'c'.
Ukončiť beh aplikácie je možné pomocou klávesi 'q'.


## Dokumántacia

### GestureRecognitionApp

Táto trieda obsahuje hlavný cyklus celej aplikácie. 
Na začiatku sa postará o kalibráciu pomocou triedy SkinColorMeter a následne o spracovanie vstupného obrazu, rozpoznanie gesta a nakoniec aj o vykonanie efektu, ktorý ma dané gesto pridelený.
Trieda taktiež zbiera vstup od používateľa (rekalibrácia, ukončenie programu) a rozpoznáva tzv. 'idle' stav, v ktorom je používateľova ruka mimo záber kamery.
V tomto stave teda obraz nie je spracovávaný, keďže rozpoznané gestá by boli výsledom šumu pri spracovaní vstupného obrazu.
Pri nastavení parametra \_DEBUG na true, trieda zobazuje okno s obrysom vysegmentovanej ruky a atomickým gestom, ktoré program z daného obrysu dekódoval. V prípade, že je metóde start predaná cesta ku súboru, aplikácia sa spustí v testovaciom móde.
To znamená, že sa kalibrácia nevykoná, a namiesto obrazu z kamery sa ako vstup predávajú testovacie dáta. 

### SkinColorMeter

Trieda starajúca sa o kalibráciu aplikácie. 
Zobrazí okno so vstupom z kamery, na ktorý vykreslí niekoľko obdĺžnikov a obrys ruky.
V momente stlačenia klávesi zaznamená priemery farieb jednotlývých obdĺžnikov a tie sa uložia.
Takýmto spôsobom aplikácia získa vektor farieb, podľa ktorých neskôr prahuje vstupný obraz pri rozpoznávaní gest.

### FrameComponent

Trieda obsahujúca viaceré zložky a variácie vstupného obrazu (obraz, body konvexného obalu, body obrysu oprahovaného regiónu...).
Trieda taktiež obsahuje niekoľko metód, ktoré obraz spracovávajú alebo v ňom vyhľadávajú rôzne rysy. 

### FaceRemover

Trieda strajúca sa o odstránenie používateľovej tváre zo vstupného obrazu.
Tvár má veľmi podobnú farbu ako dlaň a teda je potrebné ju pred prahovaním z obrazu odstrániť. 
Na tento účel sa využiva predtrenovaný model knižnice openCV 'haarcascade_frontalface_alt'.
Metóda removeFace najskôr v obraze nájde používateľovu tvár a následne ju zakrtyje čiernym kruhom, čo spôsobí to, že pri prahovaní je táto oblasť obrazu pod thresholdom.

### HandDetector
Trieda starajúca sa o získanie obysu ruky zo vstupného obrazu. 
Najskôr pomocou metódy 'binarizeFrame' vstupný obraz binarizuje.
Vstupný obraz sa pomocou každej z hodnôt vstupného vektora 'thresholds' oprahuje.
Takto oprahované obrazy sa pričítajú ku pôvodne prázdnemu obrazu (matica núl) čím vznikne binárny obraz 'binary_frame'.
binary_frame sa následne ďalej spracuje metódami morphologyEx, dilate, medianBlur a filter2D (konvolúcia) čím sa jeho finálna podoba vylepší pre následné extrahovanie rysov.
To sa uskutoční pomocou metódy, triedy FrameComponents, 'extractFeatures'.

### FingerCounter

Trieda určujúca atomické gesto (počet vystrčených prtov) vstupného obrazu na základe obrysu ruky získaného pomocou triedy HandDecoder.
Pomocou metódy findConvexityDefects triedy FrameComponents sa nájde vektor bodov najväčšieho zakryvenia. 
Z tychto bodov sa následne v metóde countFingerTips vyberú tie, ktorých hĺbka zakryvenia je väčšia ako požadované minimum MIN_DEPTH a nachádzajú sa v dostatočnej blízkosti najvyššieho bodu celého obrysu aby sa dali pokladať za špičky prstov. 
Takéto body sa započitajú a výsledny počet zaznamenaných prstov sa vráti do metódy countFingers, ktorá tento počet použije pri určovaní výsledku. 
Kvôli stabilite atomických gest, s ktorými ďalej aplikácia pracuje si trieda FingerCounter pamätá posledných 5 výsledkov a pri zavolaní getteru vráti  atomické gesto, ktoré sa medzi týmito piatimi vyskytuje najčastejšie.


### GestureDecoder
Trieda na základe aktuálneho atomického gesta, určuje aké gesto bolo predvedené. 
Na tento účel sa taktiež využívajú pomocné premenné ako napr. dve predošlé atomické gesté uložene ako std::pair last_two a cv::Point last_point určujúci bod s najnižšou y-ovou súradnicou obrysu v predchádzajúcom obraze ("najvyšší bod"). 

### GestureExecutor
Trieda na vtupe dostane gesto (Gesture) a vykoná príkaz priradený danému gestu.
Keďže tieto príkazy sú platformovo zavislé, každá metóda vykonávajúca príkaz má viacero verzii svojej implementácie.

### Gestures

Enum trieda pre typy zložených gest.

### AtomicGesture

Enum trieda pre typy atomických gest.

