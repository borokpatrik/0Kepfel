/*
 * Feladat: Olvasd be a mormota_kekhatter.jpg kepet, konvertald HSV-be, az inRange-dzsel
 *          hatarozd meg a kek resz maszkjat, invertald a maszkot. Olvasd be a DEIK kepet,
 *          jelolj ki a bal also sarokban egy mormota meretu teglalapot
 *          (bal felso sarok: (0, (deik.rows-1) - mormota.rows)), es masold ra a mormotat
 *          hatter nelkul, a maszk segitsegevel.
 * Forras: ocv_gyak2_rgb_hsv_lab_2026.pdf, "Olvassuk be a mormota_kekhatter.jpg kepet" dia
 *
 * Kek tartomany: H 80-160 (orai kod; Python-nal ellenorizve: a kep ~68%-a kek hatter).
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

// a mormota maszkja: minden, ami nem kek hatter
void mormotaMaszk(const Mat src, Mat& mask) {
	Mat hsv;
	cvtColor(src, hsv, COLOR_BGR2HSV);
	// H: 80-160 a cian-kek-lila tartomany; S, V barmi
	inRange(hsv, Scalar(80, 0, 0), Scalar(160, 255, 255), mask);  // kek = 255
	mask = 255 - mask;  // invertalas (1 csatornas maszk) -> a mormota lesz feher
}

// mormota a hatterkep bal also sarkaba, a maszk alapjan
void mormotaMasolo(const Mat mormota, Mat& deik) {
	Mat mask;
	mormotaMaszk(mormota, mask);
	// bal also sarok: x = 0, y = (utolso sor) - mormota magassaga
	Rect r(0, (deik.rows - 1) - mormota.rows, mormota.cols, mormota.rows);
	mormota.copyTo(deik(r), mask);  // csak a maszk feher pontjai masolodnak
}

int main() {
	Mat mormota = imread(DIR + "mormota_kekhatter.jpg", IMREAD_COLOR);
	Mat deik = imread(DIR + "Deik.jpg", IMREAD_COLOR);
	if (mormota.empty() || deik.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	mormotaMasolo(mormota, deik);

	imshow("mormota a DEIK elott", deik);
	waitKey();
	return 0;
}
