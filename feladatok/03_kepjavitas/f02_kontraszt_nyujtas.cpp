/*
 * Feladat: Probald ki a hisztogramnyujtast a dark_img.jpg kepre is. Jelenitsd meg a
 *          hisztogramjat. Miert nem mukodott az eljaras? Valaszd meg az fh erteket a
 *          hisztogram kepe alapjan (az ah maradjon a minimum), es vegezd el a kontrasztnyujtast:
 *          dest = (img - ah) * 255 / (fh - ah)
 * Forras: ocv_gyak3_kepjavitas.pdf, "Probalja ki a programot az alabbi kepre is: dark_img.jpg" dia
 *
 * Valasz: a kep max. erteke 218 (az ablak vilagos), ezert a min-max nyujtas alig valtoztat.
 * Python-nal merve: a pixelek 80%-a <= 15, 90%-a <= 52 -> fh = 60 jo valasztas
 * (a vilagos ablak telitodik / 255 lesz, de a sotet szoba reszletei lathatova valnak).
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
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Képjavítás/";

// kontrasztnyujtas tetszoleges [ah, fh] tartomanyra; az fh feletti ertekek 255-re vagodnak
void kontrasztNyujtas(const Mat img, Mat& dest, double ah, double fh) {
	dest = (img - ah) * (255.0 / (fh - ah));
}

int main() {
	Mat img = imread(DIR + "dark_img.jpg", IMREAD_GRAYSCALE);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}
	Histo::showHisto(img, "eredeti hisztogram", 1);

	double ah, fh;
	minMaxLoc(img, &ah, &fh);
	cout << "min = " << ah << ", max = " << fh << endl;  // 0 es 218 -> alig van mit nyujtani

	// 1) "automatikus" hisztogramnyujtas: szinte valtozatlan eredmeny
	Mat dest1;
	kontrasztNyujtas(img, dest1, ah, fh);

	// 2) fh a hisztogram alapjan kezzel valasztva
	Mat dest2;
	kontrasztNyujtas(img, dest2, ah, 60);
	Histo::showHisto(dest2, "nyujtott hisztogram (fh=60)", 1);

	imshow("eredeti", img);
	imshow("min-max nyujtas", dest1);
	imshow("kontrasztnyujtas fh=60", dest2);
	waitKey();
	return 0;
}
