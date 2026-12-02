/*
 * Feladat: Toltsd be a szita2.png vagy melyseg.png kepet szurkeskalaban es jelenitsd meg.
 *          Keszits egy "tool" ablakot ket csuszkaval (radius, sigma), es egy ciklusban
 *          ('q'-ra kilep) mosd el a kepet a kulonbozo szurokkel:
 *          blur, GaussianBlur, medianBlur (meret: 2*radius+3), valamint bilateralFilter
 *          (d = 5, sigmaColor = sigma*10, sigmaSpace = 2*radius+3). Jelenitsd meg a kepeket.
 *          Probald ki a masik kepre is. Melyik esetben melyiket valasztanad?
 * Forras: ocv_gyak3_kepjavitas.pdf, "Toltse le... szita2.png, melyseg.png. Keszitsen egy ablakot csuszkaval" dia
 *
 * Tapasztalat: a melysegkepnel / fekete-feher kepnel a median a jo valasztas (nem hoz be uj
 * erteket, a so-bors zajt eltunteti), a blur es a Gauss uj, koztes ertekeket general.
 * A bilateral az eleket jobban megorzi, de lassu.
 */
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Képjavítás/";

// a negy szuro egy adott radius / sigma parossal
void szurok(const Mat img, int radius, int sigma, Mat& blur_img, Mat& gauss_img, Mat& median_img, Mat& bilat_img) {
	int ksize = 2 * radius + 3;  // mindig paratlan es >= 3 (a median paratlan meretet var)

	blur(img, blur_img, Size(ksize, ksize));                         // egyszeru atlag
	GaussianBlur(img, gauss_img, Size(ksize, ksize), sigma, sigma);  // sulyozott atlag (sigma=0: meretbol szamolja)
	medianBlur(img, median_img, ksize);                              // median: nem hoz be uj erteket
	bilateralFilter(img, bilat_img, 5, sigma * 10, 2 * radius + 3);  // elmegorzo, lassu
}

int main() {
	// a masik kep kiprobalasahoz ird at: "melyseg.png"
	Mat img = imread(DIR + "szita2.png", IMREAD_GRAYSCALE);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}
	imshow("eredeti", img);

	string menu = "tool";
	namedWindow(menu, WINDOW_NORMAL);  // atmeretezheto ablak a csuszkaknak
	resizeWindow(menu, Size(500, 50));
	int radius = 1, sigma = 1;
	// a csuszka kozvetlenul a valtozot irja (&radius), igy a ciklusban mindig az aktualis ertek van
	createTrackbar("radius", menu, &radius, 25);
	createTrackbar("sigma", menu, &sigma, 25);

	Mat blur_img, gauss_img, median_img, bilat_img;
	while (waitKey(20) != 'q') {  // 20 ms-onkent frissit, 'q'-ra kilep
		szurok(img, radius, sigma, blur_img, gauss_img, median_img, bilat_img);
		imshow("blur (atlag)", blur_img);
		imshow("Gauss", gauss_img);
		imshow("median", median_img);
		imshow("bilateral", bilat_img);
	}
	return 0;
}
