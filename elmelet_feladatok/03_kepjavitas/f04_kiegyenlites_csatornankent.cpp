/*
 * Feladat: Hisztogramkiegyenlites szines kepre: bontsd csatornakra a kepet (split),
 *          hajtsd vegre a kiegyenlitest minden csatornara (equalizeHist), olvaszd ossze
 *          a csatornakat (merge). Miert olyan szornyu az eredmeny? Hogyan valtozik
 *          a hisztogram az egyes csatornakon?
 * Forras: ocv_gyak3_kepjavitas.pdf, "Hisztogram kiegyenlites szines kepekre" dia
 *
 * Valasz: a B, G, R csatornak egymastol fuggetlenul torzulnak, igy a pixelek csatornak
 * kozotti aranya (= a szinezet) megvaltozik -> szintorzulas, hamis szinek.
 */
#include <iostream>
#include <vector>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include "histo.h"

using namespace std;
using namespace cv;

// a dian levo narancsos kep megfeleloje a szinteres gyakorlat kepei kozott van
// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Pixelenkénti_elérés_színterek/";

// minden csatorna kulon kiegyenlitve -> szintorzulas!
void kiegyenlitesCsatornankent(const Mat img, Mat& dest) {
	vector<Mat> chs;
	split(img, chs);              // B, G, R kulon 1 csatornas kepekbe
	for (int i = 0; i < 3; ++i)
		equalizeHist(chs[i], chs[i]);  // a forras es a cel lehet azonos
	merge(chs, dest);             // vissza 3 csatornas kepbe
}

int main() {
	Mat img = imread(DIR + "orange1.jpg", IMREAD_COLOR);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat dest;
	kiegyenlitesCsatornankent(img, dest);

	Histo::showHisto(img, "eredeti", 1);        // 3 csatornas kepnel B, G, R hisztogram
	Histo::showHisto(dest, "kiegyenlitett", 1);
	imshow("eredeti kep", img);
	imshow("csatornankent kiegyenlitve", dest);
	waitKey();
	return 0;
}
