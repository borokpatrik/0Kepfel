/*
 * Feladat: Olvasd be az objektumok.png kepet szinesben, konvertald szurkeskalassa (a szines
 *          kepet orizd meg), a findContours-szal nyerd ki a kulso korvonalakat
 *          (CHAIN_APPROX_NONE). Jard be a korvonalakat, rajzold ki oket, es jelenitsd meg
 *          a meretuket a kepen (putText; pont: az i. kontur 0. koordinataja; FONT_HERSHEY_PLAIN).
 *          Nezd meg, mi valtozik CHAIN_APPROX_SIMPLE eseten!
 * Forras: ocv_gyak8_kontur_2026.pdf, "Olvasd be az objektumok.png kepet szinesben" dia
 */
#include <iostream>
#include <vector>
#include <string>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Kontúrok_kezelése/";

// konturok + pontszamuk kirajzolasa
void konturMeretek(const Mat img, Mat& dest, int metodus) {
	Mat gray;
	cvtColor(img, gray, COLOR_BGR2GRAY);  // a kep eleve fekete-feher, nem kell kuszobolni

	vector<vector<Point>> contours;
	findContours(gray, contours, RETR_EXTERNAL, metodus);

	dest = img.clone();
	drawContours(dest, contours, -1, Scalar(0, 0, 255), 2);
	for (const vector<Point>& c : contours)
		putText(dest, to_string(c.size()), c[0], FONT_HERSHEY_PLAIN, 1.0, Scalar(0, 255, 0));
}

int main() {
	Mat img = imread(DIR + "objektumok.png", IMREAD_COLOR);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat d1, d2;
	konturMeretek(img, d1, CHAIN_APPROX_NONE);    // minden konturpont tarolva
	konturMeretek(img, d2, CHAIN_APPROX_SIMPLE);  // csak az egyenes szakaszok vegpontjai
	// pl. a negyzetnel SIMPLE-lel 4 pont marad, a kornel / gorbe alakzatoknal alig csokken

	imshow("CHAIN_APPROX_NONE", d1);
	imshow("CHAIN_APPROX_SIMPLE", d2);
	waitKey();
	return 0;
}
