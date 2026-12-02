/*
 * Feladat: Keszitsd el es jelenitsd meg az alabbi kepeket:
 *   1) szurkeskalas (8 bit, 1 csatorna), 200 sor, 50 oszlop
 *   2) szines (24 bit), 50 sor, 200 oszlop
 *   3) tiszta fekete (8 bit, 1 cs.), 20 sor, 40 oszlop       -> Mat::zeros()
 *   4) tiszta feher  (8 bit, 1 cs.), 20 sor, 40 oszlop       -> konstruktor + setTo()
 *   5) tiszta piros szines (3 cs.), 99 sor, 121 oszlop       -> konstruktor + setTo() + Scalar()
 *   6) beolvasott keppel azonos meretu es tipusu kep
 *   7) beolvasott keppel azonos tipusu es szelessegu, de fele olyan magas kep
 * Forras: ocv_gyak1b_2026.pdf, "Keszitsd el es jelenitsd meg az alabbi kepeket" dia
 */
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Alapok/";

int main() {
	// 1) Mat(sorok, oszlopok, tipus) -> a pixelertekek NEM definialtak ("szemet" lehet benne)
	Mat img1(200, 50, CV_8UC1);

	// 2) 24 bit = 3 csatorna x 8 bit -> CV_8UC3
	Mat img2(50, 200, CV_8UC3);

	// 3) Mat::zeros minden elemet 0-ra allit -> fekete kep
	Mat img3 = Mat::zeros(20, 40, CV_8UC1);

	// 4) konstruktor, majd minden pixel 255 (feher) a setTo-val
	Mat img4(20, 40, CV_8UC1);
	img4.setTo(255);

	// 5) OpenCV-ben BGR a csatornasorrend -> a piros: Scalar(0, 0, 255)
	Mat img5(99, 121, CV_8UC3);
	img5.setTo(Scalar(0, 0, 255));

	// 6) a beolvasott kep meretet (size) es tipusat (type) atveve hozzuk letre
	Mat orig = imread(DIR + "kurama.jpg");
	if (orig.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}
	Mat img6(orig.size(), orig.type());

	// 7) azonos tipus es szelesseg (cols), fele magassag (rows / 2)
	Mat img7(orig.rows / 2, orig.cols, orig.type());

	imshow("1 - szurke 200x50", img1);
	imshow("2 - szines 50x200", img2);
	imshow("3 - fekete", img3);
	imshow("4 - feher", img4);
	imshow("5 - piros", img5);
	waitKey();
	destroyAllWindows();  // az elozo ablakok bezarasa

	imshow("6 - eredetivel azonos meret/tipus", img6);
	imshow("7 - fele magassag", img7);
	cout << "eredeti: " << orig.size() << ", img6: " << img6.size() << ", img7: " << img7.size() << endl;
	waitKey();
	return 0;
}
