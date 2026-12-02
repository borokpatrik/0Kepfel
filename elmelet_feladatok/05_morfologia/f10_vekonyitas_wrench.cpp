/*
 * Feladat: Irj morfologiai vazkijelolo (vekonyito) fuggvenyt a dia lepesei szerint:
 *          void thinning(const Mat img, Mat& skel)
 *            mask = az eredeti klonja; skel = fekete kep; se = 3x3 kereszt
 *            ciklus: eroded = erode(mask); tmp = dilate(eroded); tmp = mask - tmp;
 *                    skel = skel | tmp; eroded -> mask (copyTo, nem "mask = eroded"!);
 *                    ha a maszk ures, kilepes; megjelenites + par ms varakozas.
 *          Olvasd be a wrench.jpg kepet, kuszobold, szukseg eseten mediannal szurd,
 *          es hivd meg a vekonyitot.
 * Forras: ocv_gyak5_morfologia.pdf, "void thinning(const Mat img, Mat& skel)" es
 *         "Olvassa be a wrench.jpg kepet" diak
 *
 * Kuszob: 80, BINARY_INV (sotet villaskulcs vilagos hatteren) + 5x5 median (tanari megoldas).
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

void thinning(const Mat img, Mat& skel) {
	Mat mask = img.clone();                     // ezt fogyasztjuk el, az eredeti maradjon
	skel = Mat::zeros(img.size(), CV_8UC1);     // ide gyulnek a vazpontok
	Mat se = getStructuringElement(MORPH_CROSS, Size(3, 3));
	Mat eroded, tmp;

	while (true) {
		erode(mask, eroded, se);                // a) erozio
		dilate(eroded, tmp, se);                // b) visszadilatalas (= a maszk nyitasa)
		tmp = mask - tmp;                       // c) ami a nyitasnal elveszett: a vekony reszek
		skel = skel | tmp;                      // d) hozzaadjuk a vazhoz
		// e) "mask = eroded" csak a fejlecet masolna: a kovetkezo erode(mask, eroded)
		//    hivasnal a forras es a cel ugyanaz az adat lenne -> copyTo kell (mely masolat)
		eroded.copyTo(mask);
		if (countNonZero(mask) == 0)            // f) elfogyott a maszk -> kesz
			break;
		imshow("maszk", mask);                  // g) megjelenites
		imshow("vaz", skel);
		waitKey(5);                             // h) kis varakozas, hogy lassuk a folyamatot
	}
}

int main() {
	Mat img = imread(DIR + "wrench.jpg", IMREAD_GRAYSCALE);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat bin;
	threshold(img, bin, 80, 255, THRESH_BINARY_INV);  // a sotet kulcs lesz feher
	medianBlur(bin, bin, 5);                          // a szelek csipkessege rontana a vazat

	Mat skel;
	thinning(bin, skel);

	imshow("eredeti", img);
	imshow("vaz", skel);
	waitKey();
	return 0;
}
