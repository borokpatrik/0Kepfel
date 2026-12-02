/*
 * Feladat (Feladat2): Egy csuszka hozzaadasaval ellenorizd, hogy milyen hatassal van
 *          a kernelmeret novelese a megjeleno lokalis maximumokra (top-hat, csillagkod.jpg).
 * Forras: ocv_gyak5_morfologia.pdf, "Feladat2: Egy csuszka hozzaadasaval..." dia
 *
 * Megfigyeles: nagyobb kernelnel egyre nagyobb vilagos foltok "ferenek ki" a nyitasbol,
 * ezert egyre nagyobb objektumok (a kod fenyesebb reszei is) jelennek meg az eredmenyen.
 */
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Morfológia/";

void topHat(const Mat img, Mat& dest, int meret) {
	Mat se = getStructuringElement(MORPH_RECT, Size(meret, meret));
	morphologyEx(img, dest, MORPH_TOPHAT, se);
}

int main() {
	Mat img = imread(DIR + "csillagkod.jpg", IMREAD_GRAYSCALE);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}
	imshow("eredeti", img);

	namedWindow("top-hat");
	int r = 2;                                  // 2*2+1 = 5 -> az 1. feladat beallitasa
	createTrackbar("sugar", "top-hat", &r, 30);

	Mat dest;
	while (waitKey(30) != 'q') {
		topHat(img, dest, 2 * r + 1);           // paratlan meret, hogy legyen kozeppont
		imshow("top-hat", dest);
	}
	return 0;
}
