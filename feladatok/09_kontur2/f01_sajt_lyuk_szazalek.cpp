/*
 * Feladat: Olvasd be valamelyik sajtos kepet, alakitsd szurkeskalassa, kuszobolessel valaszd le
 *          a feher hatteret a sajtrol, kerd le a konturokat hierarchiaval
 *          (findContours(..., hier, RETR_CCOMP, CHAIN_APPROX_NONE)), es hatarozd meg, hany
 *          szazalek a lyuk a sajtszeletben. Ellenorzeskent rajzold is ki: ha az i. konturnak
 *          nincs szuloje (hier[i][3] == -1), az a sajtlap, kulonben ureg. Terulet: contourArea.
 * Forras: ocv_gyak9_kontur_partII_2026.pdf, "Olvassa be valamelyik sajtos kepet... hany szazalek a lyuk" dia
 *
 * Python-nal ellenorizve: sajt.png, 250-es kuszob (INV) + 5x5 median -> kb. 9.3% lyuk.
 */
#include <iostream>
#include <vector>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/geometry.hpp>  // OpenCV 5: contourArea (geometry/2d.hpp); OpenCV 4-nel torold

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Kontúrok_kezelése/";

// a lyukak aranya szazalekban; a konturokat ra is rajzolja a kepre
double lyukSzazalek(Mat& img) {
	Mat gray, bin;
	cvtColor(img, gray, COLOR_BGR2GRAY);
	threshold(gray, bin, 250, 255, THRESH_BINARY_INV);  // a sajt feher, a hatter es a lyukak feketek
	medianBlur(bin, bin, 5);

	vector<vector<Point>> cont;
	vector<Vec4i> hier;  // [0] kovetkezo, [1] elozo, [2] elso gyerek, [3] szulo indexe (-1: nincs)
	// RETR_CCOMP: ket szint -> kulso konturok es a bennuk levo lyukak
	findContours(bin, cont, hier, RETR_CCOMP, CHAIN_APPROX_NONE);

	double sajt = 0, lyuk = 0;
	for (int i = 0; i < (int)cont.size(); ++i) {
		if (hier[i][3] == -1) {   // nincs szulo -> kulso kontur: a sajtlap
			sajt += contourArea(cont[i]);
			drawContours(img, cont, i, Scalar(0, 255, 0), 2);
		}
		else {                    // van szulo -> ureg
			lyuk += contourArea(cont[i]);
			drawContours(img, cont, i, Scalar(0, 0, 255), 2);
		}
	}
	// a kulso kontur terulete a lyukakat is tartalmazza -> lyuk / teljes sajtlap
	return lyuk / sajt * 100.0;
}

int main() {
	Mat img = imread(DIR + "sajt.png", IMREAD_COLOR);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	double p = lyukSzazalek(img);
	cout << "A sajtszelet kb. " << p << " %-a lyuk." << endl;

	imshow("sajt (zold) es lyukak (piros)", img);
	waitKey();
	return 0;
}
