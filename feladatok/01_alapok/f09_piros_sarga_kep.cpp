/*
 * Feladat: Keszits egy 400 sorbol es 600 oszlopbol allo szines (3 csatornas) kepet,
 *          szinezd pirosra a setTo-val, hozz letre egy teglalapot, mely a kep felso
 *          felet jeloli ki, es szinezd at sargara a kijelolt reszt.
 * Forras: ocv_gyak1b_2026.pdf, "Keszitsd egy 400 sorbol es 600 oszlopbol allo szines kepet" dia
 */
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>

using namespace std;
using namespace cv;

// zaszlo: also fele piros, felso fele sarga
void zaszlo(Mat& dest) {
	dest.create(400, 600, CV_8UC3);              // 400 sor, 600 oszlop, 3 csatorna
	dest.setTo(Scalar(0, 0, 255));               // BGR sorrend -> piros
	Rect felso(0, 0, dest.cols, dest.rows / 2);  // x, y, szelesseg, magassag
	dest(felso).setTo(Scalar(0, 255, 255));      // zold + piros = sarga; a ROI az eredetibe ir
}

int main() {
	Mat img;
	zaszlo(img);
	imshow("zaszlo", img);
	waitKey();
	return 0;
}
