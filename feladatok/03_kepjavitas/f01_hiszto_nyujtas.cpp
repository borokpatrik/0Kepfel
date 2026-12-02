/*
 * Feladat: Olvasd be a debrecen_deep.png kepet, es vegezz hisztogramnyujtast:
 *          dest = (img - ah) * 255 / (fh - ah), ahol ah a kepen elofordulo minimalis,
 *          fh a maximalis intenzitas (minMaxLoc).
 * Forras: ocv_gyak3_kepjavitas.pdf, "Toltse le es olvassa be... debrecen_deep.png" dia
 *
 * A histo.h / histo.cpp a tanar segedfuggvenyei (hisztogram rajzolas) -> add hozza a projekthez.
 * Merve: a debrecen_deep.png intenzitasai csak 124..138 kozott vannak -> latvanyos a nyujtas.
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

// linearis nyujtas: [ah, fh] -> [0, 255]
void hisztoNyujtas(const Mat img, Mat& dest) {
	double ah, fh;
	minMaxLoc(img, &ah, &fh);  // a kepen tenylegesen elofordulo min es max ertek
	// 255.0: valos osztas kell (egeszosztasnal 255/14 = 18 lenne); a CV_8U eredmenyt
	// az OpenCV kerekiti es [0, 255]-be vagja
	dest = (img - ah) * (255.0 / (fh - ah));
	cout << "ah = " << ah << ", fh = " << fh << endl;
}

int main() {
	Mat img = imread(DIR + "debrecen_deep.png", IMREAD_GRAYSCALE);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat dest;
	hisztoNyujtas(img, dest);

	Histo::showHisto(img, "eredeti hisztogram", 1);  // 1 ms varakozas, hogy tovabbfusson
	Histo::showHisto(dest, "nyujtott hisztogram", 1);
	imshow("eredeti", img);
	imshow("hisztogram nyujtas utan", dest);
	waitKey();
	return 0;
}
