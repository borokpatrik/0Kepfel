/*
 * Feladat: Olvasd be a dog.jpg kepet szinesben, konvertald szurkeskalassa (a szines kepet
 *          orizd meg), a findContours fuggvennyel nyerd ki a kulso korvonalakat, es CSAK
 *          a kutya konturjat rajzold ki. Jard be a kontur vektort, es a kontur tulajdonsaga
 *          alapjan dontsd el a kirajzolast: contours[i].size() (pontok szama),
 *          arcLength(contours[i], true) (ivhossz), contourArea(contours[i]) (terulet).
 * Forras: ocv_gyak8_kontur_2026.pdf, "Olvasd be az dog.jpg kepet szinesben" dia (2x szerepel)
 *
 * Kuszob: 100, BINARY (a kutya vilagos, a hatter sotet; ld. kuszobolos gyakorlat).
 * A kutya a legnagyobb teruletu kontur -> azt rajzoljuk ki.
 */
#include <iostream>
#include <vector>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/geometry.hpp>  // OpenCV 5: contourArea, arcLength itt van (OpenCV 4-nel torold)

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Kontúrok_kezelése/";

// a legnagyobb teruletu kontur indexe (-1, ha nincs kontur)
int legnagyobbKontur(const vector<vector<Point>>& contours) {
	int idx = -1;
	double maxA = 0;
	for (int i = 0; i < (int)contours.size(); ++i) {
		double a = contourArea(contours[i]);  // a kontur altal kozbezart terulet
		if (a > maxA) {
			maxA = a;
			idx = i;
		}
	}
	return idx;
}

// a kutya konturjanak kirajzolasa a szines kepre
void kutyaKontur(Mat& img) {
	Mat gray, bin;
	cvtColor(img, gray, COLOR_BGR2GRAY);
	threshold(gray, bin, 100, 255, THRESH_BINARY);

	vector<vector<Point>> contours;
	findContours(bin, contours, RETR_EXTERNAL, CHAIN_APPROX_NONE);

	// a tulajdonsagok kiirasa: a kutya messze kiemelkedik a zajfoltok kozul
	for (int i = 0; i < (int)contours.size(); ++i)
		cout << i << ": pontok = " << contours[i].size() << ", ivhossz = " << arcLength(contours[i], true)
			<< ", terulet = " << contourArea(contours[i]) << endl;

	int kutya = legnagyobbKontur(contours);
	if (kutya >= 0)
		drawContours(img, contours, kutya, Scalar(0, 0, 255), 2);  // csak a kutya konturja
}

int main() {
	Mat img = imread(DIR + "dog.jpg", IMREAD_COLOR);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	kutyaKontur(img);

	imshow("kutya kontur", img);
	waitKey();
	return 0;
}
