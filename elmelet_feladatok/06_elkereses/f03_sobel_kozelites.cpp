/*
 * Feladat: Tolts be egy kepet szurkearnyalatoskent. Sobel operatorral hatarozd meg az
 *          X es Y iranyu gradienst (CV_16S), kozelitsd a gradiens erosseget:
 *          G = |dx| + |dy|, konvertald bajtra (convertScaleAbs), es kuszobolj.
 * Forras: ocv_gyak_6_elkereses.pdf, "Sobel(src, dx, CV_16S, 1, 0)... G = |Gx| + |Gy|" dia
 */
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Élkeresés/";

// gyors kozelites: nincs negyzetre emeles es gyokvonas, eleg az egesz tipus
void sobelKozelites(const Mat img, Mat& dest) {
	Mat dx, dy;
	// CV_16S: a derivalt elojeles es a 255-ot is meghaladhatja (max. 4*255), CV_8U-ban elveszne
	Sobel(img, dx, CV_16S, 1, 0);
	Sobel(img, dy, CV_16S, 0, 1);
	Mat g = abs(dx) + abs(dy);
	convertScaleAbs(g, dest);
}

int main() {
	Mat img = imread(DIR + "go2.png", IMREAD_GRAYSCALE);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat grad, elek;
	sobelKozelites(img, grad);
	threshold(grad, elek, 0, 255, THRESH_BINARY | THRESH_OTSU);  // automatikus kuszob

	imshow("|dx| + |dy|", grad);
	imshow("elek", elek);
	waitKey();
	return 0;
}
