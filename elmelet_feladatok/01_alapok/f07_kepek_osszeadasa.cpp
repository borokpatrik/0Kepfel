/*
 * Feladat: Olvass be egy hatterkepet (h) es egy rajzot (r), ellenorizd a beolvasast,
 *          meretezd at a hatteret, hogy illeszkedjen az eloterhez (resize), majd add ossze
 *          a ket kepet: u = a*h + (1-a)*r, ahol 0 < a < 1. Jelenitsd meg az eredmenyt.
 * Forras: ocv_gyak1b_2026.pdf, "Olvass be egy hatterkepet (h), Olvass be egy rajzot (r)" dia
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

// sulyozott osszeg ("attunes"): u = a*h + (1-a)*r
void osszemos(const Mat h, const Mat r, double a, Mat& u) {
	Mat h2;
	resize(h, h2, r.size());   // a pontonkenti osszeadashoz azonos meret (es tipus) kell
	u = a * h2 + (1 - a) * r;  // az eredmeny CV_8UC3 marad, a tartomanyt az OpenCV kezeli
}

int main() {
	Mat h = imread(DIR + "background.jpg");  // hatter
	Mat r = imread(DIR + "kurama.jpg");      // rajz (eloter)
	if (h.empty() || r.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat u;
	osszemos(h, r, 0.5, u);  // a = 0.5: mindket kep egyforma sullyal

	imshow("osszeg", u);
	waitKey();
	return 0;
}
