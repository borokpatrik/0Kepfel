# Képfeldolgozás ZH – GYAKORLATI PUSKA (OpenCV C++)

> Forrás: órai kódok (`../infok/kepfeldolgozas-main/`), e-learning kódok (`../infok/elearning/kodok/`), gyakorló feladatok (`../infok/gyakorlo_kepfeld.pdf`).
> Kész, futtatható megoldások: **`gyakorlo_megoldasok.cpp`** (ugyanebben a mappában).
> Képek: `../infok/elearning/kepek/...` – a ZH-n a .vcxproj mellé másold őket, vagy abszolút út: `"C:/.../cat3.jpg"`.

---

## 0. Sablon + ZH-túlélés

```cpp
#include <iostream>
#include <opencv2/core.hpp>     // Mat, Scalar, Rect, alap műveletek
#include <opencv2/highgui.hpp>  // imread, imshow, waitKey, trackbar
#include <opencv2/imgproc.hpp>  // cvtColor, threshold, szűrők, morfológia, kontúr
using namespace std;
using namespace cv;

int main() {
    Mat img = imread("cat3.jpg", IMREAD_COLOR);       // IMREAD_GRAYSCALE / IMREAD_UNCHANGED (alfa is)
    if (img.empty()) { cout << "nincs kep" << endl; return -1; }  // MINDIG ellenőrizd!
    imshow("img", img);
    waitKey();      // nélküle az ablak azonnal bezárul / nem rajzol ki
    return 0;
}
```

**Tanári tanácsok (e-learning ZH info) + tapasztalat:**
- **A maszk legyen 1 csatornás (CV_8UC1)!** `copyTo`, `setTo`, `findContours`, `countNonZero` ezt várja. Színes képből maszk: `cvtColor→GRAY` vagy `split` vagy `inRange`.
- Pixel-elérés típusa a kép típusától függ: `uchar` (8UC1), `Vec3b` (8UC3), `Vec3f` (32FC3), `float` (32FC1), `short` (16S), `int` (32S).
- Minden részeredményt `imshow`-olj – a következő lépés paramétere ettől függ.
- Debug módban fuss: az OpenCV assert megmondja, ha rossz a csatornaszám / típus / szűrőméret (páratlan kell!).
- Ne ragadj le, menj tovább, utána vissza.

---

## 1. Mat alapok

| Mit | Kód | Megjegyzés |
|---|---|---|
| sorok / oszlopok | `img.rows`, `img.cols`, `img.size()` | `Size(width=cols, height=rows)` |
| típus / csatorna | `img.type()==CV_8UC3`, `img.channels()` | `CV_8UC1`=szürke, `CV_8UC3`=BGR |
| új kép | `Mat m(rows, cols, CV_8UC3);` | **szemét** van benne → `setTo`! |
| fekete | `Mat::zeros(img.size(), img.type())` | |
| adott színnel | `Mat m(img.size(), img.type(), Scalar(255,0,0));` | **BGR!** → ez KÉK |
| kitöltés | `m.setTo(Scalar(0,0,255));` / `m.setTo(255);` | piros / fehér |
| azonos méret+típus | `Mat d(img.size(), img.type());` | |
| **sekély másolat** | `Mat b = img;` | ugyanaz az adat! b módosítása img-t is módosítja |
| **mély másolat** | `Mat b = img.clone();` vagy `img.copyTo(b);` | független |
| átméretez | `resize(img, dst, Size(200,200));` / `resize(bg, bg, fg.size());` | |
| konvertálás | `img.convertTo(f, CV_32FC3, 1/255.0);` | skálázás 3. paraméter |
| ment | `imwrite("macska_stud.png", mask);` | kiterjesztés dönti el a formátumot |

**Színek BGR sorrendben!** `Scalar(B,G,R)`: kék `(255,0,0)`, zöld `(0,255,0)`, piros `(0,0,255)`, sárga `(0,255,255)`, fehér `(255,255,255)`.

**Paraméterátadás (órai fakítás példa):**
```cpp
void fakit(Mat img)                    { img += 100; }        // az EREDETI is változik! (Mat = fejléc + közös adat)
void fakit2(const Mat img, Mat& dest)  { dest = img + 100; }  // & kell, mert dest új adatot kap (új fejléc)
```
→ Konvenció: `void f(const Mat src, Mat& dest)`.

**Mátrix-aritmetika telítéses** (8 bit: 0 alá / 255 fölé nem megy):
```cpp
dest = 255 - img;                          // invertálás (1 csatorna)
dest = Scalar(255,255,255) - img;          // invertálás (3 csatorna)
Mat res = a*fg + (1-a)*bg;                 // alfa-keverés (azonos méret+típus!)
```

---

## 2. ROI – kép része (Rect)

```cpp
Rect r(x, y, width, height);               // x = oszlop, y = sor, bal felső saroktól
Mat part = img(r);                         // SEKÉLY: part módosítása az img-t módosítja!
Mat crop = img(r).clone();                 // önálló kivágás (mentéshez)
img(Rect(0,0,img.cols,img.rows/2)).setTo(Scalar(0,255,255));   // felső fél sárgára
kicsi.copyTo(nagy(Rect(x, y, kicsi.cols, kicsi.rows)));         // beillesztés (méret egyezzen!)
kicsi.copyTo(nagy(r), mask);               // csak a maszk fehér részén (órai griff/kurama)
Scalar atlag = mean(img(r));               // átlagszín: atlag[0]=B, [1]=G, [2]=R
```
Kép közepére: `Rect(bg.cols/2 - k.cols/2, bg.rows/2 - k.rows/2, k.cols, k.rows)`.
Alsó sarokba (órai mormota): `Rect(0, dest.rows - img.rows, img.cols, img.rows)`.
Kilógó Rect → assert hiba! (`0<=x`, `x+w<=cols`, `y+h<=rows`).
Fehér hátterű kép maszkja trükkel (griff): `Mat mask = Scalar(255,255,255) - logo;` (3 csatornás maszk is elfogadott copyTo-nál, ha a kép is 3 csatornás).

---

## 3. Pixelek elérése

```cpp
// at<T>(SOR, OSZLOP)  ==  at<T>(y, x)
uchar  v = gray.at<uchar>(i, j);
Vec3b  c = img.at<Vec3b>(i, j);   // c[0]=B c[1]=G c[2]=R
img.at<Vec3b>(i, j) = Vec3b(0,0,255);
img.at<Vec3b>(1, 2)[2] = 0;       // egy komponens
Vec3f  L = lab.at<Vec3f>(0, 0);   // float kép (Lab 32F)

for (int i = 0; i < img.rows; ++i)        // i = sor = y
    for (int j = 0; j < img.cols; ++j)    // j = oszlop = x
        if (mask.at<uchar>(i, j)) pts.push_back(Point(j, i));   // !!! Point(x=j, y=i) FORDÍTVA
```

**Típusos mátrix** (rövidebb írás, órai tehénszínező):
```cpp
Mat_<Vec3b> hs = hsv;              // fejléc, közös adat
for (auto& p : hs) if (p[0] > 130) { p[0] = 10; p[2] -= 20; }   // range-for minden pixelen (& kell!)
Mat_<uchar> g = gray;  g(i, j) = 0;  // at<> nélkül
```
Pixelenkénti feltétel (órai előtérmásoló): `if (c[0] < 245 || c[1] < 245 || c[2] < 245) bg.at<Vec3b>(i,j) = c;` (nem fehér → másol).
Ugyanez beépített függvénnyel (gyorsabb, ZH-n ezt használd): `inRange(fg, Scalar(0,0,0), Scalar(240,240,250), mask); fg.copyTo(bg, mask);`

---

## 4. Színterek

```cpp
cvtColor(img, gray, COLOR_BGR2GRAY);
cvtColor(gray, bgr, COLOR_GRAY2BGR);   // szürkére színes rajzhoz
cvtColor(img, hsv, COLOR_BGR2HSV);     cvtColor(hsv, img, COLOR_HSV2BGR);
cvtColor(img, lab, COLOR_BGR2Lab);     cvtColor(lab, img, COLOR_Lab2BGR);
vector<Mat> chs;  split(img, chs);     // chs[0]=B, [1]=G, [2]=R   (HSV-nél H,S,V; Lab-nál L,a,b)
merge(chs, img);
```

**HSV OpenCV-ben (8 bit):** H = **0–179** (fok/2!), S = 0–255, V = 0–255.

| szín | H kb. |
|---|---|
| piros | 0–10 és 170–179 (körbeér! → két inRange, maszkok `|`) |
| narancs | 10–25 (órai narancs: 0–30) |
| sárga | 25–35 |
| zöld | 35–85 |
| kék | 100–125 (órai mormota kék háttér: 80–160) |
| lila / magenta | 125–160 (tennis_balls lila labda: **125–155, S≥80**) |

Alacsony S = szürkés (a H ott megbízhatatlan) → S alsó határral szűrd ki.

**Színre maszk + másolás (órai narancs/mormota):**
```cpp
cvtColor(img, hsv, COLOR_BGR2HSV);
inRange(hsv, Scalar(0,0,0), Scalar(30,255,255), mask);   // [alsó, felső] mindkettő BEZÁRÓLAG → 8UC1
dest = Mat::zeros(img.size(), img.type());
img.copyTo(dest, mask);                                   // csak ahol mask != 0 (HSV csak a döntéshez kell!)
img.copyTo(dest(r), 255 - mask);                          // háttér kizárása (invertált maszk)
```

**Lab színkülönbség (CIE76 ΔE) – FLOAT-ban kell!**
```cpp
void convert(const Mat img, Mat& lab) {           // 8U Lab: L 0..255-re skálázott, a,b +128 eltolt → pontatlan
    Mat f; img.convertTo(f, CV_32FC3, 1/255.0);   // 0..1 közé
    cvtColor(f, lab, COLOR_BGR2Lab);              // float: L 0..100, a,b kb. -127..127
}
double dE = norm(lab.at<Vec3f>(0,0) - lab.at<Vec3f>(lab.rows-1,0));   // két pont
// két kép átlagos különbsége (padlólapok):
Mat d = l1 - l2;  Mat d2 = d.mul(d);  vector<Mat> c; split(d2, c);   // mul = elemenkénti szorzás
Mat E; sqrt(c[0]+c[1]+c[2], E);  double atl = mean(E)[0];
```
Kategóriák: <0.5 nem látható, <1.5 alig, <3 érzékelhető, <6 jól látható, felette nagy.

---

## 5. Hisztogram, kontraszt

### 5.0 A tanári `histo.h` / `histo.cpp` (hisztogram KIRAJZOLÁS)

Az OpenCV-ben nincs kész "mutasd a hisztogramot" függvény → a tanár adott egy segédet.
Fájlok: `infok/elearning/kodok/Gyakorlat_-_Képjavítás/histo.h` + `histo.cpp` (a saját repódban is: `infok/kepfeldolgozas-main/`).

**Projektbe tétel (VS):** mindkét fájlt másold a `main.cpp` mellé → Solution Explorer → *Header Files* jobb klikk → *Add → Existing Item* → `histo.h`; *Source Files* → *Add → Existing Item* → `histo.cpp`. (Ha a .cpp nincs a projektben: `LNK2019 unresolved external symbol Histo::showHisto` linker hiba!) Részletek: `setup.md`.

```cpp
#include "histo.h"            // idézőjel = saját fájl a projekt mappájából (nem <...>)

Histo::showHisto(img);                      // 1 v. 3 csatornás 8 bites kép; ablak "histo", vár billentyűre (wait=0)
Histo::showHisto(img, "eredeti hiszto", 1); // saját ablaknév; wait=1 → NEM áll meg, mehet tovább a program
Histo::showHisto(dest, "utana");            // összehasonlításhoz: előtte/utána két ablak
// 3 csatornásnál 3 ablak: "cim-B", "cim-G", "cim-R" (csatornánként színezve)

Mat h;  Histo::calcHistoC1(gray, h);        // csak számolás: 256x1, CV_32S (int!) → h.at<int>(i) = i értékű pixelek száma
vector<Mat> hs;  Histo::calcHistoC3(bgr, hs);   // hs[0]=B, hs[1]=G, hs[2]=R hisztogram
```
Belül (érdemes érteni, akár ZH-n le is lehet írni):
```cpp
histo = Mat::zeros(256, 1, CV_32S);                 // 256 "rekesz", mind 0
for (int i = 0; i < img.rows; i++)
    for (int j = 0; j < img.cols; j++)
        histo.at<int>(img.at<uchar>(i, j))++;       // a pixel értéke = index → az a rekesz nő
```
Rajzolás: `minMaxLoc`-kal megkeresi a legmagasabb oszlopot, 200 px-re skáláz, `line`-nal oszloponként rajzol.

### 5.1 Hisztogram számolás OpenCV-vel (`calcHist`)

```cpp
// histo.h (tanári): Histo::showHisto(img, "cim", 1);   (1 vagy 3 csatornás 8 bites)
// Histo::calcHistoC1 → CV_32S (int!)  → histo.at<int>(i)
// cv::calcHist        → CV_32F (float) → histo.at<float>(i)
void createHisto(const Mat img, Mat& histo) {
    vector<Mat> kepek{ img };  vector<int> cs{ 0 };  vector<int> meret{ 256 };
    vector<float> tart{ 0.f, 256.f };              // felső határ KIZÁRÓ → 256 (255-tel a 255-ös érték kimarad)
    calcHist(kepek, cs, noArray(), histo, meret, tart, false);   // histo: 256x1 CV_32F
}
```
> ⚠ Saját órai kódban (`kep.txt`): `calcThreshold` a `Histo::calcHistoC1`-et hívja, de `at<float>`-tal olvas → **hibás** (int-et kell). `main.cpp` `find_th`-ból hiányzik a `return -1;` a ciklus után.

**Előtér-arány alapú küszöb** (pl. legsötétebb 10% = előtér):
```cpp
int find_th(const Mat img, float arany = 0.1f) {
    Mat h; createHisto(img, h);
    double s = 0, n = img.rows * img.cols * arany;
    for (int i = 0; i < 256; ++i) { s += h.at<float>(i); if (s >= n) return i; }
    return -1;
}   // → threshold(img, d, th, 255, THRESH_BINARY_INV);
```

**Hisztogram-nyújtás (kontrasztnyújtás):**
```cpp
double mn, mx; minMaxLoc(img, &mn, &mx);
Mat dest = (img - mn) * (255.0 / (mx - mn));
```
**Kiegyenlítés:** `equalizeHist(gray, dest);` (csak 8UC1!)

**Színes kiegyenlítés – Lab (gyakorló 6):**
```cpp
cvtColor(img, lab, COLOR_BGR2Lab);  split(lab, ch);
equalizeHist(ch[0], ch[0]);         // csak L (világosság)!
merge(ch, lab);  cvtColor(lab, dest, COLOR_Lab2BGR);
```
*Miért Lab?* Ott a világosság (L) külön csatornán van, a színinformáció (a, b) tőle független → csak a világosságot kiegyenlítve a színárnyalatok nem torzulnak. BGR csatornánkénti kiegyenlítés **színtorzulást** okoz (a csatornák aránya felborul, tanári `equalizeHistColor1` – "szintorzulashoz vezethet").
> ⚠ Saját órai kódban (`main.cpp`): HSV-be vált, `chs[0]`-t (a Hue-t!) egyenlíti, majd `COLOR_Lab2BGR`-rel vált vissza → kétszeresen rossz.

**Sok kép átlagolása (zaj / járókelők eltüntetése, KossuthSquare):**
```cpp
Mat acc = Mat::zeros(img.size(), CV_64FC3);
accumulate(img, acc);  ++n;                 // ciklusban
acc.convertTo(dest, CV_8UC3, 1.0/n);
```

---

## 6. Zajszűrés (simítás)

| Szűrő | Kód | Mire |
|---|---|---|
| átlagoló (box) | `blur(img, d, Size(k,k));` | gyors, élt is mos |
| Gauss | `GaussianBlur(img, d, Size(5,5), 1.6);` | élkeresés előtt, Gauss-zaj |
| **medián** | `medianBlur(img, d, 5);` | **só-bors zaj**, maszk tisztítása, élt jobban megtart. **k páratlan!** |
| bilaterális | `bilateralFilter(img, d, 9, sigmaColor, sigmaSpace);` | élmegőrző simítás. **in-place NEM megy** |

Méret trackbarból: `int k = max(2*r + 1, 3);` (mindig páratlan, ≥3).
```cpp
int r = 1; namedWindow("ablak"); createTrackbar("sugar", "ablak", &r, 50);
while (waitKey(30) != 'q') { medianBlur(img, d, max(2*r+1,3)); imshow("ablak", d); }
```
Küszöbölt maszk tisztítása: `medianBlur(mask, mask, 5);` (órán szinte mindig küszöbölés után).

---

## 7. Küszöbölés

```cpp
double t = threshold(src, dst, th, 255, TIPUS);   // src 1 csatornás! visszaadja a használt küszöböt (Otsu-nál hasznos)
```
| Típus | Eredmény (p > th ? A : B) |
|---|---|
| `THRESH_BINARY` | 255 : 0  → **világos előtér** |
| `THRESH_BINARY_INV` | 0 : 255 → **sötét előtér** (tárgy sötét, háttér fehér) |
| `THRESH_TOZERO` | p : 0 → **"vágás"**: előtér intenzitása megmarad, háttér 0 |
| `THRESH_TOZERO_INV` | 0 : p |
| `THRESH_TRUNC` | th : p |
| `THRESH_OTSU` (`| BINARY` / `| BINARY_INV`) | **automatikus** küszöb (bimodális hisztogram), a megadott th-t figyelmen kívül hagyja |

```cpp
threshold(gray, mask, 100, 255, THRESH_BINARY);                 // fix
threshold(gray, mask, 0, 255, THRESH_BINARY | THRESH_OTSU);     // automatikus (globális)
threshold(gray, vag, 95, 255, THRESH_TOZERO);                   // vágás
inRange(gray, 165, 213, mask);                                  // sávkivágás [165..213] → 255
img.setTo(0, 255 - mask);                                       // sávon kívül fekete
adaptiveThreshold(gray, d, 255, ADAPTIVE_THRESH_MEAN_C, THRESH_BINARY, blockSize /*páratlan ≥3*/, C);
//  pixel előtér, ha > (blockSize×blockSize környezet átlaga − C). Egyenetlen megvilágításnál (szkennelt lap, zh.jpg).
//  ADAPTIVE_THRESH_GAUSSIAN_C: súlyozott átlag. Lassabb mint a globális → csak ha az nem megy.
```
Melyik csatornán küszöböljek? `split` → nézd meg B/G/R-t, amelyiken legjobban elválik (órai madár: `chs[0]`+Otsu).
Több küszöb kipróbálása: ciklus `th=20..240`, mindegyik külön ablakban (`kuszob_fix.cpp`) vagy trackbar.

---

## 8. Morfológia (bináris maszkon!)

```cpp
Mat se = getStructuringElement(MORPH_RECT /*| MORPH_ELLIPSE | MORPH_CROSS*/, Size(k,k));
erode(mask, d, se);     // fehér zsugorodik, kis fehér zaj eltűnik (MIN a környezetben)
dilate(mask, d, se);    // fehér hízik, kis fekete lyukak eltűnnek (MAX)
morphologyEx(mask, d, MORPH_OPEN,  se);   // erózió→dilatáció: fehér ZAJ eltávolítás, alak nagyjából marad
morphologyEx(mask, d, MORPH_CLOSE, se);   // dilatáció→erózió: LYUKAK, rések betömése
morphologyEx(img,  d, MORPH_GRADIENT, se);// dilatált − erodált = körvonal
morphologyEx(img,  d, MORPH_TOPHAT, se);  // eredeti − nyitott = kis világos részletek (csillagok egyenetlen háttéren)
morphologyEx(img,  d, MORPH_BLACKHAT, se);// zárt − eredeti = kis sötét részletek
morphologyEx(mask, d, MORPH_HITMISS, se); // pontos minta illesztése (pl. kereszt jelölések), csak 8UC1
```
- Körvonal: `dilate(m)-m` (külső) vagy `m-erode(m)` (belső).
- Nagyobb SE = erősebb hatás, de az alak is torzul (kutya orra).
- **Szélénél lyuktömés (CLOSE) hibázhat** → `BORDER_CONSTANT, 0` vagy `copyMakeBorder` + visszavágás:
```cpp
morphologyEx(m, d, MORPH_CLOSE, se, Point(-1,-1), 1, BORDER_CONSTANT, 0);
// vagy:
copyMakeBorder(m, tmp, r, r, r, r, BORDER_CONSTANT, Scalar(0));
dilate(tmp, tmp, se); erode(tmp, tmp, se);
d = tmp(Rect(r, r, m.cols, m.rows)).clone();
```
- Iteráció: `erode(m, d, se, Point(-1,-1), 3);`
- Fehér pixelek száma: `countNonZero(mask)` (pl. arány: `countNonZero(mask(r))`).
- Váz (skeleton, ismételt): `er=erode(m); tmp = m - dilate(er); skel |= tmp; m = er;` amíg `countNonZero(m)>0`.

**Hit-or-miss pontgyűjtés (órai sejt, a te kódod):**
```cpp
split(img, chs); threshold(chs[2], mask, 250, 255, THRESH_BINARY);    // piros jelölések (R csatorna)
morphologyEx(mask, hm, MORPH_HITMISS, getStructuringElement(MORPH_CROSS, Size(3,3)));
for (i..) for (j..) if (hm.at<uchar>(i,j)) pts.push_back(Point(j,i));
for (Point p : pts) drawMarker(dest, p, Scalar(0,255,0), MARKER_SQUARE, 10, 2);
```

---

## 9. Élkeresés

```cpp
GaussianBlur(gray, gray, Size(5,5), 1.6);      // előtte zaj tompítás!
Mat gx, gy, g, g8;
Sobel(gray, gx, CV_16S, 1, 0);   // x-derivált → FÜGGŐLEGES élek
Sobel(gray, gy, CV_16S, 0, 1);   // y-derivált → VÍZSZINTES élek
g = abs(gx) + abs(gy);           // gradiens erősség közelítése
convertScaleAbs(g, g8);          // vissza 8U-ra (abs + telítés) → imshow-olható
// pontos: CV_32F-fel:  sqrt(gx.mul(gx) + gy.mul(gy), g);   (sqrt/mul float-ot kér)
threshold(g8, edges, 0, 255, THRESH_OTSU);     // élkép
Canny(gray, edges, th1, th1*3);  // hiszterézis küszöb (alsó:felső ≈ 1:2–1:3), vékony, összefüggő élek
Laplacian(gray, lap, CV_8U, 3);  // 2. derivált, ddepth = CV_8U ("egy bájtos előjel nélküli")
```
- Negatív derivált miatt **CV_16S / CV_32F** kell; 8U-nál a negatív rész levágódik.
- Roberts: `|a−d| + |b−c|` 2×2-n.
- Gradiens + fix küszöb: zaj vs. valódi él – a határ problémafüggő, az élek megszakadhatnak → Canny (élkövetés).
- **Hough kör:** `HoughCircles(gray, circles, HOUGH_GRADIENT, dp=2, minDist=10, cannyTh=80, minPoints=50, minR, maxR);` → `vector<Vec3f>`: `c[0]=x, c[1]=y, c[2]=r`; rajz: `circle(img, Point(c[0],c[1]), c[2], szin, 2);`. Ismert sugár → szűk minR..maxR (gyorsabb). Közép színe alapján szűrhető: `gray.at<uchar>(c[1], c[0])` (**y, x**!).

**Élek ráfestése (gyakorló 10 – "effekt"):** szürke → medián 7 → Laplace(CV_8U) → threshold 10 → dilate → `img.setTo(Scalar(0,0,0), edges);`

---

## 10. Kontúrok

```cpp
vector<vector<Point>> contours;  vector<Vec4i> hier;
findContours(mask, contours, hier, RETR_EXTERNAL, CHAIN_APPROX_NONE);   // mask: 8UC1 bináris, fehér = objektum
// RETR_EXTERNAL: csak külső | RETR_LIST: mind, hierarchia nélkül
// RETR_CCOMP: 2 szint (objektum + lyuk) | RETR_TREE: teljes fa
// CHAIN_APPROX_NONE: minden pont | CHAIN_APPROX_SIMPLE: egyenes szakaszok végpontjai
// hier[i] = [next, prev, firstChild, PARENT];   hier[i][3] == -1 → legkülső objektum
drawContours(img, contours, -1, Scalar(0,0,255), 2);         // -1 = mind; utolsó = vastagság
drawContours(mask2, contours, i, Scalar(255), FILLED);        // TELÍTVE (FILLED = -1) → lyukmentes maszk
```
| Tulajdonság | Kód |
|---|---|
| terület | `contourArea(c)` |
| kerület | `arcLength(c, true)` |
| befoglaló téglalap | `Rect b = boundingRect(c);` → `img(b)` kivágás (órai sas) |
| elforgatott téglalap | `RotatedRect rr = minAreaRect(c);` |
| befoglaló kör | `Point2f k; float r; minEnclosingCircle(c, k, r);` |
| konvex burok | `vector<Point> hull; convexHull(c, hull);` |
| poligon közelítés | `approxPolyDP(c, poly, eps, true);` (`poly.size()` = csúcsok száma → alak) |
| súlypont | `Moments m = moments(c); Point2f s(m.m10/m.m00, m.m01/m.m00);` |
| szöveg | `putText(img, to_string(x), c[0], FONT_HERSHEY_PLAIN, 1.0, Scalar(0,255,0));` |

**Legnagyobb kontúr:**
```cpp
int best = 0;
for (int i = 1; i < contours.size(); ++i)
    if (contourArea(contours[i]) > contourArea(contours[best])) best = i;
```
**Lyuk-arány (órai sajtmérő):** `RETR_CCOMP`, `hier[i][3]==-1` → sajt (+terület), különben lyuk; `lyuk/sajt*100`.
**Darabszám (alátét):** `RETR_CCOMP` + csak a `hier[i][3]==-1` kontúrok számolása.
**Hierarchia bejárás (form):** gyerek `hier[i][2]`, következő testvér `hier[i][0]`.

---

## 11. Klaszterezés (k-means színkvantálás)

```cpp
Mat data = img.reshape(1, img.rows * img.cols);   // N×3, minden sor egy pixel (B,G,R)
data.convertTo(data, CV_32F);                     // kmeans FLOAT-ot kér
Mat labels, centers;
kmeans(data, K, labels, TermCriteria(TermCriteria::EPS + TermCriteria::COUNT, 10, 1.0),
       3, KMEANS_PP_CENTERS, centers);            // labels: N×1 int, centers: K×3 float
Mat out(img.size(), img.type());
for (int i = 0; i < data.rows; ++i) {
    int k = labels.at<int>(i);
    out.at<Vec3b>(i / img.cols, i % img.cols) =
        Vec3b(centers.at<float>(k,0), centers.at<float>(k,1), centers.at<float>(k,2));
}
```

---

## 12. Rajzolás, ablak, videó

```cpp
line(img, p1, p2, szin, vastag);  rectangle(img, rect, szin, 2);  circle(img, c, r, szin, -1 /*kitöltve*/);
drawMarker(img, p, szin, MARKER_CROSS, 10, 2);
namedWindow("w", WINDOW_NORMAL); resizeWindow("w", 500, 100); moveWindow("w", x, y); destroyAllWindows();
int v = 50; createTrackbar("alfa", "w", &v, 100);   while (waitKey(1) != 'q') { double a = v/100.0; ... }
VideoCapture cap("sas.avi"); if (!cap.isOpened()) return -1;
Mat f; while (true) { cap >> f; if (f.empty()) break; /*...*/ imshow("v", f); if (waitKey(25) == 'q') break; }
imwrite("sas_" + to_string(n) + ".png", f);   // képkockák mentése
```

---

## 13. Témánkénti mintafeladatok (e-learning témák szerint)

> Mind ugyanúgy épül fel, mint az órai projekt: **a feldolgozás függvényekben a `main`-en kívül** (`void f(const Mat src, Mat& dest)`), a `main` csak betölt → ellenőriz → hív → megjelenít.
> Minden blokk önálló program: a fenti sablon include-jaival (`core`, `highgui`, `imgproc`, `using namespace std; using namespace cv;`) bemásolva fut.
> Képek: `../infok/elearning/kepek/<téma>/` → másold a projekt mappájába (a `.vcxproj` mellé).

### 13.1 Alapok – kép létrehozása, ROI, maszkos másolás

```cpp
/*
 TEMA: Alapok (Mat letrehozas, setTo, ROI/Rect, resize, copyTo maszkkal, imwrite)
 Mit takar: uj kep adott merettel/szinnel, a kep egy reszenek (ROI) kijelolese es atszinezese,
 kis kep beillesztese a nagy kep adott helyere, "atlatszo" hatter maszkkal.
 ZH-kerdes lehet: "Hozzon letre 400x600-as piros kepet, felso fele legyen sarga, a kozepere
 masolja a cimert ugy, hogy a feher hattere ne latszodjon. Mentse el."
 Kep: griff_black.png (fekete griff feher hatteren)
*/

// Zaszlo: felul sarga, alul piros. dest-et a fuggveny hozza letre -> & kell
void zaszlo(Mat& dest, int sorok, int oszlopok) {
    dest = Mat(sorok, oszlopok, CV_8UC3);                       // 3 csatornas, 8 bites kep; tartalma SZEMET -> ki kell tolteni
    dest.setTo(Scalar(0, 0, 255));                              // egesz kep piros (BGR sorrend: B=0, G=0, R=255)
    Rect felso(0, 0, dest.cols, dest.rows / 2);                 // Rect(x, y, szelesseg, magassag): a felso fel
    dest(felso).setTo(Scalar(0, 255, 255));                     // ROI sekely -> az eredeti kepen szinez; G+R = sarga
}

// A logo-t a zaszlo kozepere masolja, a logo feher hattere nelkul
void cimerRa(const Mat logo, Mat& zaszlo) {
    Rect kozep(zaszlo.cols / 2 - logo.cols / 2,                 // x: kozepre igazitas vizszintesen
               zaszlo.rows / 2 - logo.rows / 2,                 // y: kozepre igazitas fuggolegesen
               logo.cols, logo.rows);                           // meret = a logo merete (copyTo-nal egyeznie kell!)
    Mat gray, maszk;
    cvtColor(logo, gray, COLOR_BGR2GRAY);                       // maszk 1 csatornas legyen -> szurkeskala
    threshold(gray, maszk, 200, 255, THRESH_BINARY_INV);        // feher hatter (>200) -> 0, sotet griff -> 255
    logo.copyTo(zaszlo(kozep), maszk);                          // csak ahol maszk != 0 -> a griff kerul at, a hatter nem
}

int main() {
    Mat logo = imread("griff_black.png", IMREAD_COLOR);         // 3 csatornasan olvassuk (az alfa csatornat eldobja)
    if (logo.empty()) { cout << "nincs kep" << endl; return -1; } // rossz utvonal ellen
    resize(logo, logo, Size(300, 300));                         // Size(szelesseg, magassag); kisebb legyen mint a zaszlo
    Mat z;
    zaszlo(z, 400, 600);                                        // Mat(sorok=400, oszlopok=600)
    cimerRa(logo, z);
    imshow("zaszlo", z);                                        // eredmeny megjelenitese
    imwrite("zaszlo.png", z);                                   // mentes a munkakonyvtarba (.vcxproj mellett)
    waitKey();                                                  // var egy billentyure, kulonben bezarul
    return 0;
}
```

### 13.2 Pixelek elérése, színterek – narancs kimásolása HSV-ben + Lab színkülönbség

```cpp
/*
 TEMA: Pixelenkenti eleres, szinterek (BGR, HSV, Lab)
 Mit takar: pixelek bejarasa (at<Vec3b>(sor, oszlop)), szin szerinti kivalasztas HSV-ben
 (H = arnyalat, kevesbe fugg a megvilagitastol, mint a BGR), szinkulonbseg Lab-ban (Delta E).
 ZH-kerdes lehet: "Masolja at a narancssarga pixeleket egy fekete kepre (ciklussal ES inRange-dzsel).
 Mennyire kulonbozik a bal felso es a jobb also pixel szine?"
 Kep: orange1.jpg
*/

// 1. megoldas: pixelenkenti ciklus
void narancsCiklus(const Mat img, Mat& dest) {
    Mat hsv;
    cvtColor(img, hsv, COLOR_BGR2HSV);                          // HSV: [0]=H (0..179!), [1]=S, [2]=V
    dest = Mat::zeros(img.size(), img.type());                  // azonos meretu, tipusu FEKETE kep
    for (int i = 0; i < img.rows; ++i)                          // i = sor (y)
        for (int j = 0; j < img.cols; ++j) {                    // j = oszlop (x)
            Vec3b p = hsv.at<Vec3b>(i, j);                      // 8UC3 kep -> Vec3b; at(SOR, OSZLOP)
            if (p[0] < 30 && p[1] > 50)                         // H<30: piros-narancs-sarga; S>50: ne legyen szurkes
                dest.at<Vec3b>(i, j) = img.at<Vec3b>(i, j);     // az EREDETI (BGR) pixelt masoljuk, nem a HSV-t
        }
}

// 2. megoldas: beepitett fuggvenyekkel (gyorsabb, ZH-n ez ajanlott)
void narancsMaszk(const Mat img, Mat& dest) {
    Mat hsv, maszk;
    cvtColor(img, hsv, COLOR_BGR2HSV);
    inRange(hsv, Scalar(0, 50, 0), Scalar(30, 255, 255), maszk); // [also, felso] hatar mindharom csatornara -> 8UC1 maszk
    dest = Mat::zeros(img.size(), img.type());
    img.copyTo(dest, maszk);                                    // csak ahol maszk = 255
}

// Lab szinkulonbseg ket pont kozott: float-ban kell szamolni!
double szinKulonbseg(const Mat img, Point p1, Point p2) {
    Mat f, lab;
    img.convertTo(f, CV_32FC3, 1 / 255.0);                      // 8 bit -> float 0..1 (igy a Lab is valodi tartomanyban lesz)
    cvtColor(f, lab, COLOR_BGR2Lab);                            // L 0..100, a,b kb. -127..127
    Vec3f c1 = lab.at<Vec3f>(p1.y, p1.x);                       // Point(x,y) -> at(y, x) !!!
    Vec3f c2 = lab.at<Vec3f>(p2.y, p2.x);
    return norm(c1 - c2);                                       // Delta E = sqrt(dL^2 + da^2 + db^2)
}

int main() {
    Mat img = imread("orange1.jpg", IMREAD_COLOR);
    if (img.empty()) { cout << "nincs kep" << endl; return -1; }
    Mat d1, d2;
    narancsCiklus(img, d1);
    narancsMaszk(img, d2);
    double dE = szinKulonbseg(img, Point(0, 0), Point(img.cols - 1, img.rows - 1)); // bal felso vs jobb also
    cout << "Delta E = " << dE << (dE < 3 ? " (alig/erzekelheto)" : " (jol lathato)") << endl;
    imshow("eredeti", img);
    imshow("ciklussal", d1);
    imshow("inRange", d2);                                      // a ket eredmeny kozel azonos kell legyen
    waitKey();
    return 0;
}
```

### 13.3 Képjavítás – kontraszt, hisztogram-kiegyenlítés, zajszűrés

```cpp
/*
 TEMA: Kepjavitas (kontrasztnyujtas, hisztogram kiegyenlites, atlagolo/Gauss/median szuro)
 Mit takar: sotet / alacsony kontrasztu kep javitasa a hisztogram szetterítesevel;
 zaj csokkentese szurovel. Median: so-bors zajra, eleket jobban megorzi; Gauss: altalanos simitas.
 ZH-kerdes lehet: "Javitsa a sotet kep kontrasztjat, jelenitse meg a hisztogramot elotte/utana.
 Szurje a zajos kepet 5x5-os median szuroval."
 Kepek: dark_img.jpg, szita2.png  (+ histo.h/histo.cpp a projektben)
*/
#include "histo.h"                                              // tanari hisztogram-rajzolo

// Hisztogram nyujtas: [min, max] -> [0, 255] linearisan
void nyujtas(const Mat gray, Mat& dest) {
    double mn, mx;
    minMaxLoc(gray, &mn, &mx);                                  // legkisebb es legnagyobb intenzitas
    dest = (gray - mn) * (255.0 / (mx - mn));                   // eltolas 0-ra, majd szorzas -> 0..255 (telites)
}

// Zajszures harom modon, osszehasonlitashoz
void szurok(const Mat img, Mat& atlag, Mat& gauss, Mat& median, int k) {
    blur(img, atlag, Size(k, k));                               // kxk kornyezet atlaga: zajt csokkent, eleket mos
    GaussianBlur(img, gauss, Size(k, k), 0);                    // sulyozott atlag; sigma=0 -> meretbol szamolja
    medianBlur(img, median, k);                                 // kornyezet medianja; k PARATLAN kell!
}

int main() {
    Mat dark = imread("dark_img.jpg", IMREAD_GRAYSCALE);        // equalizeHist csak 1 csatornas 8 bites kepre megy
    Mat zajos = imread("szita2.png", IMREAD_GRAYSCALE);
    if (dark.empty() || zajos.empty()) { cout << "nincs kep" << endl; return -1; }

    Mat ny, kiegy;
    nyujtas(dark, ny);                                          // dark_img: 0..218 -> kicsit javit
    equalizeHist(dark, kiegy);                                  // kiegyenlites: sokkal latvanyosabb a sotet kepen
    Histo::showHisto(dark, "hiszto eredeti", 1);                // wait=1 -> nem all meg
    Histo::showHisto(kiegy, "hiszto kiegyenlitett", 1);
    imshow("eredeti", dark);
    imshow("nyujtott", ny);
    imshow("kiegyenlitett", kiegy);

    Mat a, g, m;
    szurok(zajos, a, g, m, 5);
    imshow("zajos", zajos);
    imshow("atlag", a);
    imshow("gauss", g);
    imshow("median", m);                                        // so-bors zajnal ez a legjobb
    waitKey();
    return 0;
}
```

### 13.4 Küszöbölés – globális (fix, Otsu) vs. adaptív

```cpp
/*
 TEMA: Kuszoboles (threshold: BINARY/_INV/TOZERO/OTSU, inRange sav, adaptiveThreshold)
 Mit takar: szurkeskalas kepbol binaris maszk (eloter=255, hatter=0).
 Globalis: egy kuszob az egesz kepre -> egyenetlen megvilagitasnal elbukik.
 Adaptiv: minden pixelnek sajat kuszob = kornyezete atlaga - C.
 ZH-kerdes lehet: "Kuszobolje a szkennelt lapot ugy, hogy az irás olvashato legyen. Miert nem jo a globalis?"
 Kep: zh.jpg
*/

void globalis(const Mat gray, Mat& dest) {
    double th = threshold(gray, dest, 0, 255, THRESH_BINARY | THRESH_OTSU); // Otsu: automatikus kuszob, a 0-t figyelmen kivul hagyja
    cout << "Otsu kuszob: " << th << endl;                      // visszateresi ertek = a hasznalt kuszob
}

void adaptiv(const Mat gray, Mat& dest, int blokk, int C) {
    adaptiveThreshold(gray, dest, 255,                          // eloter erteke
                      ADAPTIVE_THRESH_MEAN_C,                   // kornyezet sima atlaga (GAUSSIAN_C: sulyozott)
                      THRESH_BINARY,                            // atlag-C felett -> 255 (papir), alatta 0 (iras)
                      blokk,                                    // kornyezet merete, PARATLAN es >= 3
                      C);                                       // atlagbol levont konstans: nagyobb -> kevesebb fekete zaj
}

int main() {
    Mat img = imread("zh.jpg", IMREAD_GRAYSCALE);               // kuszoboles 1 csatornas kepen
    if (img.empty()) { cout << "nincs kep" << endl; return -1; }
    Mat g, a;
    globalis(img, g);
    adaptiv(img, a, 43, 25);                                    // tanari ertekek (size 20 -> 2*20+3, c 25)
    medianBlur(a, a, 3);                                        // apro pottyok eltuntetese
    imshow("eredeti", img);
    imshow("globalis (Otsu)", g);                               // arnyekos reszen elfeketedik
    imshow("adaptiv", a);                                       // egyenletesen olvashato
    waitKey();
    return 0;
}
```

### 13.5 Morfológia – zajszűrés nyitással, lyuktömés zárással, körvonal

```cpp
/*
 TEMA: Morfologia (erode, dilate, MORPH_OPEN/CLOSE/GRADIENT/TOPHAT/HITMISS, strukturaelem)
 Mit takar: binaris maszk alakjanak modositasa egy strukturaelemmel (SE).
 Erozio: feher zsugorodik (min). Dilatacio: feher hizik (max).
 Nyitas = erozio+dilatacio: kis feher zaj eltunik. Zaras = dilatacio+erozio: kis lyukak eltunnek.
 ZH-kerdes lehet: "Keszitse el a sajt maszkjat, tomje be a lyukakat, rajzolja ki a korvonalat."
 Kep: sajt.png (sajt feher hatteren, lyukakkal)
*/

void maszk(const Mat gray, Mat& dest) {
    threshold(gray, dest, 250, 255, THRESH_BINARY_INV);         // feher hatter (>250) -> 0, sajt -> 255 (sotetebb eloter: _INV)
    medianBlur(dest, dest, 5);                                  // apro zaj eltuntetese a maszkon
}

void lyuktomes(const Mat m, Mat& dest, int r) {
    Mat se = getStructuringElement(MORPH_ELLIPSE, Size(2 * r + 1, 2 * r + 1)); // kor alaku SE, paratlan meret
    morphologyEx(m, dest, MORPH_CLOSE, se,                      // zaras: a SE-nel kisebb lyukak betomodnek
                 Point(-1, -1), 1, BORDER_CONSTANT, 0);         // kep szelen kivul 0 -> a szelen sem "nyulik ki"
}

void korvonal(const Mat m, Mat& dest) {
    Mat d;
    dilate(m, d, getStructuringElement(MORPH_RECT, Size(3, 3))); // 1 pixellel hizlalt maszk
    dest = d - m;                                               // hizlalt - eredeti = kulso korvonal (1 px)
}

int main() {
    Mat img = imread("sajt.png", IMREAD_GRAYSCALE);
    if (img.empty()) { cout << "nincs kep" << endl; return -1; }
    Mat m, tele, kv;
    maszk(img, m);
    lyuktomes(m, tele, 40);                                     // 81x81 SE: a sajt lyukai ennel kisebbek
    korvonal(tele, kv);
    cout << "lyukak aranya: " << 100.0 * (countNonZero(tele) - countNonZero(m)) / countNonZero(tele) << " %" << endl;
    imshow("maszk", m);
    imshow("lyukak nelkul", tele);
    imshow("korvonal", kv);
    waitKey();
    return 0;
}
```

### 13.6 Élkeresés – Sobel, Canny, Hough-kör

```cpp
/*
 TEMA: Elkereses (Sobel, Laplace, Canny, HoughCircles)
 Mit takar: el = hirtelen intenzitasvaltozas -> derivalt (gradiens). Sobel: 1. derivalt x/y iranyban.
 Negativ ertek is lehet -> CV_16S / CV_32F tipus, megjeleniteshez convertScaleAbs.
 Canny: Gauss + Sobel + nem-maximum elnyomas + hiszterezis -> vekony, osszefuggo elek.
 ZH-kerdes lehet: "Keresse meg a Go-tabla babuit (kor), a fekete babukat pirossal, a feheret zolddel karikazza."
 Kep: go2.png
*/

void sobelElek(const Mat gray, Mat& dest) {
    Mat gx, gy, g;
    Sobel(gray, gx, CV_16S, 1, 0);                              // x szerinti derivalt -> fuggoleges elek; 16S mert negativ is lehet
    Sobel(gray, gy, CV_16S, 0, 1);                              // y szerinti derivalt -> vizszintes elek
    g = abs(gx) + abs(gy);                                      // gradiens erosseg kozelitese (gyorsabb, mint sqrt)
    convertScaleAbs(g, g);                                      // vissza 8 bitre (abszolut ertek + telites) -> megjelenitheto
    threshold(g, dest, 0, 255, THRESH_BINARY | THRESH_OTSU);    // eros elek -> 255
}

void korok(const Mat gray, Mat& rajz) {
    vector<Vec3f> c;                                            // minden kor: [0]=x, [1]=y, [2]=sugar
    HoughCircles(gray, c, HOUGH_GRADIENT,
                 2,                                             // dp: felbontas osztoja (akkumulator 2x durvabb)
                 10,                                            // minDist: korkozeppontok min. tavolsaga
                 80,                                            // Canny felso kuszobe
                 50,                                            // ennyi "szavazat" kell egy korhoz (kisebb -> tobb hamis kor)
                 22, 26);                                       // min/max sugar: ismert meret -> gyorsabb, pontosabb
    cvtColor(gray, rajz, COLOR_GRAY2BGR);                       // szines rajzhoz 3 csatorna kell
    for (Vec3f k : c) {
        Point kp(cvRound(k[0]), cvRound(k[1]));                 // kozeppont (x, y)
        uchar v = gray.at<uchar>(kp.y, kp.x);                   // kozeppont fenyessege; at(y, x)!
        Scalar szin = v < 128 ? Scalar(0, 0, 255) : Scalar(0, 255, 0); // sotet -> piros, vilagos -> zold
        circle(rajz, kp, cvRound(k[2]), szin, 2);               // kor rajzolasa, 2 px vastag
    }
}

int main() {
    Mat img = imread("go2.png", IMREAD_GRAYSCALE);
    if (img.empty()) { cout << "nincs kep" << endl; return -1; }
    Mat sim, s, c, k;
    GaussianBlur(img, sim, Size(5, 5), 1.6);                    // zaj tompitasa: kulonben sok hamis el
    sobelElek(sim, s);
    Canny(sim, c, 25, 75);                                      // hiszterezis: also:felso ~ 1:3
    korok(img, k);                                              // HoughCircles maga is Canny-t hasznal
    imshow("sobel + otsu", s);
    imshow("canny", c);
    imshow("babuk", k);
    waitKey();
    return 0;
}
```

### 13.7 Kontúrok – objektumok megszámolása, terület, súlypont

```cpp
/*
 TEMA: Konturkezeles (findContours, RETR_*, hierarchia, contourArea, boundingRect, moments)
 Mit takar: binaris maszk osszefuggo feher reszeinek korvonala -> objektumonkent meres.
 RETR_EXTERNAL: csak kulso; RETR_CCOMP: objektum + lyuk (hier[i][3] == -1 -> objektum).
 ZH-kerdes lehet: "Hany erme van a kepen? Irja ki mindegyik teruletet a sulypontjaba, keretezze be."
 Kep: coins.png (vilagos ermek sotet hatteren; Otsu ~113, 10 erme)
*/

void ermeMaszk(const Mat gray, Mat& m) {
    threshold(gray, m, 0, 255, THRESH_BINARY | THRESH_OTSU);    // vilagos eloter -> BINARY
    medianBlur(m, m, 5);                                        // apro zaj -> ne legyen belole kontur
}

int ermek(const Mat m, Mat& rajz) {
    vector<vector<Point>> cs;
    findContours(m.clone(), cs, RETR_EXTERNAL, CHAIN_APPROX_NONE); // clone: regebbi verzio modositja a bemenetet
    int db = 0;
    for (size_t i = 0; i < cs.size(); ++i) {
        double t = contourArea(cs[i]);                          // terulet pixelben
        if (t < 100) continue;                                  // tul kicsi -> zaj, kihagyjuk
        ++db;
        Moments mo = moments(cs[i]);                            // momentumok
        Point s(mo.m10 / mo.m00, mo.m01 / mo.m00);              // sulypont = (m10/m00, m01/m00)
        rectangle(rajz, boundingRect(cs[i]), Scalar(255, 0, 0), 2);        // befoglalo teglalap, kek
        drawContours(rajz, cs, (int)i, Scalar(0, 0, 255), 2);              // a kontur, piros
        putText(rajz, to_string((int)t), s, FONT_HERSHEY_PLAIN, 1.0, Scalar(0, 255, 0)); // terulet a sulypontba
    }
    return db;
}

int main() {
    Mat img = imread("coins.png", IMREAD_GRAYSCALE);
    if (img.empty()) { cout << "nincs kep" << endl; return -1; }
    Mat m, rajz;
    ermeMaszk(img, m);
    cvtColor(img, rajz, COLOR_GRAY2BGR);                        // szines rajzolashoz
    cout << ermek(m, rajz) << " erme van a kepen" << endl;
    imshow("maszk", m);
    imshow("ermek", rajz);
    waitKey();
    return 0;
}
```

### 13.8 Klaszterezés – k-means színkvantálás

```cpp
/*
 TEMA: Klaszterezes (kmeans) - felugyelet nelkuli csoportositas
 Mit takar: minden pixel egy 3 elemu minta (B,G,R). A k-means K csoportba sorolja oket
 (kozeppont -> legkozelebbi -> kozeppont ujraszamol -> ...). Ha minden pixel a sajat
 csoportja kozeppontjanak szinet kapja -> K szinu kep (szinkvantalas, szegmentalas).
 ZH-kerdes lehet: "Csokkentse a kep szineinek szamat 4-re k-means-szel."
 Kep: flower_field.jpg
*/

void kvantal(const Mat img, Mat& dest, int K) {
    Mat data = img.reshape(1, img.rows * img.cols);            // 1 csatornas, N sor x 3 oszlop: soronkent egy pixel
    data.convertTo(data, CV_32F);                               // kmeans tavolsagot szamol -> float kell
    Mat labels, centers;
    kmeans(data, K, labels,                                     // labels: N x 1 int, melyik klaszter
           TermCriteria(TermCriteria::EPS + TermCriteria::MAX_ITER, 100, 0.001), // leall: 100 iteracio v. kis valtozas
           3,                                                   // 3 kulonbozo kezdesbol a legjobb marad
           KMEANS_PP_CENTERS,                                   // okosabb kezdo kozeppontok (RANDOM_CENTERS is jo)
           centers);                                            // K x 3 float: a klaszterek atlagszine
    dest = Mat(img.size(), img.type());
    for (int i = 0; i < data.rows; ++i) {
        int k = labels.at<int>(i);                              // az i. pixel klasztere
        dest.at<Vec3b>(i / img.cols, i % img.cols) =            // sorfolytonos index -> (sor, oszlop)
            Vec3b(centers.at<float>(k, 0), centers.at<float>(k, 1), centers.at<float>(k, 2));
    }
}

int main() {
    Mat img = imread("flower_field.jpg", IMREAD_COLOR);
    if (img.empty()) { cout << "nincs kep" << endl; return -1; }
    Mat d;
    kvantal(img, d, 4);
    imshow("eredeti", img);
    imshow("4 szin", d);
    waitKey();
    return 0;
}
```

---

## 14. Gyakorló feladatok – megoldások (`cat3.jpg`: világos macska, sötét háttér)

> Mért értékek: cat3 Otsu küszöb = **95**, fix küszöbnek 90–100 jó. A macska maszkján ~39 külső kontúr van (szőr, bajusz) → kontúr-feltöltésnél mind kitöltve is jó, de a **legnagyobb** a macska.
> Teljes kód: `gyakorlo_megoldasok.cpp`.

```cpp
// F1 – fix globális küszöb
Mat g = imread("cat3.jpg", IMREAD_GRAYSCALE), mask;		// kép betöltése szürkeskálában (1 csatorna) + mask deklarálása
threshold(g, mask, 95, 255, THRESH_BINARY);				// 95 feletti pixel → 255 (világos macska), alatta → 0 (háttér)
imwrite("macska_stud.png", mask);						// maszk mentése a munkakönyvtárba

// F2 – vágás (előtér intenzitás megmarad)
Mat vag;												// eredmény változó
threshold(g, vag, 95, 255, THRESH_TOZERO);				// 95 alatt → 0, felette az EREDETI érték marad (nem 255!)
imwrite("macska2_stud.png", vag);						// mentés

// F3 – színes → szürke → automatikus (Otsu)
Mat img = imread("cat3.jpg", IMREAD_COLOR), gray, mask3;	// színes kép + szürke + maszk deklarálása
cvtColor(img, gray, COLOR_BGR2GRAY);					// BGR → szürke (threshold 1 csatornát vár)
threshold(gray, mask3, 0, 255, THRESH_BINARY | THRESH_OTSU);	// Otsu: a 0-t figyelmen kívül hagyja, maga számol küszöböt (95)
imwrite("macska3_stud.png", mask3);						// mentés

// F4 – mély másolat, háttér eltávolítás
Mat masolat = img.clone();								// MÉLY másolat (saját adat); "= img" sekély lenne → az eredeti is változna
masolat.setTo(Scalar(0,0,0), 255 - mask3);				// ahol az inverz maszk fehér (= háttér) → fekete
imwrite("eredeti_stud.png", img);						// eredeti mentése (változatlan)
imwrite("masolat_stud.png", masolat);					// háttér nélküli másolat mentése

// F5 – kék háttérre másolás
Mat kek(img.size(), img.type(), Scalar(255,0,0));		// azonos méret+típus, kitöltés BGR (255,0,0) = KÉK
img.copyTo(kek, mask3);									// csak ahol mask3 != 0 → a macska kerül át
imshow("kek", kek);										// megjelenítés
waitKey();												// várakozás billentyűre

// F6 – hisztogram-kiegyenlítés Lab-ban
Mat lab, kiegy;  vector<Mat> ch;						// Lab kép, eredmény, csatornák listája
cvtColor(img, lab, COLOR_BGR2Lab);						// BGR → Lab: L = világosság külön csatornán
split(lab, ch);											// ch[0]=L, ch[1]=a, ch[2]=b
equalizeHist(ch[0], ch[0]);								// CSAK az L kiegyenlítése → a színek nem torzulnak
merge(ch, lab);											// csatornák visszafűzése
cvtColor(lab, kiegy, COLOR_Lab2BGR);					// vissza BGR-be (imwrite BGR-t vár)
imwrite("kiegyenlitett_stud.png", kiegy);				// mentés

// F8 – ursula: átlagszín, átszínezés, lokális medián
Mat u = imread("ursula.jpg");							// színes kép
Scalar avg = mean(u(Rect(0, 0, 90, 60)));				// Rect(x, y, szél, mag): bal felső 90x60 átlagszíne (B,G,R)
u(Rect(0, 0, 90, 100)).setTo(avg);						// bal felső 90x100 átszínezése (ROI sekély → az eredetin)
Mat roi = u(Rect(0, 0, 100, 110)), tmp;					// 100x110 ROI (hely nincs megadva → bal felső, feltételezés) + segédkép
medianBlur(roi, tmp, 5);								// 5x5 medián a ROI-ra
tmp.copyTo(roi);										// vissza a ROI-ba = az eredeti kép adott részébe
imshow("ursula", u);									// teljes kép megjelenítése

// F9 – rács feketére + erózió kereszttel
Mat c = imread("cat3.jpg");								// színes kép
imshow("eredeti", c);									// eredeti megjelenítése
for (int i = 0; i < c.rows; i += 2)						// minden 2. sor (i = y)
    for (int j = 0; j < c.cols; j += 2)					// minden 2. oszlop (j = x)
        c.at<Vec3b>(i, j) = Vec3b(0,0,0);				// at(SOR, OSZLOP), 8UC3 → Vec3b; fekete pixel
imshow("racs", c);										// új ablakban
Mat er;													// erodált kép
erode(c, er, getStructuringElement(MORPH_CROSS, Size(3,3)));	// erózió 3x3 kereszttel: környezet MINIMUMA (színesen csatornánként)
imshow("erodalt", er);									// új ablakban

// F10 – élek ráfestése
Mat f = imread("fenyok.jpg"), fg, lap, el;				// színes kép + szürke + Laplace + élkép
cvtColor(f, fg, COLOR_BGR2GRAY);						// szürkeskála
medianBlur(fg, fg, 7);									// 7x7 medián: zaj, apró részletek el → kevesebb hamis él
Laplacian(fg, lap, CV_8U);								// Laplace (2. derivált), ddepth = CV_8U (egy bájtos előjel nélküli)
threshold(lap, el, 10, 255, THRESH_BINARY);				// 10 feletti válasz → él
dilate(el, el, getStructuringElement(MORPH_RECT, Size(3,3)));	// élek vastagítása
f.setTo(Scalar(0,0,0), el);								// ahol él van → fekete a színes képen
imshow("effekt", f);									// eredmény

// F11 – lyukak: külső kontúrok telítve
vector<vector<Point>> cs;								// kontúrok: mindegyik egy pontlista
findContours(mask3.clone(), cs, RETR_EXTERNAL, CHAIN_APPROX_NONE);	// csak KÜLSŐ kontúrok (lyukak nem); clone: ne rontsa a maszkot
Mat tele = Mat::zeros(mask3.size(), CV_8UC1);			// üres 1 csatornás kép az új maszknak
drawContours(tele, cs, -1, Scalar(255), FILLED);		// -1 = mind, FILLED = kitöltve → lyukmentes maszk
Mat kek2(img.size(), img.type(), Scalar(255,0,0));		// kék háttér
img.copyTo(kek2, tele);									// macska másolása a lyukmentes maszkkal

// F12 – lila labda HSV-ben
Mat b = imread("tennis_balls.jpg"), hsv, lila;			// színes kép + HSV + maszk
cvtColor(b, hsv, COLOR_BGR2HSV);						// BGR → HSV (H 0..179!)
inRange(hsv, Scalar(125, 80, 50), Scalar(155, 255, 255), lila);	// H 125–155 = lila (sötétkék 112–120 kimarad), S≥80, V≥50
medianBlur(lila, lila, 5);								// zajpontok eltüntetése
imshow("lila", lila);									// maszk megjelenítése
```

---

## 15. Tipikus hibák → mit jelent

| Tünet / hibaüzenet | Ok |
|---|---|
| `!_src.empty()` assert | rossz útvonal, a kép nincs a munkakönyvtárban (VS: a .vcxproj mellett!) |
| `scn == 3` / `channels()==1` jellegű assert | szürkét adtál színes helyett vagy fordítva |
| `ksize % 2 == 1` | medián/Gauss szűrőméret páros |
| `mask.type() == CV_8U` / `mask.size == size` | maszk 3 csatornás vagy más méretű |
| ROI assert `0 <= roi.x && ...` | Rect kilóg a képből |
| fekete/fehér "üres" kép float-nál | `imshow` float-ot 0..1 között vár → `convertTo(…, CV_8U, 255)` vagy `convertScaleAbs` |
| eredeti is megváltozott | sekély másolat (`=` vagy ROI) → `.clone()` |
| x/y felcserélve | `at(sor, oszlop)` vs `Point(x, y)` |
| színek furák | BGR sorrend / HSV H 0–179 |
| ablak azonnal bezárul | hiányzó `waitKey()` |
