/*
 * Feladat: Ugyanaz, mint az elozo (narancsok atmasolasa egy masik kepre), de pixelszintu
 *          masolas helyett beepitett fuggvenyekkel: inRange (maszk) + copyTo (maszkolt masolas).
 * Forras: ocv_gyak2_rgb_hsv_lab_2026.pdf, "A feladat ugyanaz... alkalmazzon beepitett fuggvenyeket" dia
 */
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Pixelenkénti_elérés_színterek/";

void narancsmasoloInRange(const Mat src, Mat& dest) {
	Mat hsv, mask;
	cvtColor(src, hsv, COLOR_BGR2HSV);

	// mask(i,j) = 255, ha also <= hsv(i,j) <= felso MINDHAROM csatornan, kulonben 0
	// H: 0-30 (narancs), S es V: barmi (0-255)
	inRange(hsv, Scalar(0, 0, 0), Scalar(30, 255, 255), mask);

	// fekete kep, hogy a maszkon kivuli pontok feketek legyenek
	dest = Mat::zeros(src.size(), src.type());
	// csak ott masol, ahol a maszk nem 0
	src.copyTo(dest, mask);
}

int main() {
	Mat img = imread(DIR + "orange1.jpg", IMREAD_COLOR);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat dest;
	narancsmasoloInRange(img, dest);

	imshow("eredeti", img);
	imshow("narancsok (inRange + copyTo)", dest);
	waitKey();
	return 0;
}
