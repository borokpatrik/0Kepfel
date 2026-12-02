/*
 * Feladat: Olvasd be Kuramat es az egyik hatterkepet szinesben. Keszits egy fuggvenyt,
 *          ami a tiszta fehertol eltero pontokat atmasolja egy masik kepre:
 *          void eloterMasolo(const cv::Mat fg, cv::Mat& bg); Teszteld.
 *          (Pixelenkenti eleres: img.at<Vec3b>(sor, oszlop)[csatorna], 0-kek, 1-zold, 2-piros)
 * Forras: ocv_gyak2_rgb_hsv_lab_2026.pdf, "Toltse le Kuramat es az egyik hatterkepet" dia
 */
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>  // resize

using namespace std;
using namespace cv;

// Kurama es a hatter a gyak1 kepei kozott van
// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Alapok/";

// a nem tiszta feher eloterpontok atmasolasa a hatterre
void eloterMasolo(const Mat fg, Mat& bg) {
	// a hatteret az eloter meretere hozzuk, igy az (i, j) indexek mindket kepen ervenyesek
	resize(bg, bg, fg.size());

	Vec3b feher(255, 255, 255);
	for (int i = 0; i < fg.rows; ++i) {          // sorok (y)
		for (int j = 0; j < fg.cols; ++j) {      // oszlopok (x)
			Vec3b c = fg.at<Vec3b>(i, j);        // 3 csatornas, 8 bites pixel -> Vec3b
			if (c != feher)                      // csak a TISZTA feher marad ki
				bg.at<Vec3b>(i, j) = c;
		}
	}
	// Megj.: a JPEG tomorites miatt a hatter nem mindenhol pontosan 255 -> feheres "szegely"
	// marad Kurama korul. Ezt javitja a kovetkezo feladat (245 alatti ertekek masolasa).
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
