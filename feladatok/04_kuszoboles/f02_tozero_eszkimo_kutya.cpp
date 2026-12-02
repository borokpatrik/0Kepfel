/*
 * Feladat: Probald ki a THRESH_TOZERO-t az eszkimo kutyara! (Vagas: a kuszob alatti
 *          ertekek 0-k lesznek, a kuszob felettiek megmaradnak az eredeti erteken.)
 * Forras: ocv_gyak4_kuszoboles.pdf, "Feladat: Probaljuk ki a THRESH_TOZERO-t az eszkimo kutyara!" dia
 *
 * A dog.jpg ugyanaz az eszkimo kutya (a Morfologia mappaban levo American_Eskimo_Dog.jpg
 * ennek nagyobb felbontasu valtozata, azzal is mukodik).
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

// TOZERO: dest = src, ha src > th; kulonben 0
// (a maxErtek parameter itt nem szamit, csak a BINARY tipusoknal)
void vagas(const Mat img, Mat& dest, double th) {
	threshold(img, dest, th, 255, THRESH_TOZERO);
}

int main() {
	Mat img = imread(DIR + "dog.jpg", IMREAD_GRAYSCALE);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat dest;
	vagas(img, dest, 100);  // a sotet hatter eltunik, a kutya szurkearnyalatai megmaradnak

	imshow("eredeti", img);
	imshow("TOZERO 100", dest);
	waitKey();
	return 0;
}
