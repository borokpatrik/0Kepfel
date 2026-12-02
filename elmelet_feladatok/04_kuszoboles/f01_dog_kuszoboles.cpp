/*
 * Feladat: Olvasd be a dog.jpg kepet. Kuszobold a szurkeskalas kepet:
 *          - THRESH_BINARY eljarassal, pl. 100-as kuszobbel,
 *          - automatikus kuszobbel: THRESH_OTSU,
 *          - automatikus kuszobbel: THRESH_TRIANGLE,
 *          - hasonlito operatorral (<, >).
 *          Tavolitsd el a so jellegu zajokat (1 pixeles feher pontok fekete kornyezetben)
 *          egy kismeretu medianszurovel, es jelenitsd meg az eredmenyt.
 * Forras: ocv_gyak4_kuszoboles.pdf, "Olvassa be a dog.jpg kepet. Kuszobole..." dia
 *
 * Merve (Python): Otsu kuszob = 133, Triangle kuszob = 108 ezen a kepen.
 */
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Küszöbölés/";

// kuszobolest kovetoen kis medianszuro a so zaj ellen
void kuszobolesMedian(const Mat img, Mat& dest, double th, int tipus) {
	// threshold visszaadja a hasznalt kuszobot (OTSU / TRIANGLE eseten a kiszamoltat;
	// ilyenkor a megadott th erteket figyelmen kivul hagyja)
	double hasznalt = threshold(img, dest, th, 255, tipus);
	cout << "hasznalt kuszob: " << hasznalt << endl;
	// 3x3 median: az 1 pixeles feher pontokat eltunteti, de a kutya korvonalat alig rontja
	// (nagyobb ablaknal a kutya pofaja mar erosen erodalodik)
	medianBlur(dest, dest, 3);
}

int main() {
	Mat img = imread(DIR + "dog.jpg", IMREAD_GRAYSCALE);  // a threshold 1 csatornas kepet var
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat d1, d2, d3;
	// THRESH_BINARY: ertek > th -> 255, kulonben 0 (a kutya vilagos, ezert lesz feher)
	kuszobolesMedian(img, d1, 100, THRESH_BINARY);
	// Otsu: a ket osztaly (eloter/hatter) szorasosszeget minimalizalo kuszob, automatikus
	kuszobolesMedian(img, d2, 0, THRESH_BINARY | THRESH_OTSU);
	// Triangle: a hisztogram alakjabol szamolt kuszob, automatikus
	kuszobolesMedian(img, d3, 0, THRESH_BINARY | THRESH_TRIANGLE);

	// hasonlito operator: az eredmeny CV_8U maszk, ahol IGAZ -> 255, HAMIS -> 0
	Mat d4 = img > 100;
	medianBlur(d4, d4, 3);

	imshow("eredeti", img);
	imshow("BINARY 100", d1);
	imshow("OTSU", d2);
	imshow("TRIANGLE", d3);
	imshow("img > 100", d4);
	waitKey();
	return 0;
}
