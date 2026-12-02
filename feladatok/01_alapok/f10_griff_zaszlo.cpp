/*
 * Feladat: Olvasd be a griff kepet, meretezd at 300x300-asra, jelolj ki az elozo
 *          feladat zaszlos kepenek kozepen egy 300x300-as negyzetet, es masold ra
 *          a copyTo segitsegevel a griffes kepet (maszk nelkul).
 *          ("Kicsit meg ronda" - a feher hatter is atmasolodik, ld. kovetkezo feladat.)
 * Forras: ocv_gyak1b_2026.pdf, "Olvass be egy griff_balck.jpg-t" dia
 *         (a fajl valojaban griff_black.png)
 */
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>  // resize

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Alapok/";

// a zaszlo az elozo feladatbol (also fele piros, felso fele sarga)
void zaszlo(Mat& dest) {
	dest.create(400, 600, CV_8UC3);
	dest.setTo(Scalar(0, 0, 255));
	dest(Rect(0, 0, dest.cols, dest.rows / 2)).setTo(Scalar(0, 255, 255));
}

// a cimer a zaszlo kozepere masolva
void cimerRa(const Mat cimer, Mat& flag) {
	// a teglalap bal felso sarka: kozeppont - fel meret
	Rect kozep(flag.cols / 2 - cimer.cols / 2, flag.rows / 2 - cimer.rows / 2, cimer.cols, cimer.rows);
	// a flag(kozep) ROI az eredeti zaszlo adataira mutat, igy a copyTo a zaszloba ir
	cimer.copyTo(flag(kozep));
}

int main() {
	Mat griff = imread(DIR + "griff_black.png");
	if (griff.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}
	resize(griff, griff, Size(300, 300));  // a forras es a cel lehet ugyanaz

	Mat flag;
	zaszlo(flag);
	cimerRa(griff, flag);

	imshow("zaszlo cimerrel", flag);
	waitKey();
	return 0;
}
