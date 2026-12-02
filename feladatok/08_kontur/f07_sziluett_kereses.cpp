/*
 * Feladat: Olvasd be a sziluettek.png es a sziluett_rak.png kepet szurkeskalaban, kuszobold
 *          mindket kepet (az objektum valjon feherre!), detektald a kulso konturokat mindket
 *          kepen, es a matchShapes segitsegevel keresd meg a "rakot" (skorpiot) az allatok kozott.
 * Forras: ocv_gyak8_kontur_2026.pdf, "Olvasd be a sziluettek.png kepet szurkeskalaban" dia
 *
 * Python-nal ellenorizve: a mintakep legnagyobb konturja (a tobbi 1-2 pixeles zaj) a
 * sziluettek kozott a (397, 204) bal felso sarku, 64x63-as befoglalo teglalapu allatra
 * illeszkedik legjobban (I1, I2 es I3 modszerrel is).
 */
#include <iostream>
#include <vector>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/geometry.hpp>  // OpenCV 5: matchShapes, contourArea (OpenCV 4-nel torold)

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Kontúrok_kezelése/";

void kulsoKonturok(const Mat gray, vector<vector<Point>>& contours) {
	Mat bin;
	// fekete sziluett feher hatteren -> INV, hogy az objektum legyen feher
	threshold(gray, bin, 128, 255, THRESH_BINARY_INV);
	findContours(bin, contours, RETR_EXTERNAL, CHAIN_APPROX_NONE);
}

// a legjobban illeszkedo kontur indexe
int legjobbEgyezes(const vector<Point>& minta, const vector<vector<Point>>& c) {
	int best = -1;
	double bestD = 1e9;
	for (int i = 0; i < (int)c.size(); ++i) {
		if (contourArea(c[i]) < 50)    // apro zajfoltok kihagyasa
			continue;
		double d = matchShapes(minta, c[i], CONTOURS_MATCH_I2, 0.0);  // kisebb = hasonlobb
		if (d < bestD) {
			bestD = d;
			best = i;
		}
	}
	return best;
}

// a mintat (rak) megkeresi a sziluettek kozott, es pirossal kitoltve rajzolja ki
void rakKereso(const Mat img, const Mat rak, Mat& canvas) {
	vector<vector<Point>> c, cr;
	kulsoKonturok(img, c);
	kulsoKonturok(rak, cr);

	cvtColor(img, canvas, COLOR_GRAY2BGR);  // szines vaszon, hogy piros legyen a jeloles
	if (cr.empty())
		return;

	// a mintakepen a legnagyobb kontur a rak (a tobbi apro zaj)
	int ri = 0;
	for (int i = 1; i < (int)cr.size(); ++i)
		if (contourArea(cr[i]) > contourArea(cr[ri]))
			ri = i;

	int idx = legjobbEgyezes(cr[ri], c);
	if (idx >= 0)
		drawContours(canvas, c, idx, Scalar(0, 0, 255), FILLED);
}

int main() {
	Mat img = imread(DIR + "sziluettek.png", IMREAD_GRAYSCALE);
	Mat rak = imread(DIR + "sziluett_rak.png", IMREAD_GRAYSCALE);
	if (img.empty() || rak.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat canvas;
	rakKereso(img, rak, canvas);

	imshow("minta", rak);
	imshow("talalat", canvas);
	waitKey();
	return 0;
}
