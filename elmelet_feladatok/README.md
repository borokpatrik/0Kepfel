# Elméleti diák gyakorlati feladatai – kidolgozott megoldások

OpenCV 5, C++ (Visual Studio). Minden feladat külön, önállóan fordítható `.cpp` fájl, saját `main()`-nel.

## Használat

- **Egy projektbe egyszerre csak egy `f*.cpp` kerüljön** (mindegyikben van `main()`).
  Ahol a fájl `#include "histo.h"`-t használ (03_kepjavitas, 04_kuszoboles/f05), ott a mappában lévő `histo.cpp`-t is add a projekthez. Ez a tanár segédfájlja, változatlan másolat.
- **Képútvonal:** minden fájl tetején ez áll: `string DIR = "../../infok/elearning/kepek/<téma>/";`.
  Ez a program munkakönyvtárához képest relatív (VS-ben a projekt mappájához). Ha nem találja a képet, írd át (akár abszolút útvonalra).
- **Ékezetek:** a kommentek ékezet nélküliek. A fájlok UTF-8 BOM-mal vannak mentve, így az MSVC helyesen kezeli a `DIR` sorban lévő ékezetes mappaneveket.
  Ha mégsem töltődik be a kép, másold a képeket ékezet nélküli mappába.
  A `VideoCapture` (sas.avi) Windows alatt UTF-8 útvonalat vár, ezért ennél a kettőnél az ékezet nélküli mappa a biztos megoldás.
- **ZIP-es képsorozatok:** a `padlolapok.zip`, `KossuthSquare.zip`, `hela.zip`, `perecek.zip` és `kekszek_vegyes.zip` fájlokat a saját képmappájukba kell kicsomagolni. Például a `.../Gyakorlat_-_Képjavítás/KossuthSquare/SnapShot-...jpg` útvonalnak kell létrejönnie.
- **OpenCV 5:** a kontúrok geometriai függvényei (`contourArea`, `arcLength`, `boundingRect`, `approxPolyDP`, `convexHull`, `matchShapes`, `minAreaRect` ...) OpenCV 5-ben a `geometry` modulban vannak. Ezért ezekben a fájlokban szerepel az `#include <opencv2/geometry.hpp>` sor. OpenCV 4-gyel fordítva ezt a sort töröld.
- A dián szereplő hibás fájlnevek helyett a valódiak szerepelnek: `griff_black.png` (nem griff_balck.jpg), `soybean_leafminer.jpg`, `Deik.jpg`, padlólapok: fa_1–fa_7.

## Feladatok

| PDF | Feladat (röviden) | Fájl |
|---|---|---|
| ocv_gyak1a | Első program: kép beolvasása, megjelenítése, várakozás | 01_alapok/f01_opencv_proba.cpp |
| ocv_gyak1b | Képinfók: sor, oszlop, típus (8 bit szürke / 24 bit RGB / egyéb) | 01_alapok/f02_kepinfok.cpp |
| ocv_gyak1b | 7 kép létrehozása (konstruktor, zeros, setTo, Scalar, azonos méret, fél magasság) | 01_alapok/f03_kep_letrehozasa.cpp |
| ocv_gyak1b | Sekély (=) és mély (clone) másolat, setTo | 01_alapok/f04_sekely_mely_masolat.cpp |
| ocv_gyak1b | Fakítás (+50), vilagosit1/vilagosit2 kérdései | 01_alapok/f05_fakitas.cpp |
| ocv_gyak1b | Invertálás szürkeskálában | 01_alapok/f06_invertalas.cpp |
| ocv_gyak1b | Háttér + rajz súlyozott összege (a·h + (1−a)·r) | 01_alapok/f07_kepek_osszeadasa.cpp |
| ocv_gyak1b | Kurama: 50 px levágása minden oldalról, mentés | 01_alapok/f08_kurama_vagas.cpp |
| ocv_gyak1b | 400×600 piros kép, felső fele sárga (ROI) | 01_alapok/f09_piros_sarga_kep.cpp |
| ocv_gyak1b | Griff a zászló közepére (copyTo, maszk nélkül) | 01_alapok/f10_griff_zaszlo.cpp |
| ocv_gyak1b | Griff maszkkal (3 csatornás invertálás) | 01_alapok/f11_griff_maszk.cpp |
| ocv_gyak1b | Kurama 200×200-ra, a háttér közepére | 01_alapok/f12_kurama_hatterre.cpp |
| ocv_gyak1b | Kurama invertált maszkkal, lejjebb tolva, mentés | 01_alapok/f13_kurama_maszkkal.cpp |
| ocv_gyak2 | eloterMasolo: a nem tiszta fehér pontok másolása | 02_szinterek/f01_eloter_masolo_feher.cpp |
| ocv_gyak2 | Csatornákra bontás (split), megjelenítés | 02_szinterek/f02_csatornak.cpp |
| ocv_gyak2 | eloterMasolo: B vagy G < 245 | 02_szinterek/f03_eloter_masolo_245.cpp |
| ocv_gyak2 | narancsmasolo RGB alapján (pixelenként) | 02_szinterek/f04_narancs_rgb.cpp |
| ocv_gyak2 | narancsmasoloHSV (pixelenként, H < 30) | 02_szinterek/f05_narancs_hsv_pixel.cpp |
| ocv_gyak2 | Narancsok inRange + copyTo segítségével | 02_szinterek/f06_narancs_inrange.cpp |
| ocv_gyak2 | Lila tehén barnára (at<> és Mat_ + for each) | 02_szinterek/f07_lila_tehen.cpp |
| ocv_gyak2 | Mormota kék háttér nélkül a DEIK kép bal alsó sarkába | 02_szinterek/f08_mormota.cpp |
| ocv_gyak2 | convert (BGR → [0,1] → Lab), ΔE két szomszédos és két sarokpontra | 02_szinterek/f09_lab_szinkulonbseg.cpp |
| ocv_gyak2 | Padlólapok: compareImg (átlagos ΔE) + get_category | 02_szinterek/f10_padlolapok.cpp |
| ocv_gyak3 | Hisztogramnyújtás (debrecen_deep, minMaxLoc) | 03_kepjavitas/f01_hiszto_nyujtas.cpp |
| ocv_gyak3 | Kontrasztnyújtás dark_img-re, kézzel választott fh | 03_kepjavitas/f02_kontraszt_nyujtas.cpp |
| ocv_gyak3 | Hisztogram-kiegyenlítés (equalizeHist) | 03_kepjavitas/f03_hiszto_kiegyenlites.cpp |
| ocv_gyak3 | Kiegyenlítés színes képen csatornánként (rossz eredmény, miért?) | 03_kepjavitas/f04_kiegyenlites_csatornankent.cpp |
| ocv_gyak3 | Kiegyenlítés csak a világosság csatornán (Lab L / HSV V / YCrCb Y) | 03_kepjavitas/f05_kiegyenlites_vilagossag.cpp |
| ocv_gyak3 | Zajszűrők csúszkával (blur, Gauss, medián, bilateral) | 03_kepjavitas/f06_zajszures_csuszka.cpp |
| ocv_gyak3 | Kossuth tér: képsorozat átlagolása (accumulate) | 03_kepjavitas/f07_kossuth_atlagolas.cpp |
| ocv_gyak4 | dog.jpg: BINARY 100, OTSU, TRIANGLE, < operátor, medián | 04_kuszoboles/f01_dog_kuszoboles.cpp |
| ocv_gyak4 | THRESH_TOZERO az eszkimó kutyára | 04_kuszoboles/f02_tozero_eszkimo_kutya.cpp |
| ocv_gyak4 | Madár: küszöbölés a B csatornán, másolás maszkkal | 04_kuszoboles/f03_madar.cpp |
| ocv_gyak4 | sand.png: sötét szemek sávkivágással | 04_kuszoboles/f04_sand_savkivagas.cpp |
| ocv_gyak4 | gray_buttons: sávkivágás + medián | 04_kuszoboles/f05_gray_buttons.cpp |
| ocv_gyak4 | sas.avi: az ég kizárása minden képkockán | 04_kuszoboles/f06_sas_video.cpp |
| ocv_gyak4 | calc_th_value: küszöb az előtér-százalék alapján (scanned3) | 04_kuszoboles/f07_eloter_szazalek.cpp |
| ocv_gyak4 | zh.jpg adaptív küszöbölés csúszkával (ciklusban) | 04_kuszoboles/f08_adaptiv_zh.cpp |
| ocv_gyak4 | ugyanez eseménykezelővel (onChange_adthreshold) | 04_kuszoboles/f09_adaptiv_zh_esemenykezelo.cpp |
| ocv_gyak4 | qrcode.png adaptív küszöbölés (41, 5) | 04_kuszoboles/f10_qrcode.cpp |
| ocv_gyak4 | retina: Otsu/Triangle maszk ÉS adaptív érháló | 04_kuszoboles/f11_retina.cpp |
| ocv_gyak5 | Top-hat 5×5: csillagok a ködből (Feladat1) | 05_morfologia/f01_tophat_csillagkod.cpp |
| ocv_gyak5 | Top-hat kernelméret csúszkával (Feladat2) | 05_morfologia/f02_tophat_csuszka.cpp |
| ocv_gyak5 | dog: küszöb 100, erózió + dilatáció = nyitás | 05_morfologia/f03_dog_nyitas.cpp |
| ocv_gyak5 | Sajt körvonala morfológiával (Feladat1) | 05_morfologia/f04_sajt_korvonal.cpp |
| ocv_gyak5 | Sajt lyukainak kitöltése zárással (Feladat2) | 05_morfologia/f05_sajt_kitoltes.cpp |
| ocv_gyak5 | sajt_keskeny_keret: miért hibás, megoldás kerettel (Feladat3) | 05_morfologia/f06_sajt_keskeny_keret.cpp |
| ocv_gyak5 | Szitakötő: foltok mérete (küszöb, nyitás, ROI, countNonZero) | 05_morfologia/f07_szitakoto.cpp |
| ocv_gyak5 | HIT&MISS: piros keresztek keresése, drawMarker | 05_morfologia/f08_hitmiss_sejt.cpp |
| ocv_gyak5 | graycat: dilatáció/erózió csúszkával | 05_morfologia/f09_graycat_csuszka.cpp |
| ocv_gyak5 | thinning (morfológiai váz) a wrench.jpg-re | 05_morfologia/f10_vekonyitas_wrench.cpp |
| ocv_gyak6 | Roberts-gradiens CV_16S-sel, küszöbölés | 06_elkereses/f01_roberts.cpp |
| ocv_gyak6 | Sobel CV_32F, sqrt(dx²+dy²) | 06_elkereses/f02_sobel_valos.cpp |
| ocv_gyak6 | Sobel CV_16S, \|dx\|+\|dy\| | 06_elkereses/f03_sobel_kozelites.cpp |
| ocv_gyak6 | Gauss + Laplace + nullaátmenet-figyelő | 06_elkereses/f04_laplace_nullaatmenet.cpp |
| ocv_gyak6 | HoughCircles: go-korongok, két játékos külön színnel | 06_elkereses/f05_hough_go.cpp |
| ocv_gyak6 | HoughCircles: kerek sejtek a hela sorozaton | 06_elkereses/f06_hough_hela.cpp |
| ocv_gyak6 | sandpaper: körök méretosztályonként + maszkos szűrés | 06_elkereses/f07_sandpaper.cpp |
| ocv_gyak8 | Sajt külső kontúrja, darabszám, medián, ha ≠ 1 | 08_kontur/f01_sajt_kulso_kontur.cpp |
| ocv_gyak8 | dog.jpg: csak a kutya kontúrja (size/arcLength/contourArea) | 08_kontur/f02_dog_kontur.cpp |
| ocv_gyak8 | Kincsesláda: nagyobb kontúr; NONE vs. SIMPLE méret | 08_kontur/f03_kincseslada.cpp |
| ocv_gyak8 | objektumok.png: kontúrméretek putText-tel (NONE / SIMPLE) | 08_kontur/f04_objektumok_meret.cpp |
| ocv_gyak8 | approxPolyDP + polylines, csúcsszám | 08_kontur/f05_objektumok_approxpoly.cpp |
| ocv_gyak8 | some_objects: matchShapes dupla ciklusban | 08_kontur/f06_matchshapes_objektumok.cpp |
| ocv_gyak8 | Sziluettek: a „rák” megkeresése matchShapes-szel | 08_kontur/f07_sziluett_kereses.cpp |
| ocv_gyak8 | sas.avi: a sas kivágása (boundingRect), mentés | 08_kontur/f08_sas_kivagas.cpp |
| ocv_gyak8 | convexHull (returnPoints = true), polylines | 08_kontur/f09_konvex_burok.cpp |
| ocv_gyak8 | convexityDefects: völgypontok kirajzolása | 08_kontur/f10_volgypontok.cpp |
| ocv_gyak8 | Sajt: minden kontúr (RETR_LIST), lyukakkal együtt | 08_kontur/f11_sajt_retr_list.cpp |
| ocv_gyak9_kontur | Sajt: hány százalék a lyuk (RETR_CCOMP, hierarchia) | 09_kontur2/f01_sajt_lyuk_szazalek.cpp |
| ocv_gyak9_kontur | Alátétek külső körvonala (szülő == −1) | 09_kontur2/f02_alatetek.cpp |
| ocv_gyak9_kontur | form.png: dátummezők a fa-hierarchiában | 09_kontur2/f03_form_datum.cpp |
| ocv_gyak9_kontur | Perecek számlálása (3 gyerekkontúr) | 09_kontur2/f04_perecek.cpp |
| ocv_gyak9_kontur | soybean: objektumok kivágása befoglaló téglalappal (+ leaves probléma) | 09_kontur2/f05_soybean_kivagas.cpp |
| ocv_gyak9_kontur | leaves: kivágás kitöltött kontúr-maszkkal (offset) | 09_kontur2/f06_leaves_maszkkal.cpp |
| ocv_gyak9_kontur | Csekk: feladóvevény és az összeg mező kivágása | 09_kontur2/f07_csekk.cpp |
| gyak9_klaszterezes | Kutya/macska adatok generálása, kmeans, kirajzolás | 09_klaszterezes/f01_kutya_macska_kmeans.cpp |
| gyak9_klaszterezes | Pixelek klaszterezése B, G, R jellemzőkkel | 09_klaszterezes/f02_pixel_klaszterezes_bgr.cpp |
| gyak9_klaszterezes | Ugyanez Lab színtérben (flower_field) | 09_klaszterezes/f03_pixel_klaszterezes_lab.cpp |
| gyak9_klaszterezes | Színkvantálás k = 5, klaszterközéppontok színeivel | 09_klaszterezes/f04_szinkvantalas.cpp |
| gyak9_klaszterezes | Kekszek: 3 alakleíró, standardizálás, kmeans | 09_klaszterezes/f05_kekszek_alakleirok.cpp |

A legtöbb képfüggő paramétert (küszöb, HSV-tartomány, kernelméret, Hough-sugár) Pythonnal (OpenCV 4.12) mértem ki a valódi képeken. Az értékeket és az indoklásukat az adott fájl fejkommentje tartalmazza. Néhány helyen eltértem a dián vagy az órai kódban szereplő értéktől:
- sandpaper: a kis és a közepes körök sugara (3–6 és 19–23). A dián szereplő 5–10 és 24–25 nem illik a kép tényleges lyukméretéhez.
- szitakötő: a küszöb 140 lett az órai kódban (main.cpp) szereplő 100 helyett, mert 100-nál a folt alsó, világosabb része elveszik.
- lila tehén: a dia szerint H = 0, én H = 10-et és V × 0,6-ot használtam. H = 0 pirosat adna, ez a beállítás barnát.

## Nem kidolgozott feladatok

| PDF | Feladat | Ok |
|---|---|---|
| gyak9_klaszterezes | Textúra-szegmentálás: MaximumResponse8 szűrőkészlet (Feature.h / Feature.cpp), 8 csatorna merge, kmeans k = 5, véletlen színes megjelenítés | A `Feature.h` és a `Feature.cpp` nincs meg a helyi anyagok között (csak e-learningről tölthető le), a MR8 szűrőbankot pedig nem lenne értelme fejből újraírni. Ha megvan a két fájl, a feladat a 09_klaszterezes/f02 mintájára elkészíthető: `merge(dest, m)`, `m.reshape(1, rows*cols)`, `kmeans`, majd színezés címkénként. |
| ocv_gyak5 | „Próbálja ki a skeleton.cpp-t a labirintus.jpg-re!” | Ez nem megoldandó feladat, csak a tanár kész kódjának (`infok/elearning/kodok/Gyakorlat_-_Morfológia/skeleton.cpp`) futtatása a `labirintus.png` képen. |

Ismételt diák: a dog.jpg kontúros dia kétszer szerepel (egyszer van kidolgozva), és a kekszek kmeans-dia is kétszer (a második a standardizálás után, ez az f05-ben benne van).
