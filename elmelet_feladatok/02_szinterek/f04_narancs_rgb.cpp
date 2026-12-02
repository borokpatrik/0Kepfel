/*
 * Feladat: Olvasd be az orange1.jpg kepet. Keszits egy fuggvenyt, ami a narancsokat
 *          egy masik kepre masolja (RGB ertekek alapjan, pixelenkent):
 *          void narancsmasolo(const cv::Mat src, cv::Mat& dest);
 * Forras: ocv_gyak2_rgb_hsv_lab_2026.pdf, "Olvassa be az orange1.jpg kepet... narancsmasolo" dia
 */
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Pixelenkénti_elérés_színterek/";

// a "narancs szinu" (pirosban dominans) pontok masolasa fekete kepre
void narancsmasolo(const Mat src, Mat& dest) {
	// fekete kep az eredetivel azonos meretben es tipusban
	dest.create(src.size(), src.type());
	dest.setTo(0);

	for (int i = 0; i < src.rows; ++i) {
		for (int j = 0; j < src.cols; ++j) {
			Vec3b c = src.at<Vec3b>(i, j);  // c[0]=B, c[1]=G, c[2]=R
			// a narancs: a piros komponens a legerosebb (R > G es R > B)
			// RGB-ben nehez szinre szurni, mert a szin es a vilagossag keveredik -> ld. HSV
			if (c[2] > c[1] && c[2] > c[0])
				dest.at<Vec3b>(i, j) = c;
		}
	}
}

int main() {
	Mat img = imread(DIR + "orange1.jpg", IMREAD_COLOR);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat dest;
	narancsmasolo(img, dest);

	imshow("eredeti", img);
	imshow("narancsok (RGB)", dest);
	waitKey();
	return 0;
}
