/*
 * Feladat: Toltsd be az orange1.jpg-t. Keszits egy fuggvenyt, ami a narancsokat egy
 *          masik kepre masolja a HSV szinter alapjan (pixelenkenti bejarassal):
 *          void narancsmasoloHSV(const cv::Mat src, cv::Mat& dest);
 *          (CV_8UC3 HSV: H [0, 179], S, V [0, 255]; a narancs H kb. 0-30)
 * Forras: ocv_gyak2_rgb_hsv_lab_2026.pdf, "Toltse be az orange1.jpg-t... narancsmasoloHSV" dia
 */
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>  // cvtColor

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Pixelenkénti_elérés_színterek/";

void narancsmasoloHSV(const Mat src, Mat& dest) {
	Mat hsv;
	// a dontest a HSV kepen hozzuk, mert ott a szinezet (H) kulon csatornan van
	cvtColor(src, hsv, COLOR_BGR2HSV);

	dest = Mat::zeros(src.size(), src.type());  // fekete eredmenykep
	for (int i = 0; i < src.rows; ++i) {
		for (int j = 0; j < src.cols; ++j) {
			uchar h = hsv.at<Vec3b>(i, j)[0];  // [0]=H, [1]=S, [2]=V
			if (h < 30)                         // piros-narancs-sarga tartomany (OpenCV-ben H/2!)
				dest.at<Vec3b>(i, j) = src.at<Vec3b>(i, j);  // az EREDETI (BGR) kepbol masolunk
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
	narancsmasoloHSV(img, dest);

	imshow("eredeti", img);
	imshow("narancsok (HSV, pixelenkent)", dest);
	waitKey();
	return 0;
}
