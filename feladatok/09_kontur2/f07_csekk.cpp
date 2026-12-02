/*
 * Feladat: Olvasd be a scsekk.png kepet, kuszobold a kek csatornan, gyujtsd ossze a kulso
 *          konturokat. Barmilyen modszerrel (pozicio, meret, 2. legnagyobb kontur, ...) talald
 *          meg a feladoveveny konturjat, hatarozd meg a befoglalo teglalapjat, es ez alapjan
 *          mentsd a feladovevenyt. A feladovevenyen belul gyujtsd be ismet a konturokat,
 *          talald meg az osszeget (szamjeggyel kiirt) tartalmazo reszt, es mentsd kulon kepre.
 * Forras: ocv_gyak9_kontur_partII_2026.pdf, "Olvassuk be a scsekk.png kepet" dia
 *
 * Merve (Python):
 *  - a sarga csekk B erteke ~95, a feher hattere 255 -> B csatornan 200-as kuszob, INV
 *  - pontszam szerint a legnagyobb kontur a jobb oldali atutalasi megbizas, a 2. legnagyobb
 *    a feladoveveny (bal oldal, ~327x532)
 *  - a feladovevenyen belul az "Osszeg" mezo 9 feher cellaja lyuk (gyerek kontur) a sarga
 *    lapon, a cellak a vevenyen belul a felso 20%-ban vannak (y ~ 43, magassag ~32)
 *    -> a 200 pixelnel nagyobb, felso 20%-ba eso lyukak befoglalo teglalapjainak unioja.
 */
#include <iostream>
#include <vector>
#include <algorithm>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/geometry.hpp>  // OpenCV 5: boundingRect, contourArea (OpenCV 4-nel torold)

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Kontúrok_kezelése/";

// B csatorna kuszobolese: a sarga/piros (keves kek) lesz feher, a feher papir fekete
void kekKuszob(const Mat img, Mat& bin) {
	vector<Mat> chs;
	split(img, chs);
	threshold(chs[0], bin, 200, 255, THRESH_BINARY_INV);
}

// a feladoveveny befoglalo teglalapja: a pontszam szerint 2. legnagyobb kulso kontur
Rect feladoveveny(const Mat img) {
	Mat bin;
	kekKuszob(img, bin);
	vector<vector<Point>> conts;
	findContours(bin, conts, RETR_EXTERNAL, CHAIN_APPROX_NONE);

	// a legnagyobb kontur indexe (a dian levo lambda-s megoldas)
	auto nagyobb = [](const vector<Point>& a, const vector<Point>& b) { return a.size() < b.size(); };
	int idx = max_element(conts.begin(), conts.end(), nagyobb) - conts.begin();
	conts.erase(conts.begin() + idx);  // a legnagyobbat toroljuk...
	idx = max_element(conts.begin(), conts.end(), nagyobb) - conts.begin();  // ...igy ez a 2. legnagyobb
	return boundingRect(conts[idx]);
}

// az osszeg cellainak kozos befoglalo teglalapja a vevenyen belul
Rect osszegMezo(const Mat veveny) {
	Mat bin;
	kekKuszob(veveny, bin);
	vector<vector<Point>> c;
	vector<Vec4i> h;
	// CCOMP: a feher cellak a sarga lapon lyukak -> van szulojuk
	findContours(bin, c, h, RETR_CCOMP, CHAIN_APPROX_NONE);

	Rect osszeg;  // ures teglalap (0, 0, 0, 0)
	for (int i = 0; i < (int)c.size(); ++i) {
		if (h[i][3] == -1 || contourArea(c[i]) < 200)  // csak a nagyobb lyukak (cellak)
			continue;
		Rect r = boundingRect(c[i]);
		if (r.y > veveny.rows * 0.2)                    // csak a felso resz (Osszeg mezo)
			continue;
		osszeg = osszeg.area() == 0 ? r : (osszeg | r); // a | operator: ket teglalap unioja
	}
	return osszeg;
}

int main() {
	Mat img = imread(DIR + "scsekk.png", IMREAD_COLOR);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat veveny = img(feladoveveny(img)).clone();
	imwrite("feladoveveny.png", veveny);

	Rect r = osszegMezo(veveny);
	if (r.area() == 0) {
		cout << "Az osszeg mezo nem talalhato!" << endl;
		return -1;
	}
	Mat osszeg = veveny(r).clone();
	imwrite("osszeg.png", osszeg);

	imshow("feladoveveny", veveny);
	imshow("osszeg", osszeg);
	waitKey();
	return 0;
}
