/*
 * Feladat: Olvasd be a flower_field.jpg kepet, futtasd az elozo (BGR-es) kodot, majd alakitsd
 *          at ugy a programot, hogy a Lab szinteret hasznalja: a valos atalakitasnal alkalmazz
 *          1/255.0 szorzot ([0, 1] tartomany), es a mar valos tipusu kepre alkalmazd a cvtColor-t.
 * Forras: gyak9_klaszterezes_2025.pdf, "Olvassuk be a flower_field.jpg kepet. Futtassuk az elozo kodot" dia
 */
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Kontúrok_kezelése/";

void klaszterezLab(const Mat img, Mat& dest, int k) {
	Mat imgf, lab;
	img.convertTo(imgf, CV_32FC3, 1.0 / 255.0);  // valos, [0, 1] -> ezt varja a float Lab konverzio
	cvtColor(imgf, lab, COLOR_BGR2Lab);          // L: 0..100, a, b: kb. -127..127 (CV_32FC3)

	Mat data = lab.reshape(1, img.rows * img.cols);  // soronkent egy pixel: L, a, b

	TermCriteria krit(TermCriteria::EPS | TermCriteria::MAX_ITER, 100, 0.001);
	Mat labels;
	kmeans(data, k, labels, krit, 3, KMEANS_RANDOM_CENTERS);

	labels = labels.reshape(1, img.rows);
	labels.convertTo(dest, CV_8U, 255.0 / (k - 1));
}

int main() {
	Mat img = imread(DIR + "flower_field.jpg", IMREAD_COLOR);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat dest;
	klaszterezLab(img, dest, 2);

	imshow("eredeti", img);
	imshow("2 klaszter (Lab)", dest);
	waitKey();
	return 0;
}
