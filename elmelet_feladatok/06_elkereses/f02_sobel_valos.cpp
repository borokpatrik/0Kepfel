/*
 * Feladat: Tolts be egy kepet szurkearnyalatoskent. Sobel operatorral hatarozd meg az
 *          X es Y iranyu gradienst (CV_32F a gyokvonas miatt), szamitsd ki a gradiens
 *          nagysagat: G = sqrt(dx^2 + dy^2) (dx.mul(dx), cv::sqrt), konvertald bajtra
 *          (convertScaleAbs), es hatarozd meg az eleket kuszobolessel.
 * Forras: ocv_gyak_6_elkereses.pdf, "Sobel(src, dx, CV_32F, 1, 0); //CV_32F - gyokvonas miatt" dia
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

// pontos gradiens erosseg Sobel-lel
void sobelErosseg(const Mat img, Mat& dest) {
	Mat dx, dy, g;
	// CV_32F: a negyzetre emeles es a gyokvonas valos tipust igenyel (es a derivalt negativ is lehet)
	Sobel(img, dx, CV_32F, 1, 0);   // x szerinti derivalt -> fuggoleges elek
	Sobel(img, dy, CV_32F, 0, 1);   // y szerinti derivalt -> vizszintes elek
	cv::sqrt(dx.mul(dx) + dy.mul(dy), g);  // mul: pontonkenti (nem matrix-) szorzas
	convertScaleAbs(g, dest);              // vissza CV_8U-ba (255 feletti ertek vagva)
}

int main() {
	Mat img = imread(DIR + "go2.png", IMREAD_GRAYSCALE);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat grad, elek;
	sobelErosseg(img, grad);
	// kuszob: a Sobel simit is, de a gyenge (zaj) elek itt is megjelennek -> Otsu valaszt hatart
	threshold(grad, elek, 0, 255, THRESH_BINARY | THRESH_OTSU);

	imshow("Sobel gradiens erosseg", grad);
	imshow("elek", elek);
	waitKey();
	return 0;
}
