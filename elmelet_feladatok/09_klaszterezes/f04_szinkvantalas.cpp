/*
 * Feladat: Szinkvantalas k-kozep klaszterezessel (Lab jellemzok, k = 5): a klaszterezesnel
 *          kerd le a kozeppontokat is (centers). A centers (k x 3, float, L a b) harom
 *          oszlopat vond ossze egy Vec3f oszlopba: centers.reshape(3, centers.rows), konvertald
 *          vissza BGR-be (cvtColor) es CV_8UC3-ra (convertTo, 255-os szorzo) -> paint.
 *          A labels-t formazd kepszeruve: labels.reshape(1, img.rows). Hozz letre az eredetivel
 *          azonos meretu es tipusu kepet, jard be, es minden pixel szine legyen a klaszterenek
 *          szine: dest.at<Vec3b>(i, j) = paint.at<Vec3b>(idx), ha idx a [0, paint.rows-1] tartomanyban van.
 * Forras: gyak9_klaszterezes_2025.pdf, "A klaszterezesnel kerjuk le a kozeppontokat is" es
 *         "A centers matrix a klaszterbe eso pixelek atlagos szinerteket tartalmazza" diak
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

void kvantal(const Mat img, Mat& dest, int k) {
	Mat imgf, lab;
	img.convertTo(imgf, CV_32FC3, 1.0 / 255.0);
	cvtColor(imgf, lab, COLOR_BGR2Lab);
	Mat data = lab.reshape(1, img.rows * img.cols);

	TermCriteria krit(TermCriteria::EPS | TermCriteria::MAX_ITER, 100, 0.001);
	Mat labels, centers;
	// centers: k sor x 3 oszlop (float), a klaszterbe eso pixelek atlagos L, a, b erteke
	kmeans(data, k, labels, krit, 3, KMEANS_RANDOM_CENTERS, centers);

	// k x 3 (1 csatorna) -> k x 1 (3 csatorna, Vec3f): igy a cvtColor "kepkent" kezeli
	centers = centers.reshape(3, centers.rows);
	Mat paintf, paint;
	cvtColor(centers, paintf, COLOR_Lab2BGR);     // a kozeppontok BGR szine ([0, 1] valos)
	paintf.convertTo(paint, CV_8UC3, 255.0);      // vissza 8 bitre -> paint: k x 1, Vec3b

	labels = labels.reshape(1, img.rows);         // (i, j) -> az (i, j) pixel cimkeje

	dest.create(img.size(), img.type());
	for (int i = 0; i < img.rows; ++i) {
		for (int j = 0; j < img.cols; ++j) {
			int idx = labels.at<int>(i, j);
			if (idx >= 0 && idx < paint.rows)     // ervenyes klaszterindex
				dest.at<Vec3b>(i, j) = paint.at<Vec3b>(idx);  // a klaszter atlagszine
		}
	}
}

int main() {
	Mat img = imread(DIR + "flower_field.jpg", IMREAD_COLOR);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat dest;
	kvantal(img, dest, 5);

	imshow("eredeti", img);
	imshow("5 szinre kvantalva", dest);
	waitKey();
	return 0;
}
