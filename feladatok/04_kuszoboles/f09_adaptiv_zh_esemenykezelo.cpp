/*
 * Feladat: Az elozo (zh.jpg adaptiv kuszobolese csuszkaval) esemenykezelovel:
 *          void onChange_adthreshold(int pos, void* userdata) - a userdata a kepre mutat,
 *          a csuszka ("sugar") valtozasakor kuszobol es megjeleniti az eredmenyt.
 * Forras: ocv_gyak4_kuszoboles.pdf, "Esemenykezelo: onChange_adthreshold" dia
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

// a csuszka mozgatasakor hivodik; pos = a csuszka uj erteke, userdata = amit atadtunk (&img)
void onChange_adthreshold(int pos, void* userdata) {
	Mat src = *(Mat*)userdata;     // void* -> Mat* -> Mat (fejlec masolat, az adat kozos)
	Mat dest;
	int blokk = 2 * pos + 3;       // paratlan, >= 3
	adaptiveThreshold(src, dest, 255, ADAPTIVE_THRESH_MEAN_C, THRESH_BINARY_INV, blokk, 10);
	imshow("zh", dest);
}

int main() {
	Mat img = imread(DIR + "zh.jpg", IMREAD_GRAYSCALE);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	namedWindow("zh", WINDOW_NORMAL);
	int sugar = 20;
	// esemenykezelo + userdata: a kepet nem kell globalis valtozoba tenni
	createTrackbar("sugar", "zh", &sugar, 50, onChange_adthreshold, &img);
	onChange_adthreshold(sugar, &img);  // elso megjelenites (kulonben csak mozgataskor rajzolna)

	waitKey(0);  // itt nincs ciklus: az esemenykezelo frissit
	return 0;
}
