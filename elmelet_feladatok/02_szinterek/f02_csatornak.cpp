/*
 * Feladat: Olvass be egy szines kepet es jelenitsd meg. Bontsd csatornakra (split),
 *          es jelenitsd meg a csatornak kepeit is. Figyeld meg, hogy a kulonbozo
 *          szinek hogyan jelennek meg az egyes csatornakon.
 * Forras: ocv_gyak2_rgb_hsv_lab_2026.pdf, "Olvasson be egy szines kepet... Bontsa csatornakra" dia
 */
#include <iostream>
#include <vector>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Pixelenkénti_elérés_színterek/";

int main() {
	Mat img = imread(DIR + "orange1.jpg", IMREAD_COLOR);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	vector<Mat> chs;
	split(img, chs);  // 3 db 1 csatornas (szurkeskalas) kep: chs[0]=B, chs[1]=G, chs[2]=R

	// egy csatorna kepen: vilagos = abban a szinkomponensben eros a pixel
	// (pl. a narancs a piros csatornan vilagos, a kek csatornan sotet)
	imshow("eredeti", img);
	imshow("B (kek) csatorna", chs[0]);
	imshow("G (zold) csatorna", chs[1]);
	imshow("R (piros) csatorna", chs[2]);
	waitKey();
	return 0;
}
