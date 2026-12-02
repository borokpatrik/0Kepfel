/*
 * Feladat: Olvasd be a kurama.jpg kepet, meretezd at 200x200 pixelesre, olvasd be a
 *          background.jpg-t, jelolj ki a kozepen egy 200x200-as reszt, es masold oda
 *          a lekicsinyitett Kurama kepet.
 * Forras: ocv_gyak1b_2026.pdf, "Olvasd be a kurama.jpg kepet. Meretezd at 200x200 pixelesre" dia
 */
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>  // resize

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Alapok/";

// a kis kep a nagy kep kozepere masolva
void kozepreMasol(const Mat kicsi, Mat& bg) {
	Rect kozep(bg.cols / 2 - kicsi.cols / 2, bg.rows / 2 - kicsi.rows / 2, kicsi.cols, kicsi.rows);
	kicsi.copyTo(bg(kozep));  // a ROI-n keresztul az eredeti hatterkepbe ir
}

int main() {
	Mat kurama = imread(DIR + "kurama.jpg");
	Mat bg = imread(DIR + "background.jpg");
	if (kurama.empty() || bg.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	resize(kurama, kurama, Size(200, 200));  // Size(szelesseg, magassag)
	kozepreMasol(kurama, bg);

	imshow("eredmeny", bg);
	waitKey();
	return 0;
}
