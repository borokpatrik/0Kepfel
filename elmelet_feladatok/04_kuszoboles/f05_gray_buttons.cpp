/*
 * Feladat: Olvasd be a gray_buttons kepet. A gombok kiemelesehez hasznald a (dian a
 *          hisztogramon) latott tartomanyt (inRange), hasznalj medianszurot a zaj
 *          eltavolitasara, invertald a maszkot, es allits minden erteket nullara a maszk alatt.
 * Forras: ocv_gyak4_kuszoboles.pdf, "Olvasd be a gray_buttons kepet" dia
 *
 * Tartomany: 165-213 (tanari megoldas f4_savkivagas.cpp; a histo.h-val meg is nezheted).
 */
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include "histo.h"

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Küszöbölés/";

// a gombok megtartasa, minden mas 0
void gombKiemeles(const Mat img, Mat& dest) {
	Mat mask;
	inRange(img, 165, 213, mask);   // a gombok intenzitassava -> 255
	medianBlur(mask, mask, 7);      // a hatterben levo, savba eso szorvany pontok eltavolitasa

	dest = img.clone();
	dest.setTo(0, 255 - mask);      // invertalt maszk: a gombokon KIVULI pontok nullazasa
}

int main() {
	Mat img = imread(DIR + "gray_buttons.jpg", IMREAD_GRAYSCALE);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}
	Histo::showHisto(img, "hisztogram", 1);  // ezen latszik a gombokhoz tartozo csucs

	Mat dest;
	gombKiemeles(img, dest);

	imshow("eredeti", img);
	imshow("gombok", dest);
	waitKey();
	return 0;
}
