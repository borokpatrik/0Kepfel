/*
 * Feladat: Olvasd be a kurama.jpg kepet, vagj le 50-50 pixelt a kep minden oldalarol
 *          (a kep kozeperol keszits masolatot), es mentsd el a kapott kepet (imwrite).
 * Forras: ocv_gyak1b_2026.pdf, "Olvasd be a kurama.jpg kepet. Vagj le 50-50 pixelt" dia
 */
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Alapok/";

// keret levagasa minden oldalrol
void levag(const Mat src, Mat& dest, int keret) {
	// Rect(x, y, szelesseg, magassag): a teglalapnak teljesen a kepen belul kell lennie
	Rect r(keret, keret, src.cols - 2 * keret, src.rows - 2 * keret);
	// src(r) csak egy "ablak" az eredeti adatra (sekely) -> clone, hogy fuggetlen legyen
	dest = src(r).clone();
}

int main() {
	Mat img = imread(DIR + "kurama.jpg");
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat dest;
	levag(img, dest, 50);

	imwrite("kurama_vagott.png", dest);  // a munkakonyvtarba ment
	imshow("vagott", dest);
	waitKey();
	return 0;
}
