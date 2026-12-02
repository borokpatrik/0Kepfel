/*
 * Feladat: Olvass be egy kepet, keszits rola sekely masolatot (=), a setTo-val
 *          szinezd at a masolatot, jelenitsd meg mindket kepet.
 *          Olvasd be ujra a kepet, keszits mely masolatot (clone), szinezd at a
 *          masolatot, jelenitsd meg mindket kepet.
 * Forras: ocv_gyak1b_2026.pdf, a "Sekely masolat / Mely masolat" utani feladat dia
 */
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Alapok/";

int main() {
	Mat img = imread(DIR + "kurama.jpg");
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	// --- sekely masolat: csak a fejlec masolodik, az adatresz KOZOS ---
	Mat shallow = img;
	shallow.setTo(Scalar(255, 0, 0));  // kekre festjuk a masolatot...
	imshow("sekely: eredeti", img);    // ...es az eredeti is kek lett, mert ugyanaz a pixeltomb
	imshow("sekely: masolat", shallow);
	waitKey();

	// ujra beolvassuk, mert az elobb "elrontottuk" az eredetit
	img = imread(DIR + "kurama.jpg");
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	// --- mely masolat: uj adatresz foglalodik, a pixelek is atmasolodnak ---
	Mat deep = img.clone();            // (img.copyTo(deep) ugyanezt csinalja)
	deep.setTo(Scalar(255, 0, 0));
	imshow("mely: eredeti", img);      // az eredeti valtozatlan marad
	imshow("mely: masolat", deep);
	waitKey();
	return 0;
}
