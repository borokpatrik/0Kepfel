/*
 * Feladat: Olvasd be a rubber_pads.png kepet szinesben, alakitsd szurkeskalassa, kuszobolessel
 *          valaszd le az alateteket a hatterrol, kerd le a konturokat (RETR_CCOMP,
 *          CHAIN_APPROX_NONE), es rajzold korbe az alatetek kulso korvonalat
 *          (ha hier[i][3] == -1, akkor kulso kontur).
 * Forras: ocv_gyak9_kontur_partII_2026.pdf, "Olvassa be a rubber_pads.png kepet szinesben" dia
 *
 * Kuszob: 200, BINARY_INV (tanari alatet.cpp). Python-nal ellenorizve: 13 kulso kontur.
 */
#include <iostream>
#include <vector>
#include <cstdlib>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Kontúrok_kezelése/";

// a kulso konturokat veletlen szinnel rajzolja; visszaadja a darabszamot
int alatetek(Mat& img) {
	Mat gray, bin;
	cvtColor(img, gray, COLOR_BGR2GRAY);
	threshold(gray, bin, 200, 255, THRESH_BINARY_INV);  // vilagos hatter -> az alatetek feherek

	vector<vector<Point>> cont;
	vector<Vec4i> hier;
	findContours(bin, cont, hier, RETR_CCOMP, CHAIN_APPROX_NONE);

	int db = 0;
	for (int i = 0; i < (int)cont.size(); ++i) {
		if (hier[i][3] == -1) {   // csak a felso szint: maga az alatet (a lyuk nem)
			drawContours(img, cont, i, Scalar(rand() % 256, rand() % 256, rand() % 256), 2);
			++db;
		}
	}
	return db;
}

int main() {
	Mat img = imread(DIR + "rubber_pads.png", IMREAD_COLOR);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	cout << alatetek(img) << " alatet van a kepen" << endl;

	imshow("alatetek", img);
	waitKey();
	return 0;
}
