/*
 * Feladat: Olvasd be a retina.jpg kepet. Otsu es haromszog kuszobolessel is hatarozd meg
 *          az ertekes resz (a nem fekete resz) maszkjat. Adaptiv kuszobolessel hatarozd meg
 *          az erhalozat maszkjat (ADAPTIVE_THRESH_MEAN_C, THRESH_BINARY_INV, blokk 15, C = 5).
 *          Az ertekes resz maszkjat es az erhalo maszkjat "es"-eld ossze, jelenitsd meg.
 * Forras: ocv_gyak4_kuszoboles.pdf, "Olvassuk be a retina.jpg kepet" dia
 *
 * Merve (Python): Otsu kuszob = 43, Triangle kuszob = 4 (a fekete keret ~0, ezert mindketto
 * jol levalasztja a szemfeneket; a Triangle szorosabban kovet a peremet).
 * Az "es"-eles azert kell, mert az adaptiv kuszob a kep szelen (a fekete keret hataran)
 * hamis eleket ad - ezeket a szemfenek maszkja kivagja.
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

void erhalo(const Mat gray, Mat& dest) {
	Mat otsu, tri, erek;
	// ertekes resz: a kuszob FELETTI (nem fekete) pontok -> THRESH_BINARY
	threshold(gray, otsu, 0, 255, THRESH_BINARY | THRESH_OTSU);
	threshold(gray, tri, 0, 255, THRESH_BINARY | THRESH_TRIANGLE);
	imshow("ertekes resz - Otsu", otsu);
	imshow("ertekes resz - Triangle", tri);

	// erek: a kornyezetuknel sotetebbek -> BINARY_INV, hogy feherek legyenek
	adaptiveThreshold(gray, erek, 255, ADAPTIVE_THRESH_MEAN_C, THRESH_BINARY_INV, 15, 5);
	imshow("erhalo maszk", erek);

	// pontonkenti ES: csak a szemfeneken beluli erpontok maradnak
	bitwise_and(otsu, erek, dest);  // (ugyanez: dest = otsu & erek;)
}

int main() {
	Mat img = imread(DIR + "retina.jpg", IMREAD_GRAYSCALE);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	// a kep nagy (3504x2336) -> atmeretezheto ablakok
	namedWindow("ertekes resz - Otsu", WINDOW_NORMAL);
	namedWindow("ertekes resz - Triangle", WINDOW_NORMAL);
	namedWindow("erhalo maszk", WINDOW_NORMAL);
	namedWindow("eredmeny", WINDOW_NORMAL);

	Mat dest;
	erhalo(img, dest);

	imshow("eredmeny", dest);
	waitKey();
	return 0;
}
