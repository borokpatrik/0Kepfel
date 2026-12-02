/*
 * Feladat: Terj at olyan szinterre, ahol elvalik a szinezet es a vilagossaginformacio
 *          (HSV, Lab, YCbCr). Bontsd csatornakra, vegezd el a hisztogramkiegyenlitest
 *          CSAK a vilagossagot tartalmazo csatornara (V / L / Y), olvaszd ossze
 *          a csatornakat, es terj vissza BGR-be.
 * Forras: ocv_gyak3_kepjavitas.pdf, "Terjen at olyan szinterre, ahol elvalik a szinezet..." dia
 */
#include <iostream>
#include <vector>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include "histo.h"

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Pixelenkénti_elérés_színterek/";

// kiegyenlites Lab szinterben, csak az L (vilagossag) csatornan
void kiegyenlitesLab(const Mat img, Mat& dest) {
	Mat lab;
	cvtColor(img, lab, COLOR_BGR2Lab);  // 8 bites kepnel L is 0..255-re skalazott
	vector<Mat> chs;
	split(lab, chs);
	equalizeHist(chs[0], chs[0]);       // csak L -> a szinezet (a, b) valtozatlan marad
	merge(chs, lab);
	cvtColor(lab, dest, COLOR_Lab2BGR);
}

// ugyanez HSV-ben: a V csatorna (index 2) a vilagossag
void kiegyenlitesHSV(const Mat img, Mat& dest) {
	Mat hsv;
	cvtColor(img, hsv, COLOR_BGR2HSV);
	vector<Mat> chs;
	split(hsv, chs);
	equalizeHist(chs[2], chs[2]);
	merge(chs, hsv);
	cvtColor(hsv, dest, COLOR_HSV2BGR);
}

// ugyanez YCrCb-ben: az Y csatorna (index 0) a vilagossag
void kiegyenlitesYCrCb(const Mat img, Mat& dest) {
	Mat ycc;
	cvtColor(img, ycc, COLOR_BGR2YCrCb);
	vector<Mat> chs;
	split(ycc, chs);
	equalizeHist(chs[0], chs[0]);
	merge(chs, ycc);
	cvtColor(ycc, dest, COLOR_YCrCb2BGR);
}

int main() {
	Mat img = imread(DIR + "orange1.jpg", IMREAD_COLOR);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat d1, d2, d3;
	kiegyenlitesLab(img, d1);
	kiegyenlitesHSV(img, d2);
	kiegyenlitesYCrCb(img, d3);

	imshow("eredeti", img);
	imshow("kiegyenlites: Lab - L", d1);
	imshow("kiegyenlites: HSV - V", d2);
	imshow("kiegyenlites: YCrCb - Y", d3);
	waitKey();
	return 0;
}
