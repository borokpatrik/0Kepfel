/*
 * Feladat: Olvasd be a qrcode.png kepet szurkeskalaban, es alkalmazz adaptiv kuszobolest:
 *          ADAPTIVE_THRESH_MEAN_C, THRESH_BINARY_INV, blokkmeret 41, C = 5.
 * Forras: ocv_gyak4_kuszoboles.pdf, "Olvassuk be a qrcode.png kepet szurkeskalaban" dia
 */
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Küszöbölés/";

void qrKuszob(const Mat img, Mat& dest) {
	// a kuszob pontonkent a 41x41-es kornyezet atlaga - 5 -> az egyenetlen megvilagitas
	// nem zavar; BINARY_INV: a sotet QR modulok lesznek feherek
	adaptiveThreshold(img, dest, 255, ADAPTIVE_THRESH_MEAN_C, THRESH_BINARY_INV, 41, 5);
}

int main() {
	Mat img = imread(DIR + "qrcode.png", IMREAD_GRAYSCALE);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat dest;
	qrKuszob(img, dest);

	imshow("eredeti", img);
	imshow("adaptiv kuszob", dest);
	waitKey();
	return 0;
}
