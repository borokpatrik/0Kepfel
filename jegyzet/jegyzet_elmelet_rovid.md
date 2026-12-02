# Képfeldolgozás a gyakorlatban – elméleti ZH, gyors átfutás

> A teszt témái (gyak1a): kódértelmezés, műveletek hatása, paraméterek hatása (ablakméret, elmosás erőssége, küszöbölési módszer/szint), műveletek felismerése, módszer kiválasztása egy problémához.

## 1. Alapok (gyak1a)
- **Kép** = intenzitásértékeket tároló mátrix.
- Szintek: *image processing* (alacsony szint, tartalomfüggetlen: javítás, zajszűrés) → *image analysis* (szegmentálás, regisztráció, jellemzők) → *computer vision* (detektálás, követés, felismerés) → *image understanding* (cselekvések videón, gépi tanulás).
- **Szegmentálás**: a kép valamilyen szempontból homogén részekre bontása.
- Modulok: core, imgproc, highgui, ml, dnn.

## 2. Mat, típusok, másolás (gyak1b)
- `CV_<bit><U|S|F>C<csatorna>`: `CV_8UC1` szürke (uchar), `CV_8UC3` színes (Vec3b), `CV_32F` float, `CV_16S` short.
- `rows`, `cols`, `channels()`, `type()`, `empty()`.
- `Mat m(sorok, oszlopok, típus)` ↔ `Size(oszlopok, sorok)` (fordított sorrend!). Értékei nem definiáltak → `Mat::zeros`.
- `create`: nem foglal újra, ha már jó a méret/típus.
- **Sekély másolat**: `B = A`, ROI `a(rect)`, érték szerint átadott Mat → közös adat, módosítás az eredetin is látszik.
- **Mély másolat**: `clone()`, `copyTo(dest[, maszk])`.
- Aritmetika szaturál (`255+1 = 255`), osztás kerekít (`255/2 = 128`).
- `A.mul(B)` pontonkénti szorzat, `A*B` mátrixszorzás. Eltérő méret/típus → memóriahiba.
- ROI téglalap teljesen a képen belül legyen.

## 3. Színterek (gyak2)
| Színtér | Lényeg |
|---|---|
| RGB | additív, kijelzők/kamerák natív modellje; OpenCV sorrend **BGR** (0=B, 1=G, 2=R); szürke: R=G=B |
| HSV | Munsell-alapú; H színezet, S telítettség (szürke = 0), V = max(R,G,B). OpenCV 8 bit: **H 0–179**, S,V 0–255 |
| CIE Lab | L* világosság, a* zöld–vörös, b* kék–sárga; elválik szín és világosság; ellentétes csatornákat utánoz |
- Színkülönbség Lab-ban: ΔE* = √(ΔL*² + Δa*² + Δb*²). 0–0,5 nem érzékelhető … 6 felett nagy különbség.
- Lab float-ban: `convertTo(CV_32FC3, 1/255.0)`, majd `cvtColor(..., COLOR_BGR2Lab)` → pixel `Vec3f`.
- `inRange` → bináris maszk (CV_8UC1); `copyTo(dest, maszk)`.

## 4. Képjavítás (gyak3)
- **Kontrasztnyújtás**: [ah, fh] → [0, 255]. **Hisztogramnyújtás**: ah = min, fh = max (kiugró zaj elrontja).
- **Hisztogram-kiegyenlítés** (`equalizeHist`): értékek egyenletes szétterítése, monoton nemcsökkenő T.
- Színes képen csatornánként tilos (elrontja a színeket) → HSV V / Lab L / YCbCr Y csatornán.

| Szűrő | Hatás |
|---|---|
| `blur` (átlag) | zajcsökkentés, homályosít, új értékeket hoz be |
| `GaussianBlur` | súlyozott átlag (közeli pont többet számít); nagy kernel/sigma → homály, élek sérülnek |
| `medianBlur` | só-bors zajra; nem hoz be új értéket → mélységkép, fekete-fehér kép; vékony vonalakat eltüntetheti |
| `bilateralFilter` | élmegőrző (térbeli + színbeli kernel), lassú |
| képátlagolás (`accumulate`) | sok kép ugyanarról a jelenetről, 0 várható értékű zaj |

## 5. Küszöbölés (gyak4)
| Típus | Eredmény |
|---|---|
| `THRESH_BINARY` / `_INV` | > küszöb → maxErtek, különben 0 (INV: fordítva) |
| `THRESH_OTSU` | automatikus: előtér + háttér szórása minimális |
| `THRESH_TRIANGLE` | automatikus, hisztogram alakja alapján |
| `THRESH_DRYRUN` | csak a küszöbértéket adja, képet nem készít |
| `THRESH_TOZERO` | > küszöb → megmarad, különben 0 |
| `THRESH_TRUNC` | > küszöb → küszöb, különben marad |
| `inRange` | sávkiemelés → bináris maszk |
- Sávkivágás: a sávon belül marad az érték; sávkizárás: a sávon kívül.
- Előtér-százalékos küszöb: hisztogram összegzése, amíg el nem éri az előtérpontok számát (állandó arányú sorozat, pl. űrlapok).
- `adaptiveThreshold`: lokális környezetre értelmezett küszöb = a blokk (súlyozott) átlaga − C.

## 6. Morfológia (gyak5)
| Művelet | Definíció | Hatás |
|---|---|---|
| Erózió | minimum S alatt | csúcsok, kiugró részek pusztulnak, objektum zsugorodik, kép sötétedik |
| Dilatáció | maximum S alatt | völgyek feltöltése, objektum hízik, kép világosodik |
| Nyitás | erózió + dilatáció | kis objektumok eltűnnek, szétszedhet |
| Zárás | dilatáció + erózió | kis lyukak eltűnnek, összeolvaszthat |
| Gradiens | dilatált − erodált | élek |
| Top-hat | eredeti − nyitás | „csúcsdetektor”: kis világos részletek |
| Black-hat | zárás − eredeti | „völgydetektor”: kis lyukak, sötét részek |
| Hit-or-miss | `MORPH_HITMISS` | adott bináris minta (pl. kereszt) megtalálása |
- Erózió és dilatáció nem inverzei egymásnak. Struktúraelem: `getStructuringElement(MORPH_CROSS/RECT/ELLIPSE, Size)`.
- Középvonal: legnagyobb beírható körök középpontjai; vékonyítás iteratív (hit-or-miss maszkokkal).

## 7. Élkeresés (gyak6)
- Él = a képfüggvény hirtelen változása (lépcsős, rámpaszerű, tetőszerű, vonalszerű).
- Gradiens: G = √(Gx² + Gy²), θ = arctan(Gy/Gx).
- **Sobel**: elsőrendű derivált; rámpaszerű élnél szélesen jelez.
- **Laplace**: másodrendű derivált, erősséget ad, irányt nem; él = nullaátmenet; a gyakorlaton előtte Gauss-szűrés.
- **Canny**: Gauss → Sobel-gradiens → nem-maximum elnyomás → hiszterézis küszöbölés (th1 < th2).
- **HoughCircles**: Canny-re épül; `HOUGH_GRADIENT` → param2 = minimális pontszám; `_ALT` → param2 = körszerűség (≈0,9, ne 1,0).
- `ddepth`: `CV_16S`/`CV_32F` a negatív értékek és a gyökvonás miatt; megjelenítés: `convertScaleAbs`.

## 8. Kontúrok (gyak8–9)
| Paraméter | Jelentés |
|---|---|
| `RETR_EXTERNAL` | csak legkülső kontúrok |
| `RETR_LIST` | minden kontúr, kapcsolat nélkül |
| `RETR_CCOMP` | kétszintű: külső körvonal + lyuk |
| `RETR_TREE` | teljes fa (lyukban objektum…) |
| `CHAIN_APPROX_NONE` | minden pontot tárol |
| `CHAIN_APPROX_SIMPLE` | csak a szükséges pontokat (téglalap: 4 csúcs) – tömörítés, nem közelítés |
- Hierarchia `Vec4i`: [0] következő, [1] előző, [2] első gyerek, [3] szülő; -1 = nincs.
- `contourArea` terület, `arcLength` kerület, `boundingRect`, `approxPolyDP` (eps = max. eltérés), `convexHull`, `convexityDefects` (völgypontok, mélység = v[3]/256).
- `drawContours`: idx -1 = mind, thickness -1 (`FILLED`) = kitöltve.
- Hu momentumok: forgatásra, nagyításra invariáns alakleírók; `matchShapes` (I1 zajérzékeny, I2 kevésbé, I3 sablonnal normalizál).

## 9. Klaszterezés, jellemzők (gyak9)
- Klaszterezés = felügyelet nélküli tanulás, címke nélküli minták csoportosítása hasonlóság szerint.
- **k-means**: k középpont → besorolás a legközelebbihez → középpontok újraszámítása → ismétlés, amíg van változás.
- `kmeans(data, k, labels, TermCriteria, attempts, KMEANS_RANDOM_CENTERS, centers)`: data `CV_32F`, soronként egy minta (`reshape(1, rows*cols)`), labels int.
- Színkvantálás: pixelek klaszterezése, minden pixel a középpontja színét kapja.
- Jellemzők: intenzitás/szín, textúra (LBP, GLCM, HOG, Haar), alak (terület, kerület, cirkularitás, konvexitás, excentricitás, momentumok).
- Eltérő skálájú jellemzők: normalizálás [0,1] (kiugró értékekre érzékeny) vagy standardizálás (x−μ)/σ.
