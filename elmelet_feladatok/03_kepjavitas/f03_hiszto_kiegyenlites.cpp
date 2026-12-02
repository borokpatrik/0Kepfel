/*
 * Feladat: Alkalmazz hisztogramkiegyenlitest a debrecen_deep.png (vagy dark_img.jpg)
 *          kepre. Szurkeskalaban olvasd be a kepet, majd hajtsd vegre a transzformaciot
 *          (equalizeHist).
 * Forras: ocv_gyak3_kepjavitas.pdf, "Alkalmazzon hisztogramkiegyenlitest a debrecen_deep.png..." dia
 */
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include "histo.h"

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Képjavítás/";

int main() {
	// az equalizeHist csak 8 bites, 1 csatornas kepet fogad -> IMREAD_GRAYSCALE
	Mat img = imread(DIR + "debrecen_deep.png", IMREAD_GRAYSCALE);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat dest;
	// a kumulalt hisztogram alapjan ugy kepez le, hogy az ertekek kb. egyenletesen
	// oszoljanak el a [0, 255] tartomanyon (monoton, a sorrendet megorzi)
	equalizeHist(img, dest);

	Histo::showHisto(img, "eredeti hisztogram", 1);
	Histo::showHisto(dest, "kiegyenlitett hisztogram", 1);
	imshow("eredeti", img);
	imshow("kiegyenlitett", dest);
	waitKey();
	return 0;
}
