# Képfeldolgozás a gyakorlatban (OpenCV, C++) – elméleti ZH-jegyzet, részletes

> **Mit kér a teszt (gyak1a):** a kép típusának és a műveletek hatásának megértése kódból; a képfeldolgozási eszközök hatása; a fontosabb műveletek paramétereinek hatása (pl. zajszűrés: ablakméret, elmosás erőssége; küszöbölés: módszer, küszöbszint); műveletek felismerése; a problémához illő módszer kiválasztása. ZH: teszt max. 20 pont, gyakorlati rész max. 80 pont.

---

## 1. Alapfogalmak (gyak1a)

- **Kép**: intenzitásértékeket tároló mátrix.
- **Szintek**
  - *Image processing* (alacsony szintű): klasszikus képjavítás, zajszűrés, pixelszintű jellemzőkinyerés. Független a kép tartalmától.
  - *Image analysis*: szegmentálás, képregisztráció, értelemmel bíró jellemzők kinyerése.
  - *Computer vision* (magas szintű): objektumdetektálás, követés, felismerés.
  - *Image understanding* (legmagasabb): videókon látható cselekvések, folyamatok felismerése, jellemzően modern gépi tanulással.
- **Szegmentálás**: a kép valamilyen szempontból homogén részekre bontása.
- **Alkalmazások**: képjavítás (elmosódás korrigálása, hisztogram-kiegyenlítés), minőségellenőrzés, címkevizsgálat, rendszámfelismerés, forgalomszámlálás, objektumregisztráció, detektálás és osztályozás, arcfelismerés, ember–gép kapcsolat (detektálás, korbecslés, arckifejezés-felismerés).
- **OpenCV**: több mint 2500 algoritmus. Modulok: `core`, `geometry`, `highgui` (GUI), `imgproc` (képfeldolgozás), `ml` (a contribba került), `dnn`.
- **Alapprogram**: `imread` → `imshow` → `waitKey`.
- **Tipikus hibák a projekt beállításakor**
  - Nem találja az include-ot: rossz *Additional Include Directories*, vagy rossz konfiguráció.
  - Nem találja a lib-et: rossz *Additional Library Directories*, rossz konfiguráció vagy platform (x64), vagy rossz input lib.
    - Release: `opencv_worldXXX.lib`.
    - Debug: `opencv_worldXXXd.lib`.
  - Hiányzó dll: a PATH-ban nincs benne a `bin`, vagy a dll nincs a projekt mellett.

## 2. Mat, típusok, másolás, ROI (gyak1b)

**Fejléc-információk**
- `rows`: sorok száma.
- `cols`: oszlopok száma.
- `channels()`: csatornák száma.
- `type()`: típus.
- `empty()`: létezik-e a kép.
- Adatelérés: `at<típus>(...)`, vagy `data[idx]` (bájtsorozat, `uchar*`).

**Létrehozás**
- `Mat m(nrows, ncols, type)` vagy `Mat m(Size(ncols, nrows), type)`. A `Size` sorrendje *szélesség, magasság*, vagyis oszlop, sor.
- Az elemek értéke nem definiált. Fekete képhez: `Mat::zeros(nrows, ncols, type)`.
- Kitöltés: `setTo(Scalar(...))`.
- `create(sorok, oszlopok, típus)`: ha az adott méretű mátrix már létezik, nem foglal újra helyet. Tipikus minta: `dest.create(src.size(), src.type())`.

**Típuskód**: `CV_<bits><format>[C<channels>]`
- `bits`: 8, 16, 32 vagy 64 bit csatornánként.
- `format`: U = unsigned, S = signed, F = float, B = brain float (neurális hálókhoz, memóriatakarékos float).
- `channels`: 1 = szürkeskála, 3 = színes.

| Mátrixtípus | Elem (1 csatorna) | 3 csatornás pixel |
|---|---|---|
| CV_8U | uchar | Vec3b |
| CV_8S | char | Vec<char,3> |
| CV_16U | unsigned short | Vec3w |
| CV_16S | short | Vec3s |
| CV_32S | int | Vec3i |
| CV_32F | float | Vec3f |
| CV_64F | double | Vec3d |

**Beolvasási módok**: `IMREAD_UNCHANGED`, `IMREAD_GRAYSCALE` (vagy 0), `IMREAD_COLOR`.

**Másolás**
- **Sekély másolat** (`B = A`): csak a fejlécet másolja. Az adatrész közös, így minden módosítás mindkettőn látszik.
- **Mély másolat**: `B = A.clone()` vagy `A.copyTo(C[, maszk])`. Saját adatrészt kap.
- `copyTo` maszkkal: csak ott másol, ahol `mask(i,j) > 0`; máshol a cél értéke megmarad.

**Műveletek** (pontonkéntiek, mátrix–skalár és mátrix–mátrix)
- `CV_8U`-n az eredmény a tartományban marad (szaturáció):
  - `255 + 1 = 255`;
  - `0 − 1 = 0`;
  - `255 · 2 = 255`;
  - `255 / 2 = 128` (kerekít, nem vág).
- Összehasonlítás (`>`, `<=`, `==`) pontonkénti igaz/hamis maszkot ad.
- `A.mul(B)`: elemenkénti szorzat. `A * B.t()`: mátrixszorzás (`t()` = transzponált).
- Ha a két mátrix mérete vagy típusa eltér, memóriahibára lehet számítani.
- Kiírás: `cout << A`.

**Paraméterátadás (buktató)**
- `void f(Mat img) { img = img + 100; }` az eredetit is módosítja. Az érték szerinti `Mat` sekély másolat, az adat közös.
- Új eredményképhez (`dest` kezdetben üres) `Mat&` kell.

**ROI**
- `Mat b = a(Rect(x, y, szélesség, magasság))` sekély másolatnak tekinthető. Módosítása kihat az eredetire.
- Független másolat: `a(rect).clone()`.
- A téglalap teljes egészében a képen belülre essen.

**Egyéb**
- `resize(src, dst, Size)`.
- `imwrite(út, kép)`.
- Keverés: `u = α·I₁ + (1−α)·I₂`, ahol `0 < α < 1`.
- Inverz: `255 − img`. Színes képen mindhárom csatornát invertálni kell.

## 3. Pixelelérés és színterek (gyak2)

**Pixelbejárás**
- Szürke kép: `img.at<uchar>(i, j)`.
- Színes kép: `img.at<Vec3b>(i, j)[c]`, ahol c = **0 kék, 1 zöld, 2 piros** (BGR sorrend).
- Típusos mátrix: `Mat_<uchar>`, `Mat_<Vec3b>`, elérés `img(i, j)`.
- `for (auto p : img)` is működik, de nincs index.

**Színelméleti előzmények**
- Newton (prizma, 1666): a fehér fény a szivárvány színeire bontható és újraegyesíthető.
- Lambert-piramis (1772): első 3D színmodell.
- Runge-gömb (1839): külön világossági tengely; az érzékelt színre koncentrál.
- Munsell (1910): színezet, telítettség, világosság. Ez a HSV, HSL, HSI és HSB alapja.
- CIE (1931): színillesztési függvények. **CIE XYZ** eszközfüggetlen rendszer (Y = világosság, X és Y a színezet). Az összes látható színt leírja, a technikai előállítással nem foglalkozik.
- A szín három szempontból:
  - fizikai: adott hullámhosszú inger;
  - fiziológiai: a szemben kiváltott ingerület;
  - pszichológiai: az agykérgi látóközpontban létrejött érzet.

**RGB**
- A színes TV igénye hozta létre (1950-es évek, katódsugárcső).
- Hullámhosszak: R 700 nm, G 546 nm, B 435 nm.
- Additív színkeverés. A digitális kijelzők és kamerák natív modellje.
- 8 bit/csatornával 16 millió szín.
- Szürke: R = G = B. Tiszta fehér: (255, 255, 255).
- `CV_8UC3` esetén a tartomány [0, 255].
- Normalizálás [0, 1]-re: `convertTo(dst, CV_32FC3, 1/255.0)`.
- `split(img, vector<Mat>)`: csatornákra bontás. `merge`: összefésülés.

**HSV**
- Az RGB nehezen használható színkeveréshez. A HSV szabályos kúp elrendezés, RGB-ből egyszerű geometriai transzformációval áll elő.
- **H (Hue)**, színezet, fokban:
  - piros 0;
  - sárga 60;
  - zöld 120;
  - kékeszöld 180;
  - kék 240;
  - bíbor 300.
- **S (Saturation)**, telítettség: az alap- és kiegészítő színeké maximális, a szürkéé 0.
- **V (Value)** = max(R, G, B).
- Kb. 3 millió szín kódolható.
- **OpenCV, `CV_8UC3`**: **H ∈ [0, 179]**, S, V ∈ [0, 255]. Pixel: `Vec3b`.
- Konverzió: `cvtColor(src, dst, COLOR_BGR2HSV)`.
- `inRange(src, low, high, mask)`: `mask = 255`, ha `low ≤ src ≤ high`, különben 0.

**CIE L\*a\*b\***
- **Miért jó**
  - A korábbi CIE modellben ugyanakkora számszerű változást színenként igen eltérően érzékelünk.
  - A szem három ellentétes csatornán küld jelet: sötét–világos, vörös–zöld, kék–sárga. A Lab ezt utánozza.
  - Szétválik a színezet (a\*, b\*) és a világosság (L\*).
- **Tartományok**:
  - L\* ∈ [0, 100];
  - a\* (zöld–vörös) ∈ [−100, 100];
  - b\* (kék–sárga) ∈ [−100, 100].
- **Képletek**
  - Teljes színkülönbség: ΔE\* = √(ΔL\*² + Δa\*² + Δb\*²). Ez az euklideszi távolság Lab-ban; a dián nem szerepel a „CIE76” név.
  - Telítettség (chroma): C\* = √(a\*² + b\*²).
  - Színezeti szög: h_ab = arctg(b\*/a\*).
  - Színezet-változás: ΔH\* = √(ΔE\*² − ΔL\*² − ΔC\*²).
- **Kategóriák ΔE\* szerint**:

  | ΔE\* | Kategória |
  |---|---|
  | 0–0,5 | szemmel nem érzékelhető |
  | 0,5–1,5 | alig érzékelhető |
  | 1,5–3 | érzékelhető |
  | 3–6 | jól látható |
  | 6 felett | nagy színinger-különbség |

- **OpenCV**
  - Konverzió: `img.convertTo(f, CV_32FC3, 1/255.0)`, majd `cvtColor(f, lab, COLOR_BGR2Lab)`.
  - A pixel ekkor `Vec3f`, nem `Vec3b`.
  - Pontpár különbsége: `cv::norm(szin1 − szin2)`.
  - Hasznos függvények: `mul`, `cv::pow`, `cv::sqrt`, `mean` (csatornánként `Scalar`), `split`.

## 4. Képjavítás: hisztogram és zajszűrés (gyak3)

**Kontrasztnyújtás**
- Az [ah; fh] intenzitástartományt a kép elméleti tartományára képezi le:
  `I' = (I − ah) · 255 / (fh − ah)`.
- Megvalósítás túlterhelt mátrixoperátorokkal. Az OpenCV a tartományon belül tartja az eredményt: `at<uchar>(0,0) += 300` után az érték 255.
- **Hisztogramnyújtás**: az a speciális eset, amikor ah a ténylegesen előforduló legkisebb, fh a legnagyobb érték (`minMaxLoc`).
  - Probléma: a kiugró értékek gyakran zajok, és elrontják a nyújtást.
  - Megoldás: szűrés, vagy fh kézi megválasztása a hisztogram alapján.

**Hisztogram-kiegyenlítés**
- Cél: az értékek egyenletes szétterítése a tartományon.
- A T transzformáció tulajdonságai:
  - monoton nemcsökkenő (v1 < v2 ⇒ T(v1) ≤ T(v2));
  - v1 = v2 ⇒ T(v1) = T(v2) (fordítva nem igaz);
  - megőrzi a tartományt.
- Képlet: **T(v) = (L/N) · Σ_{i=0}^{v} h[i]**.
  - L: a maximális intenzitás;
  - N: a képpontok száma;
  - h[i]: az i intenzitású pixelek száma.
- Alkalmazás: `dest(p) = T(src(p))`. OpenCV: `equalizeHist(src, dst)`.
- **Színes kép**
  - Csatornánkénti kiegyenlítés (`split` → `equalizeHist` → `merge`) után **szörnyű az eredmény**.
  - Helyette: olyan színtérre kell váltani, ahol elválik a színezet és a világosság (HSV, Lab, YCbCr).
  - Csak a világossági csatornát kell kiegyenlíteni (V, L vagy Y), majd vissza BGR-be.

**Zaj**
- `img_zajos = img_eredeti + zaj`.
- Keletkezhet a készítés, az adatátvitel, a tárolás vagy a feldolgozás során.
- Miért csökkentjük: esztétika; nehezíti a feldolgozást; rontja a tömöríthetőséget.
- Alapfeltevés: egy pont hasonló a környezetéhez. A zaj véletlen, oda nem illő érték.
- Probléma: vékony vonalak, objektumszélek.

**Szűrők**

| Függvény | Elv | Hatás / mikor |
|---|---|---|
| `blur(src, dst, Size)` | környezeti átlag; a távoli pontok is erősen hatnak | csökkenti a zajt, homályosít, a képen eredetileg nem szereplő értékeket hozhat be |
| `GaussianBlur(src, dst, Size, σx, σy)` | súlyozott átlag; a közeli pontok többet számítanak | zajcsökkentés; nagyobb kernel vagy σ → homály, élek és vonalak sérülnek; új értékeket hozhat be |
| `medianBlur(src, dst, int k)` | a környezet mediánja | a megfelelő méret teljesen eltávolíthatja a zajt; erős hatás az élekre, eltüntetheti a kis objektumokat és vékony vonalakat; **nem hoz be új értéket** → mélységkép, fekete-fehér kép; só-bors zajra (3×3) ajánlott |
| `bilateralFilter(src, dst, d, σColor, σSpace)` | két kernel szorzata: térbeli közelség (σSpace) × színhasonlóság (σColor); a kernel a pont környezetétől függ | kevéssé mossa el az éleket, **lassú**; valós időben d = 5; erős elmosáshoz akár σ > 150 |
| képátlagolás `(1/n)·Σ I_k` (`accumulate`) | sok kép ugyanarról a jelenetről | független, normális eloszlású, 0 várható értékű zaj ellen (pl. áthaladó emberek eltüntetése) |

- Az akkumulátor legyen `CV_64FC3`. A végén `convertTo(dst, CV_8U, 1.0/n)`.

## 5. Küszöbölés (gyak4)

**Elv**
- Feltevés: az objektum világosabb a háttérnél (vagy fordítva).
- Olyan küszöböt keresünk, amelynél az előtér- és a háttérpontok szétválnak.
- **Bináris küszöbölés**: kétszintű képet ad. `I'(p) = v1`, ha `I(p) ≤ k`, különben `v2`. Az eredmény általában fekete-fehér.

**`threshold(src, dst, kuszob, maxErtek, eljaras)`**

| Eljárás | dest(p) |
|---|---|
| `THRESH_BINARY` | maxErtek, ha src(p) > kuszob; különben 0 |
| `THRESH_BINARY_INV` | 0, ha src(p) > kuszob; különben maxErtek |
| `THRESH_TOZERO` | src(p), ha src(p) > kuszob; különben 0 |
| `THRESH_TRUNC` | kuszob, ha src(p) > kuszob; különben src(p) |
| `THRESH_OTSU` (kombinálható) | automatikus küszöb |
| `THRESH_TRIANGLE` (kombinálható) | automatikus küszöb |
| `THRESH_DRYRUN` \| OTSU/TRIANGLE | csak a küszöbértéket adja vissza |

- **Otsu**: az a küszöb, amelynél az előtérhez és a háttérhez sorolt pontok intenzitásának szórása (előtér szórása + háttér szórása) minimális.
- **Háromszög módszer**: a küszöböt a hisztogram alakja alapján határozza meg.
- **`DRYRUN`**: nem készít képet. Ha az eredménykép üres volt, üres is marad.
- **Vágás** (TOZERO, TRUNC): a bináristól abban tér el, hogy a küszöb alá (vagy fölé) eső értékeket meghagyja.
- Küszöbölés hasonlítóoperátorral is lehet: `img < k`.
- Utána só jellegű zaj (1 pixeles fehér foltok) ellen kis mediánszűrő.
- Színes képnél érdemes jó csatornát (`split`) vagy jobb színteret választani.

**Sávműveletek** (0 < k1 < k2 < L)
- **Sávkiemelés**: `v1`, ha k1 ≤ I(p) ≤ k2, különben `v2`.
  - OpenCV: `inRange(src, Scalar k1, Scalar k2, dst)`.
  - Szürke és színes képen is működik; mindig egycsatornás fekete-fehér képet ad (`CV_8UC1`).
- **Sávkivágás**: a sávon belül I(p) marad, kívül v lesz.
- **Sávkizárás**: a sávon kívül marad meg az érték.
- **Megvalósítás**:
  1. Klónozd a képet.
  2. `inRange` → a sáv maszkja.
  3. Kivágásnál invertáld a maszkot; kizárásnál ez a lépés elmarad.
  4. `img.setTo(0, maszk)`.

**Küszöb az előtér aránya alapján**
- Akkor jó, ha egy sorozatban az előtér–háttér arány közel állandó (űrlapok, ábra nélküli könyvek).
- Brute force: 256 küszöb × `countNonZero`. Legrosszabb esetben 512-szer járja be a képet.
- Hisztogrammal:
  1. Számítsd ki a hisztogramot (n lépés).
  2. Összegezd 0-tól, amíg az összeg el nem éri az előtérpontok számát (legfeljebb 256 lépés).
  3. Küszöbölj (n lépés). Összesen 2n + 256.

**`calcHist(kepek, csatornak, maszk, hiszto, meretek, tartomanyok, akkumulalt)`**
- `kepek`: `vector<Mat>`.
- `csatornak`: melyik kép melyik csatornája; képenként 0-tól számozva.
- `maszk`: `CV_8UC1`, csak a fehér pontokat veszi figyelembe; ha nincs, `noArray()`.
- `meretek`: hány szint (bin) legyen.
- `tartomanyok`: pl. [0, 255]; HSV H-csatornánál [0, 179]. Össze kell hangolni a méretekkel.
- `akkumulalt = true`: a képek között nem nullázza a hisztogramot.
- Az eredmény float.

**Adaptív küszöbölés** (lokális környezetre értelmezett)
- `adaptiveThreshold(src, dst, maxVal, adaptiveMethod, thresholdType, blockSize, C)`.
- `adaptiveMethod`:
  - `ADAPTIVE_THRESH_MEAN_C`: küszöb = a blokk alatti pontok átlaga − C;
  - `ADAPTIVE_THRESH_GAUSSIAN_C`: küszöb = a blokk alatti pontok súlyozott átlaga − C.
- `thresholdType`: `THRESH_BINARY` vagy `THRESH_BINARY_INV`.
- `blockSize`: az ablak mérete. Példák: QR-kód 41 / C = 5; retina érhálója 15 / C = 5.

**Videó**
- `VideoCapture cap; cap.open(fájl)`.
- Sikeres megnyitás ellenőrzése: `cap.isOpened()`.
- Képkockák olvasása ciklusban: `cap >> img`. Ha `img.empty()`, vége a videónak.

## 6. Morfológia (gyak5)

**Szerkesztőelem (struktúraelem) S**: ponthalmaz, pl. kereszt: {(0,0), (−1,0), (1,0), (0,−1), (0,1)}.
- Létrehozás: `getStructuringElement(MORPH_CROSS | MORPH_RECT | MORPH_ELLIPSE, Size)`.

**Erózió**: `(I ⊖ S)(x, y) = min_{s∈S} I(x + s.x, y + s.y)`
- Az S alá eső pontok minimuma kerül a pont helyére.
- Bináris képen: ha S alá 0 esik, a középpont háttérponttá válik.
- Hatás: csúcsok, kiugró részek pusztulnak („a tenger bekebelezi a partmenti részeket”).
- Szürke képen sötétít. OpenCV: `erode(src, dst, S)`.

**Dilatáció**: `(I ⊕ S)(x, y) = max_{s∈S} I(x + s.x, y + s.y)`
- Az S alá eső pontok maximuma kerül a pont helyére.
- Bináris képen: ha S alá 255 esik, a középpont előtérponttá válik.
- Hatás: partmenti részek, völgyek feltöltése.
- Szürke képen világosít. OpenCV: `dilate(src, dst, S)`.

> Erózió és dilatáció **nem** inverz műveletei egymásnak. A kettő egymás után nyitás vagy zárás, ami nem adja vissza az eredetit.

**`morphologyEx(src, dst, method, kernel)`**

| method | Definíció | Hatás |
|---|---|---|
| `MORPH_OPEN` (nyitás) | erózió, majd dilatáció | kis objektumok eltűnnek, szétszedhet objektumokat; zajtalanítás, a körvonal nagyjából helyreáll |
| `MORPH_CLOSE` (zárás) | dilatáció, majd erózió | kisebb lyukak eltűnnek, összeolvaszthat objektumokat |
| `MORPH_GRADIENT` | dilatált − erodált | élek, körvonal kiemelése |
| `MORPH_TOPHAT` | eredeti − nyitott | „csúcsdetektor”: kis objektumok, csúcsok, élek kiemelése (pl. csillagok a ködből, 5×5 téglalap) |
| `MORPH_BLACKHAT` | zárt − eredeti | „völgydetektor”: kisebb lyukak, sötét részek kiemelése |
| `MORPH_HITMISS` | bináris mintakeresés | adott alakú minta (pl. 3×3 kereszt) megkeresése; a minta helyei előtérpontok lesznek |

- A kernel méretének növelése erősíti a hatást.

**Középvonal és vékonyítás**
- **Középvonal (medial axis)**: a legnagyobb beírható körök középpontjai. Diszkrét képen csak közelíthető.
- **Vékonyító algoritmusok**: iteratívak. Minden lépésben törlik a törölhető pontokat, és leállnak, ha nincs változás.
- **Törölhető pont**: amelyik lokálisan nem bontja szét az 1-esekből álló mintát (8-szomszédság szerint).
  - Hit-or-miss maszkokkal és ezek 90, 180, 270 fokkal elforgatott változataival keressük.
  - Lépés: `I' = I − hit_and_miss(I, maszk_i)`.
- **Morfológiai váz** (ciklusban, kereszt S-sel):
  1. `eroded = erode(mask)`.
  2. `tmp = mask − dilate(eroded)`.
  3. `skel |= tmp`.
  4. Másold `eroded`-et `mask`-ba.
  5. Ha `mask` üres, vége; különben újra 1.
- **Buktató**: a 4. lépés `copyTo` vagy `clone`, **nem `mask = eroded`**. Az értékadás sekély másolat, így a két változó ugyanazt az adatot látná.

## 7. Élkeresés (gyak6)

- **Él**: a képfüggvény hirtelen változása. Típusai: lépcsős, rámpaszerű, tetőszerű, vonalszerű. Felvételeken zajos formában jelennek meg.

**Gradiens**
- Folytonos függvénynél a parciális deriváltak: ∂f/∂x, ∂f/∂y.
- Diszkrét esetben különbségekkel közelíthető.
- Gradiens erőssége: **G = √(Gx² + Gy²)**. Iránya: **θ = arctan(Gy/Gx)**.
- **2×2-es keresztdifferencia**:
  - G1(x,y) = I(x,y) − I(x+1,y+1);
  - G2(x,y) = I(x+1,y) − I(x,y+1);
  - G ≈ |G1| + |G2|.
  - 2-2 pontra épít, ezért a kiugró értékek erősen hatnak.

**Konvolúció**
- Lépések:
  1. A kernel tükörképét a pontra illesztjük.
  2. Kiszámítjuk a kernel és az alatta lévő pixelek szorzatösszegét.
  3. Az eredményt az eredménykép (x,y) pontjába írjuk.
  4. Ismételjük, amíg van feldolgozatlan pont.
- A mélytanuló gépi látás alapköve; fontos eleme a jellemzőkinyerésnek.

**Sobel**
- x irányú kernel:

  ```
  -1 0 1
  -2 0 2
  -1 0 1
  ```

- y irány: `Sobel(src, dy, ddepth, 0, 1)`. x irány: `Sobel(src, dx, ddepth, 1, 0)`.
- **ddepth** (a kimenet típusa):
  - `CV_32F`: a gyökvonás miatt (G = `sqrt(dx.mul(dx) + dy.mul(dy))`);
  - `CV_16S`: előjeles érték kell, közelítés G ≈ |dx| + |dy|.
- Megjelenítés bájtként: **`convertScaleAbs`**.
- Élkép: a gradiens erősségének küszöbölésével (a hamis élek elnyomására).

**Első vs. második derivált**
- **f′** (az érintő meredeksége): gyors változás → potenciális él. Rámpaszerű élnél „mindenhol” jelez → pontatlan élek.
- **f″** (az érintő meredekségének változása): a ferde szakaszon nem jelez (ott f′ konstans), de kétszer jelez. Az él a **nullaátmenetnél** van. Elmosódott éleknél pontosabb lehet, mint a Sobel.

**Laplace**
- Folytonos alak: ∂²f/∂x² + ∂²f/∂y².
- Diszkrét alak: [I(x+h,y) + I(x−h,y) − 2I(x,y)]/h² + [I(x,y+h) + I(x,y−h) − 2I(x,y)]/h².
- Maszkok (erősséget adnak, irányt nem):

  ```
  4-szomszédság   8-szomszédság
   0  1  0         1  1  1
   1 -4  1         1 -8  1
   0  1  0         1  1  1
  ```

- `Laplacian(src, dst, CV_16S, ksize)`, majd `convertScaleAbs`. A gyakorlaton előtte Gauss-szűrés.
- **Nullaátmenet-kereső**: 255, ha a Laplace értéke 0, vagy két szomszéd előjele ellentétes; különben 0.

**Canny lépései**
1. Simítás (Gauss).
2. Gradiensszámítás (OpenCV-ben Sobel).
3. Nem-maximum értékek elnyomása: lokálisan, az él irányára kb. merőlegesen.
4. Hiszterézis küszöbölés és élkövetés, th1 < th2:
   - gradiens > th2 → biztos élpont;
   - th1 < gradiens ≤ th2 → élpont, ha csatlakozik biztos élponthoz;
   - különben nem él.

- Szignatúra: `Canny(src, dst, th1, th2 [, sobelKernelMeret] [, L2grad = false])`.
- A bemenet és a kimenet is egycsatornás, 8 bites. `L2grad`: pontosabb, de lassabb gradiens-erősség.

**HoughCircles**
- `HOUGH_GRADIENT`:
  - Canny-re épül (Sobel-gradiens).
  - Azokat a köröket adja vissza, amelyek elég sok előtérponton mennek át.
  - `dp`: a felbontás inverze (1 = eredeti, 2 = felezett).
  - `minDist`: a körközéppontok közötti minimális távolság.
  - `param1`: a Canny felső küszöbe.
  - `param2`: hány ponton menjen át legalább a kör.
  - `minRadius`, `maxRadius`: a sugár határai.
  - Eredmény: `vector<Vec3f>` (x, y, r).
- Hangolás:
  - Túl sok kör → növeld `param2`-t (egy nagy kör sok pontot tartalmaz).
  - Túl kevés kör → csökkentsd.
  - Erősen eltérő körméretek esetén gond van, mert a kicsi és a nagy kör pontszáma eltér. Megoldás: méretenként külön detektálás.
- `HOUGH_GRADIENT_ALT`:
  - Scharr-gradiens.
  - `param2` = a kör tökéletessége (körszerűség); a tökéletes kör 1,0.
  - Digitális képen ne várj 1,0-t, tipikusan ~0,9.

## 8. Kontúrok I. (gyak8)

**`findContours(img, contours, [hierarchy,] mode, method)`**
- `img`: szürkeskálás, de binárisnak tekintett (0 vs. nem nulla). Régebbi verzióban (`InputOutputArray`) a kép megváltozhat.
- `contours`: `vector<vector<Point>>`.

| mode | Jelentés |
|---|---|
| `RETR_EXTERNAL` | csak a legkülső kontúrok |
| `RETR_LIST` | minden kontúr egy listában, kapcsolat nélkül |
| `RETR_CCOMP` | egy külső körvonal és egy lyuk alkot egy komponenst (hierarchia kell) |
| `RETR_TREE` | teljes fa: lyukban objektum, abban újabb lyuk… (hierarchia kell) |

| method | Jelentés |
|---|---|
| `CHAIN_APPROX_NONE` | minden kontúrpontot eltárol |
| `CHAIN_APPROX_SIMPLE` | csak a szükséges pontokat (pl. téglalapnál a 4 csúcsot) |

- A `CHAIN_APPROX_SIMPLE` **tömörítésre** (helytakarékosságra) jó, **nem** a kontúr közelítésére.

**`drawContours(img, contours, idx, color, thickness, lineType, hierarchy, maxLevel, offset)`**
- `img`: léteznie kell, és el kell férnie rajta a kontúrnak.
- `idx = −1`: minden kontúrt kirajzol.
- `thickness = −1` (`FILLED`): kitöltve rajzol.
- `maxLevel` (hierarchiával):
  - 0: csak az adott kontúr;
  - 1: a kontúr és a közvetlen gyerekei;
  - 2: a kontúr és az alatta lévő összes kontúr.
- `offset`: eltolás, pl. `(−r.x, −r.y)` kivágott kis maszkra rajzoláskor.

**Kontúrtulajdonságok**
- `contours[i].size()`: a pontok száma (függ a method-tól!).
- `arcLength(c, true)`: ívhossz; `true` = zárt kontúr.
- `contourArea(c)`: a bezárt terület.
- `boundingRect(c)`: befoglaló téglalap (kivágás: `src(rect)`).

**Poligonközelítés**
- `approxPolyDP(c, approx, eps, closed)`: `eps` = a poligon oldalának egy pontja legfeljebb ekkora távolságra lehet a legközelebbi kontúrponttól.
- `approxPolyN(c, approx, nside, epsilon_percentage, ensure_convex)`:
  - `nside`: hány oldalú legyen a poligon;
  - `epsilon_percentage`: mennyivel lehet nagyobb a poligon területe a kontúrénál.
- Rajzolás: `polylines`.

**Hu-momentumok, alakillesztés**
- Hu-momentumok: alakleírók, forgatásra és nagyításra invariánsak.
  - 1–2.: súlypont, megnyúlás;
  - 3–7.: aszimmetriák, görbületek.
- `matchShapes(c1, c2, mode, 0.0)`: két kontúr eltérése.
  - `CONTOURS_MATCH_I1`: logaritmus → finom részletek megkülönböztetése; zajérzékeny; közel tökéletesen egyező formákra.
  - `CONTOURS_MATCH_I2`: kevésbé zajérzékeny; a momentumok abszolút eltérése.
  - `CONTOURS_MATCH_I3`: a kiinduló sablon momentumaival normalizál, ezért a sablon ne legyen zajos.

**Konvex burok és völgypontok**
- `convexHull(points, hull, clockwise = false, returnPoints = true)`:
  - `returnPoints = true` → a burok csúcspontjai (`vector<Point>`);
  - `false` → a csúcsok indexei a points vektorban (`vector<int>`).
- **Völgypont (defect point)**: a két, burokkal érintkező pont közti szakaszon a kontúrtól legtávolabbi pont.
- `convexityDefects(contour, hull_int_indexek, vector<Vec4i>)`. A `Vec4i v` jelentése:
  - `v[0]`: a völgypont előtti érintkező pont indexe;
  - `v[1]`: a völgypont utáni érintkező pont indexe;
  - `v[2]`: a völgypont indexe;
  - `v[3]`: a becsült mélység; pixelben ≈ `v[3]/256.0`.
- Az indexek a kontúr pontjaira mutatnak: a völgypont `contour[v[2]]`.

## 9. Kontúrok II.: hierarchia (gyak9)

- `findContours(img, contours, hierarchy, mode, method)`, ahol `vector<Vec4i> hierarchy`. Az i. kontúrhoz a `hierarchy[i]` tartozik.
- `hierarchy[i]` elemei:

  | Index | Jelentés |
  |---|---|
  | `[0]` | a következő kontúr indexe (azonos szinten) |
  | `[1]` | az előző kontúr indexe (azonos szinten) |
  | `[2]` | az első gyerek indexe |
  | `[3]` | a szülő indexe |

  Ha valamelyik nem létezik, az értéke **−1**.
- Ha az objektumnak van lyuka, akkor `hierarchy[i][2] != −1`.
- **`RETR_CCOMP`**
  - `hier[i][3] == −1` → külső kontúr (objektum, esetleg zaj).
  - Különben üreg (lyuk).
  - Példa: a lyukak aránya = Σ lyukterület / objektumterület.
- **`RETR_TREE`**: tetszőleges mélység. Példák:
  - perec = szülő nélküli kontúr 3 gyerekkel;
  - űrlapmezők: gyerek → unoka → következő.
- A `maxLevel` a `drawContours`-ban `CCOMP`-nál nem segít, `TREE`-nél használható.
- **Objektum kivágása maszkkal**:
  1. Vedd a befoglaló téglalapot (r), és vágd ki a színes képből (small).
  2. Hozz létre egy small méretű fekete maszkot.
  3. Rajzold rá a kontúrt `FILLED`-del, `(−r.x, −r.y)` eltolással.
  4. Invertáld a maszkot.
  5. A small képen `setTo(0, maszk)`.

## 10. Klaszterezés, jellemzők, alakleírók (gyak9 – klaszterezés)

**Klaszterezés**
- Felügyelet nélküli gépi tanulás.
- Bemenet: címke nélküli minták, X = {x1…xn}, minden minta egy jellemzővektor.
- Cél: rejtett struktúra feltárása. Csoportokat képez úgy, hogy az egy klaszterbe tartozó minták hasonlóbbak egymáshoz, mint más klaszterek mintáihoz.
- Haszna: csoportok feltárása, kiugró minták megtalálása, hiányzó adatok pótlása.
- A klaszterező nem ismeri a címkéket. Ha ismernénk őket, felügyelt tanulást alkalmaznánk.
- Folyamat:
  1. Jellemzővektor minden mintához.
  2. Opcionális előfeldolgozás: normalizálás, dimenziócsökkentés.
  3. Klaszterezés.
  4. Vizualizáció ellenőrzésként.

**k-means (K-közép)**
1. Válassz k középpontot: véletlenszerűen, egymástól távoli pontokat, vagy előzetes ismeret alapján.
2. Ismételd, amíg van érdemi változás (és az iterációszám egy határ alatt van):
   - sorold be minden mintát a legközelebbi középponthoz (vektortávolság alapján);
   - számold újra a középpontokat.

- **`kmeans(data, k, labels, TermCriteria, attempts, flags, centers)`**
  - `data`: **`CV_32F`** jellemzőmátrix, soronként egy minta. A távolságszámításhoz gyökvonás kell, ezért float.
    - Képből: `img.convertTo(f, CV_32FC3)`, majd `f.reshape(1, rows*cols)` → rows·cols × 3-as mátrix.
  - `k`: a klaszterek (maximális) száma.
  - `labels`: int (`CV_32S`); az i. sor klasztere. `RANDOM_CENTERS`-nél üres `Mat`.
  - `TermCriteria(EPS | MAX_ITER, 100, 0.001)`: leállás max. iteráció vagy kis változás esetén. Ha nem konvergál, növeld.
  - `attempts`: a kísérletek száma.
  - `flags`: inicializálás, pl. `KMEANS_RANDOM_CENTERS`.
  - `centers`: k × jellemzőszám méretű, float. Egy klaszter átlagos jellemzői.
- Címkék visszaalakítása képpé: `labels.reshape(1, img.rows)`.
- Megjelenítéshez `convertTo(..., CV_8U, 255/(k−1))`, vagy klaszterenként véletlen szín.

**Színkvantálás**
- Cél: kevesebb szín minél kisebb információvesztéssel. Minden pixel a klaszterközéppontja (átlagszíne) színét kapja.
- Lab változat:
  1. Váltás valósra 1/255 szorzóval, majd `cvtColor(BGR2Lab)`.
  2. `centers.reshape(3, centers.rows)` → `Vec3f`.
  3. Vissza BGR-be, majd `convertTo(CV_8UC3, 255)`.

**Jellemzők**
- Ideális jellemző: azonos osztályban hasonló, különböző osztályok között eltérő. Problémafüggő.
  - Szeder vs. málna: szín.
  - Szeder vs. áfonya: alak (körszerűség) vagy textúra.
- Kategóriák:
  - intenzitás és színezet: szegmentálásra is jó lehet;
  - textúraleírók: szegmentálásra is jó lehet;
  - alakleírók: az objektumnak már meg kell lennie.
- **Textúra**
  - **LBP**: a 8 szomszéd összevetése a középponttal (`n_i > p` → 1, különben 0). A kapott bitsorozat előjel nélküli egész. Leíró: az ablakot 8×8-as vagy 16×16-os blokkokra osztjuk, és blokkonként LBP-hisztogramot készítünk.
  - **GLCM**: megadja, hogy egy (i, j) intenzitáspár hányszor fordul elő θ irányban, d távolságra. Előtte csökkentjük a szintek számát (4 vagy 8 szint); L szintnél a mátrix L×L-es. Haralick-jellemzők (a dián „Harlick”):
    - Kontraszt = Σ GLCM(i,j)·(i−j)²;
    - Energia = Σ GLCM(i,j)²;
    - Entrópia = Σ GLCM(i,j)·(−log₂ GLCM(i,j));
    - Homogenitás = Σ GLCM(i,j)/(1+|i−j|).
  - **HOG**: gradiensirány-hisztogram.
  - **Haar-jellemzők**, szűrőrendszerek válaszai (pl. MaximumResponse8: elforgatott szűrők közül a maximális válasz).

**Alakleírók**
- Az alapjuk: kontúr, maszk vagy a maszk alatti képrész.

| Leíró | Képlet / függvény |
|---|---|
| Terület | `contourArea` |
| Kerület | `arcLength(c, true)` |
| Befoglaló alakzatok | `boundingRect`, `minAreaRect` (min. területű, `RotatedRect`), `fitEllipse`, `minEnclosingCircle` |
| Konvexitás | konvex burok kerülete / objektum kerülete |
| Cirkularitás | terület / kerület², vagy 4π·terület / kerület² (körre maximális) |
| Kompaktság | kerület² / terület |
| Átmérő | a kontúr két legtávolabbi pontjának távolsága: max d(p,q) |
| Ekvivalens körátmérő | 2·√(terület/π) |
| Szálhossz / szálszélesség | 0,25·(kerület ± √(kerület² − 16·terület)) |
| Excentricitás | főtengely hossza / melléktengely hossza; a tengelyek pl. a befoglaló ellipszisből |

**Momentumok** (`Moments m = moments(kép/kontúr, binárisE)`)
- Bináris = igen: x, y csak az objektumpontok, I(x,y) = 1. Bináris = nem: I(x,y) a világosságkód.
- **Térbeli (geometriai)**: `m_pq = Σ_x Σ_y x^p y^q I(x,y)`. Mezők: `m.m00`, `m10`, `m01`, … `m03`.
- **Súlypont**: (m10/m00, m01/m00).
  - Bináris képen: a koordináták átlaga.
  - Szürkeskálás képen: az intenzitással súlyozott átlag.
- **Centrális**: `mu_pq = Σ Σ (x − x̄)^p (y − ȳ)^q I(x,y)`. Mezők: `m.mu11` … `mu03`.
- **Normalizált centrális**: `nu_pq = mu_pq / m00^(1 + (p+q)/2)`. Mezők: `m.nu..`.
  - `nu00 = 1`, `mu10 = mu01 = 0`, ezeket az OpenCV nem tárolja.
- **Hu**: `HuMoments(m, hu[7])`. A normalizált centrális momentumokból számolhatók.
  - Affin transzformációkra (skálázás, forgatás…) invariánsak. Digitálisan az eredeti és a transzformált objektum értékei kicsit eltérhetnek.
  - Hasznosak, ha a felismerés forgatásfüggetlen legyen.
  - Ne használd, ha a méret vagy az orientáció fontos.

**Normalizálás vs. standardizálás**
- Akkor kell, ha a jellemzők különböző skálán mérhetők (pl. terület [0, pixelszám], körszerűség [0, 1]), és az eljárás erre érzékeny.
- **Normalizálás**: átskálázás fix [a, b] tartományra, tipikusan [0, 1], ritkábban [−1, 1]. Hátrány: a kiugró értékek (min, max) határozhatják meg.
- **Standardizálás**: F′ = (F − μ)/σ (`meanStdDev`). Hátrány: haranggörbét feltételez.

---

## Tipikus buktatók (összesítés)

- **Sekély másolat**:
  - `B = A`, ROI (`a(rect)`) és érték szerint átadott `Mat` → közös adat; a módosítás az eredetin is megjelenik;
  - független másolat: `clone()` vagy `copyTo`;
  - vékonyításnál `mask = eroded` helyett `copyTo` kell.
- **`Size(width, height)`** = (oszlop, sor), a konstruktor `(rows, cols)`.
- **Színsorrend**: OpenCV-ben BGR, a 0. csatorna a kék.
- **HSV H** 8 biten 0–179. `calcHist`-nél a tartomány is [0, 179].
- **8 bites aritmetika szaturál**: `255 + x = 255`, `255/2 = 128`.
- **Eltérő méret vagy típus** pontonkénti műveletnél memóriahibához vezethet.
- **Float Lab kép pixele `Vec3f`**, nem `Vec3b`.
- **`equalizeHist` színes képen** csatornánként rossz; csak a V, L vagy Y csatornán.
- **Átlag- és Gauss-szűrő** új értékeket hoz be. Bináris képen vagy mélységképen medián kell.
- **Hisztogramnyújtás** min/max alapján kiugró zajjal nem működik.
- **`THRESH_DRYRUN`** nem készít képet.
- **`inRange`** mindig `CV_8UC1` maszkot ad.
- **Gradiens**: negatív értékek → `CV_16S`/`CV_32F`; gyökvonás → `CV_32F`; megjelenítés → `convertScaleAbs`.
- **`CHAIN_APPROX_SIMPLE`** tömörít, nem közelít; poligonközelítésre `approxPolyDP`.
- **`findContours`** bemenete binárisnak tekintett; régi verzióban módosíthatja a képet.
- **`convexityDefects`**:
  - `int` indexes hull kell (`returnPoints = false`);
  - a mélység `v[3]/256`;
  - az indexek a kontúrra mutatnak.
- **`HOUGH_GRADIENT_ALT`** `param2` = körszerűség; ne várj 1,0-t.
- **`kmeans`** bemenete `CV_32F`, soronként egy minta (`reshape`); a labels `int`.
- **ROI** csak teljesen a képen belül lehet.
