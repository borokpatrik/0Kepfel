/*
 * Feladat1 (korvonal meghatarozas): Olvasd be a sajt.png kepet szurkeskalaban, es
 *          hatarozd meg a sajt (es a lyukak) korvonalat morfologiai muveletek segitsegevel.
 * Forras: ocv_gyak5_morfologia.pdf, "Olvassa be sajt.png kepet... Feladat1" dia
 *
 * Kuszob: 250, BINARY_INV (feher hatter, a sajt sotetebb) + 5x5 median (tanari megoldas).
 */
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Morfológia/";

// sajt maszk: a sajt feher, a hatter es a lyukak feketek
void sajtMaszk(const Mat gray, Mat& bin) {
	// a hatter tiszta feher (~255) -> a 250 alatti pontok a sajt; INV, hogy a sajt legyen feher
	threshold(gray, bin, 250, 255, THRESH_BINARY_INV);
	medianBlur(bin, bin, 5);  // apro zajpontok ellen
}

// kulso korvonal: dilatalt - eredeti (a sajton KIVULI 1 pixeles sav)
void korvonalKulso(const Mat bin, Mat& dest) {
	dilate(bin, dest, getStructuringElement(MORPH_RECT, Size(3, 3)));
	dest = dest - bin;
}

// belso korvonal: eredeti - erodalt (a sajt SZELSO pontjai)
void korvonalBelso(const Mat bin, Mat& dest) {
	erode(bin, dest, getStructuringElement(MORPH_RECT, Size(3, 3)));
	dest = bin - dest;
}

int main() {
	Mat img = imread(DIR + "sajt.png", IMREAD_GRAYSCALE);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat bin, kulso, belso, grad;
	sajtMaszk(img, bin);
	korvonalKulso(bin, kulso);
	korvonalBelso(bin, belso);
	// harmadik lehetoseg: morfologiai gradiens = dilatalt - erodalt (2 pixel vastag)
	morphologyEx(bin, grad, MORPH_GRADIENT, getStructuringElement(MORPH_RECT, Size(3, 3)));

	imshow("maszk", bin);
	imshow("korvonal: dilatalt - eredeti", kulso);
	imshow("korvonal: eredeti - erodalt", belso);
	imshow("MORPH_GRADIENT", grad);
	waitKey();
	return 0;
}
