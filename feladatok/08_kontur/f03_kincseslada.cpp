/*
 * Feladat: Olvasd be a kincseslada.png kepet szinesben, kuszobold (a ladak maszkjat kell
 *          megkapnod), szukseg eseten alkalmazz zajszurest. Gyujtsd ossze a kulso konturokat
 *          (CHAIN_APPROX_NONE). A ket kontur kozul valaszd ki a nagyobb indexet, rajzold ki
 *          es jelenitsd meg. Mi tortenik CHAIN_APPROX_SIMPLE eseten? Jelenitsd meg a 0. es
 *          az 1. kontur meretet.
 * Forras: ocv_gyak8_kontur_2026.pdf, "Olvasd be a kincseslada.png kepet szinesben" dia
 *
 * Merve (Python): 240-es kuszob (INV) utan 48 kontur (fenyes reszek, zaj), 5x5 median utan 2.
 * Meret (pontszam) NONE eseten ~500 es ~1300; SIMPLE eseten jelentosen kevesebb pont, mert
 * az egyenes (vizszintes/fuggoleges/atlos) szakaszoknak csak a vegpontjai maradnak.
 */
#include <iostream>
#include <vector>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Kontúrok_kezelése/";

void ladaMaszk(const Mat img, Mat& bin) {
	Mat gray;
	cvtColor(img, gray, COLOR_BGR2GRAY);
	threshold(gray, bin, 240, 255, THRESH_BINARY_INV);  // feher hatter -> a ladak lesznek feherek
	medianBlur(bin, bin, 5);                            // a ladak fenyes foltjai okozta lyukak/zaj ellen
}

// a tobb pontbol allo kontur indexe
int nagyobbIndex(const vector<vector<Point>>& c) {
	int idx = 0;
	for (int i = 1; i < (int)c.size(); ++i)
		if (c[i].size() > c[idx].size())
			idx = i;
	return idx;
}

// a nagyobb lada konturja a dest-re rajzolva; false, ha nem 2 kontur lett
bool nagyobbLada(const Mat img, const Mat bin, Mat& dest) {
	vector<vector<Point>> c_none, c_simple;
	findContours(bin, c_none, RETR_EXTERNAL, CHAIN_APPROX_NONE);
	findContours(bin, c_simple, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
	if (c_none.size() < 2)
		return false;

	cout << "NONE:   0. kontur " << c_none[0].size() << " pont, 1. kontur " << c_none[1].size() << " pont" << endl;
	cout << "SIMPLE: 0. kontur " << c_simple[0].size() << " pont, 1. kontur " << c_simple[1].size() << " pont" << endl;

	dest = img.clone();
	drawContours(dest, c_none, nagyobbIndex(c_none), Scalar(0, 0, 255), 2);
	return true;
}

int main() {
	Mat img = imread(DIR + "kincseslada.png", IMREAD_COLOR);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat bin, dest;
	ladaMaszk(img, bin);
	if (!nagyobbLada(img, bin, dest)) {
		cout << "Nem 2 kontur lett, allits a kuszobon / szuron!" << endl;
		return -1;
	}

	imshow("maszk", bin);
	imshow("nagyobb lada", dest);
	waitKey();
	return 0;
}
