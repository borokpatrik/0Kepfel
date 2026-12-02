/*
 * Feladat (Feladat1): Toltsd le a csillagkod.jpg kepet, olvasd be szurkeskalaban, es a
 *          top-hat muvelettel emeld ki az apro csillagokat a "kodbol"
 *          (morphologyEx, MORPH_TOPHAT, teglalap alaku, 5x5-os strukturaelem).
 * Forras: ocv_gyak5_morfologia.pdf, "Feladat1: Toltse le a csillagkod.jpg kepet" dia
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

// top-hat = eredeti - nyitas(eredeti)
void csillagKiemeles(const Mat img, Mat& dest) {
	// 5x5 teglalap: a nyitas az ennel kisebb vilagos foltokat (csillagokat) eltunteti,
	// a nagy, lassan valtozo kod megmarad -> a kulonbsegben csak a csillagok maradnak
	Mat se = getStructuringElement(MORPH_RECT, Size(5, 5));
	morphologyEx(img, dest, MORPH_TOPHAT, se);
}

int main() {
	Mat img = imread(DIR + "csillagkod.jpg", IMREAD_GRAYSCALE);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat dest;
	csillagKiemeles(img, dest);

	imshow("eredeti", img);
	imshow("top-hat (csillagok)", dest);
	waitKey();
	return 0;
}
