/*
 * Feladat: Keszits egy fuggvenyt, ami azon pontokat masolja at (Kuramarol a hatterre),
 *          melyek erteke a B vagy G csatornan 245 alatt van.
 *          void eloterMasolo(const cv::Mat fg, cv::Mat& bg); Teszteld.
 * Forras: ocv_gyak2_rgb_hsv_lab_2026.pdf, "Keszitsen egy fuggvenyt, ami azon pontokat masolja at,
 *         melyek erteke a B vagy G csatornan 245 alatt van" dia
 */
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>  // resize

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Alapok/";

// csak azokat a pontokat masolja, amelyek "elegge nem feherek"
void eloterMasolo(const Mat fg, Mat& bg) {
	resize(bg, bg, fg.size());  // azonos meret -> azonos indexeles

	for (int i = 0; i < fg.rows; ++i) {
		for (int j = 0; j < fg.cols; ++j) {
			Vec3b c = fg.at<Vec3b>(i, j);
			// [0] = B, [1] = G. A tureshatar (245) miatt a JPEG-zajos, majdnem feher
			// hatterpontok sem masolodnak at -> nincs feher szegely
			if (c[0] < 245 || c[1] < 245)
				bg.at<Vec3b>(i, j) = c;
		}
	}
}

int main() {
	Mat fg = imread(DIR + "kurama.jpg", IMREAD_COLOR);
	Mat bg = imread(DIR + "background.jpg", IMREAD_COLOR);
	if (fg.empty() || bg.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	eloterMasolo(fg, bg);

	imshow("eredmeny", bg);
	waitKey();
	return 0;
}
