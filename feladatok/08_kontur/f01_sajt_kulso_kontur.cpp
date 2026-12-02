/*
 * Feladat: Olvasd be szines kepkent valamelyik sajtos kepet, konvertald szurkeskalassa
 *          (a szines kepet orizd meg), kuszobold, a findContours fuggvennyel nyerd ki a
 *          kulso korvonalat, rajzold ki a szines kepre es jelenitsd meg. A konzolra ird ki,
 *          hany konturt talalt. Ha nem 1 az ertek, vegezz medianszurest a kuszoboles utan.
 * Forras: ocv_gyak8_kontur_2026.pdf, "Olvasd be szines kepkent valamelyik sajtos kepet" dia
 *
 * Merve (Python): 250-es kuszobbel (INV) median nelkul 3 kulso kontur van (zajpontok),
 * 5x5-os median utan 1.
 */
#include <iostream>
#include <vector>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Kontúrok_kezelése/";

void sajtKontur(const Mat img, vector<vector<Point>>& contours) {
	Mat gray, bin;
	cvtColor(img, gray, COLOR_BGR2GRAY);
	// a findContours a nem 0 pontokat tekinti objektumnak -> a sajt legyen feher (INV)
	threshold(gray, bin, 250, 255, THRESH_BINARY_INV);

	// RETR_EXTERNAL: csak a legkulso korvonalak (a lyukak nem); NONE: minden pontot eltarol
	findContours(bin, contours, RETR_EXTERNAL, CHAIN_APPROX_NONE);
	cout << "konturok szama median nelkul: " << contours.size() << endl;

	if (contours.size() != 1) {
		medianBlur(bin, bin, 5);  // a kis zajfoltok kulon "objektumnak" szamitanak -> eltavolitjuk
		findContours(bin, contours, RETR_EXTERNAL, CHAIN_APPROX_NONE);
		cout << "konturok szama median utan: " << contours.size() << endl;
	}
}

int main() {
	Mat img = imread(DIR + "sajt.png", IMREAD_COLOR);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	vector<vector<Point>> contours;  // minden kontur egy pontvektor
	sajtKontur(img, contours);

	// -1: az osszes kontur kirajzolasa; 2 pixel vastag piros vonal
	drawContours(img, contours, -1, Scalar(0, 0, 255), 2);
	imshow("sajt korvonal", img);
	waitKey();
	return 0;
}
