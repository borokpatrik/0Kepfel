// Kepfeldolgozas - gyakorlo feladatok (gyakorlo_kepfeld.pdf) megoldasai
// Kepek: ../infok/elearning/kepek/Gyakorlas_-_orai/ (cat3.jpg, ursula.jpg, fenyok.jpg, tennis_balls.jpg)
// -> masold a .vcxproj melle, vagy ird at a DIR valtozot.
// main() vegen valaszd ki, melyik feladat fusson.

#include <iostream>										// cout
#include <vector>										// vector (split, konturok)
#include <opencv2/core.hpp>								// Mat, Scalar, Rect, Point, alap matrixmuveletek
#include <opencv2/highgui.hpp>							// imread, imshow, imwrite, waitKey
#include <opencv2/imgproc.hpp>							// cvtColor, threshold, szurok, morfologia, konturok

using namespace std;									// ne kelljen std:: elotag
using namespace cv;										// ne kelljen cv:: elotag

string DIR = "";										// kepek mappaja, pl. "C:/zh/kepek/" (ures = munkakonyvtar)

// Kep betoltese ellenorzessel: ha nincs meg a kep, kilep (kulonben kesobb ertelmetlen assert jonne)
Mat load(const string& name, int flag = IMREAD_COLOR) {	// flag: IMREAD_COLOR (3 csatorna) / IMREAD_GRAYSCALE (1 csatorna)
	Mat img = imread(DIR + name, flag);					// kep beolvasasa a megadott modban
	if (img.empty()) {									// ures Mat = nem sikerult beolvasni (rossz ut/nev)
		cout << "nincs kep: " << DIR + name << endl;	// kiirjuk, mit keresett -> latszik a hibas utvonal
		exit(-1);										// program vege hibakoddal
	}
	return img;											// a beolvasott kep visszaadasa
}

// ---------------------------------------------------------------------------
// F1: szurkeskala + fix globalis kuszob -> maszk
// cat3: vilagos macska sotet hatteren -> THRESH_BINARY (sotet eloternel _INV kellene)
// ---------------------------------------------------------------------------
void f1() {
	Mat g = load("cat3.jpg", IMREAD_GRAYSCALE), mask;	// kep betoltese szurkeskalaban (1 csatorna) + mask deklaralasa
	threshold(g, mask, 95, 255, THRESH_BINARY);			// 95 feletti pixel -> 255 (macska), alatta -> 0 (hatter)
	imshow("F1 maszk", mask);							// maszk megjelenitese ablakban
	imwrite("macska_stud.png", mask);					// maszk mentese a munkakonyvtarba (png: vesztesegmentes)
	waitKey();											// varakozas billentyure, kulonben nem rajzol / bezarul
}

// ---------------------------------------------------------------------------
// F2: vagas = THRESH_TOZERO: kuszob alatt 0, felette MEGMARAD az eredeti intenzitas
// ---------------------------------------------------------------------------
void f2() {
	Mat g = load("cat3.jpg", IMREAD_GRAYSCALE), vag;	// szurke kep betoltese + eredmeny valtozo
	threshold(g, vag, 95, 255, THRESH_TOZERO);			// 95 alatt -> 0 (hatter fekete), felette az eredeti ertek marad
	imshow("F2 vagott", vag);							// eredmeny megjelenitese (macska szurke arnyalatokkal)
	imwrite("macska2_stud.png", vag);					// mentes
	waitKey();											// varakozas
}

// ---------------------------------------------------------------------------
// F3: szines -> szurke -> Otsu (automatikus globalis kuszob)
// Kozos segedfuggveny: F4, F5, F11 is ezt a maszkot hasznalja
// ---------------------------------------------------------------------------
Mat catMask(const Mat img) {							// bemenet: szines (BGR) kep, kimenet: 1 csatornas maszk
	Mat gray, mask;										// szurke kep es maszk deklaralasa
	cvtColor(img, gray, COLOR_BGR2GRAY);				// BGR -> szurkeskala (threshold 1 csatornat var)
	double th = threshold(gray, mask, 0, 255,			// a 0 kuszobot Otsu figyelmen kivul hagyja...
		THRESH_BINARY | THRESH_OTSU);					// ...es a hisztogrambol szamol optimalis kuszobot
	cout << "Otsu kuszob: " << th << endl;				// a tenylegesen hasznalt kuszob (cat3-nal 95)
	return mask;										// CV_8UC1 maszk: macska 255, hatter 0
}

void f3() {
	Mat img = load("cat3.jpg");							// kep betoltese szinesben (alapertelmezett IMREAD_COLOR)
	Mat mask = catMask(img);							// szurkesites + Otsu kuszoboles
	imshow("F3 maszk", mask);							// maszk megjelenitese
	imwrite("macska3_stud.png", mask);					// mentes
	waitKey();											// varakozas
}

// ---------------------------------------------------------------------------
// F4: mely masolat (clone), hatter eltavolitasa a maszk inverzevel
// ---------------------------------------------------------------------------
void f4() {
	Mat img = load("cat3.jpg");							// eredeti szines kep
	Mat mask = catMask(img);							// macska maszkja (F3)
	Mat masolat = img.clone();							// MELY masolat: sajat adat; "= img" sekely lenne -> az eredeti is valtozna
	masolat.setTo(Scalar(0, 0, 0), 255 - mask);			// ahol az INVERZ maszk feher (= hatter) -> fekete
	imshow("F4 eredeti", img);							// eredeti valtozatlan -> bizonyitja, hogy mely masolat volt
	imshow("F4 masolat", masolat);						// hatter nelkuli macska
	imwrite("eredeti_stud.png", img);					// eredeti mentese
	imwrite("masolat_stud.png", masolat);				// masolat mentese
	waitKey();											// varakozas
}

// ---------------------------------------------------------------------------
// F5: azonos meretu+tipusu kek kep, macska atmasolasa maszkkal
// ---------------------------------------------------------------------------
void f5() {
	Mat img = load("cat3.jpg");							// eredeti szines kep
	Mat mask = catMask(img);							// macska maszkja (F3)
	Mat kek(img.size(), img.type(), Scalar(255, 0, 0));	// uj kep: meret+tipus az eredetibol, kitoltes BGR (255,0,0) = KEK
	img.copyTo(kek, mask);								// csak ahol mask != 0 -> a macska pixelei kerulnek a kek kepre
	imshow("F5 kek hatter", kek);						// eredmeny
	waitKey();											// varakozas
}

// ---------------------------------------------------------------------------
// F6: hisztogram kiegyenlites Lab-ban: csak az L (vilagossag) csatornat
// Miert Lab? L kulon tarolja a vilagossagot, a/b a szint -> a szinek nem torzulnak.
// BGR csatornankenti kiegyenlitesnel a csatornak aranya felborul -> szintorzulas.
// ---------------------------------------------------------------------------
void f6() {
	Mat img = load("cat3.jpg"), lab, dest;				// szines kep + Lab kep + eredmeny deklaralasa
	cvtColor(img, lab, COLOR_BGR2Lab);					// BGR -> Lab (8 bites: L,a,b mind 0..255-re skalazva)
	vector<Mat> ch;										// ide kerulnek a csatornak kulon-kulon
	split(lab, ch);										// szetbontas: ch[0]=L, ch[1]=a, ch[2]=b (mind 8UC1)
	equalizeHist(ch[0], ch[0]);							// csak a vilagossag kiegyenlitese (equalizeHist 1 csatornat var)
	merge(ch, lab);										// csatornak visszafuzese 3 csatornas Lab keppe
	cvtColor(lab, dest, COLOR_Lab2BGR);					// vissza BGR-be (imshow/imwrite BGR-t var)
	imshow("F6 eredeti", img);							// osszehasonlitashoz
	imshow("F6 kiegyenlitett", dest);					// eredmeny: kontrasztosabb, szinek valtozatlanok
	imwrite("kiegyenlitett_stud.png", dest);			// mentes
	waitKey();											// varakozas
}

// ---------------------------------------------------------------------------
// F8: ursula: atlagszin, atszinezes, lokalis median
// ---------------------------------------------------------------------------
void f8() {
	Mat u = load("ursula.jpg");							// szines kep
	Scalar avg = mean(u(Rect(0, 0, 90, 60)));			// Rect(x, y, szelesseg, magassag): bal felso 90x60 resz atlaga (B,G,R)
	cout << "atlagszin (B,G,R): " << avg << endl;		// kiiras ellenorzeshez
	u(Rect(0, 0, 90, 100)).setTo(avg);					// bal felso 90x100: ROI sekely -> az EREDETI kepet szinezi at
	Mat roi = u(Rect(0, 0, 100, 110)), tmp;				// 100x110 ROI (helye nincs megadva -> bal felso, feltetelezes) + segedkep
	medianBlur(roi, tmp, 5);							// 5x5 median szures a ROI-ra, eredmeny a tmp-be
	tmp.copyTo(roi);									// vissza a ROI-ba = az eredeti kep adott reszebe
	imshow("F8 ursula", u);								// teljes kep megjelenitese
	waitKey();											// varakozas
}

// ---------------------------------------------------------------------------
// F9: minden 2. sor es 2. oszlop metszete fekete, majd erozio 3x3 kereszttel
// ---------------------------------------------------------------------------
void f9() {
	Mat c = load("cat3.jpg");							// szines kep
	imshow("F9 eredeti", c);							// eredeti megjelenitese
	Mat racs = c.clone();								// mely masolat, hogy az eredeti megmaradjon
	for (int i = 0; i < racs.rows; i += 2)				// minden 2. sor (i = sor = y)
		for (int j = 0; j < racs.cols; j += 2)			// minden 2. oszlop (j = oszlop = x)
			racs.at<Vec3b>(i, j) = Vec3b(0, 0, 0);		// 8UC3 kep -> Vec3b; at(SOR, OSZLOP) -> fekete pixel
	imshow("F9 racs", racs);							// uj ablakban a racsos kep
	Mat er;												// erodalt kep
	Mat se = getStructuringElement(MORPH_CROSS, Size(3, 3));	// 3x3 kereszt alaku strukturaelem
	erode(racs, er, se);								// erozio: kornyezet MINIMUMA -> a fekete pontok szetterulnek
	imshow("F9 erodalt", er);							// uj ablakban az eredmeny
	waitKey();											// varakozas
}

// ---------------------------------------------------------------------------
// F10: effekt - elek feketevel a szines kepre
// ---------------------------------------------------------------------------
void f10() {
	Mat f = load("fenyok.jpg"), g, lap, el;				// szines kep + szurke + Laplace + elkep deklaralasa
	cvtColor(f, g, COLOR_BGR2GRAY);						// szurkeskala (az elkereses 1 csatornan megy)
	medianBlur(g, g, 7);								// 7x7 median: zaj es apro reszletek eltuntetese -> kevesebb hamis el
	Laplacian(g, lap, CV_8U);							// Laplace (2. derivalt); ddepth = CV_8U: egy bajtos elojel nelkuli
	threshold(lap, el, 10, 255, THRESH_BINARY);			// 10 feletti gradiens -> el (255)
	Mat se = getStructuringElement(MORPH_RECT, Size(3, 3));	// 3x3 negyzet strukturaelem
	dilate(el, el, se);									// dilatacio: vastagabb, jobban lathato elek
	f.setTo(Scalar(0, 0, 0), el);						// a szines kepen ahol el van -> fekete
	imshow("F10 effekt", f);							// eredmeny
	waitKey();											// varakozas
}

// ---------------------------------------------------------------------------
// F11: kuszobolt maszk lyukai -> kulso konturok telitve rajzolva -> lyukmentes maszk
// ---------------------------------------------------------------------------
void f11() {
	Mat img = load("cat3.jpg");							// szines kep
	Mat mask = catMask(img);							// lyukas maszk (F3)
	vector<vector<Point>> cs;							// konturok: mindegyik egy pontlista
	findContours(mask.clone(), cs,						// clone: a regi OpenCV modositja a bemenetet
		RETR_EXTERNAL, CHAIN_APPROX_NONE);				// csak a KULSO konturok (a lyukak nem), minden pont tarolva
	Mat tele = Mat::zeros(mask.size(), CV_8UC1);		// ures (fekete) 1 csatornas kep az uj maszknak
	drawContours(tele, cs, -1, Scalar(255), FILLED);	// -1: minden kontur; FILLED: belseje is kitoltve -> nincs lyuk
	Mat kek(img.size(), img.type(), Scalar(255, 0, 0));	// kek hatterkep (mint F5)
	img.copyTo(kek, tele);								// macska atmasolasa a lyukmentes maszkkal
	imshow("F11 maszk eredeti", mask);					// lyukas maszk
	imshow("F11 maszk telitve", tele);					// betomott maszk
	imshow("F11 kek hatter", kek);						// eredmeny
	waitKey();											// varakozas
}

// ---------------------------------------------------------------------------
// F12: lila labda maszkja HSV-ben (OpenCV 8 bit: H 0..179, S,V 0..255)
// mert ertekek: lila H ~127-136, sotetkek labda H ~112-120 -> also hatar 125
// ---------------------------------------------------------------------------
void f12() {
	Mat b = load("tennis_balls.jpg"), hsv, lila;		// szines kep + HSV kep + maszk deklaralasa
	cvtColor(b, hsv, COLOR_BGR2HSV);					// BGR -> HSV: a szin (H) kulon csatornan
	inRange(hsv, Scalar(125, 80, 50),					// also hatar: H=125 (lila kezdete), S>=80 (ne szurkes), V>=50 (ne fekete)
		Scalar(155, 255, 255), lila);					// felso hatar: H=155; eredmeny 1 csatornas maszk
	medianBlur(lila, lila, 5);							// apro zajpontok eltuntetese a maszkrol
	Mat dest = Mat::zeros(b.size(), b.type());			// fekete kep az eredmenynek
	b.copyTo(dest, lila);								// csak a lila labda pixelei (szinesben)
	imshow("F12 maszk", lila);							// maszk
	imshow("F12 lila labda", dest);						// kimasolt labda
	waitKey();											// varakozas
}

int main() {
	f1(); f2(); f3(); f4(); f5(); f6(); f8(); f9(); f10(); f11(); f12();	// sorban mind; amelyik nem kell, kommenteld ki
	return 0;											// sikeres kilepes
}
