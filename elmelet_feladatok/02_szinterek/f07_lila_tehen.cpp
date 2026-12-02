/*
 * Feladat: Lila tehen -> szinezzuk vissza barnara! Konvertald a kepet HSV-be, jard be:
 *          ha egy pont lila, a H csatornan modositsd az erteket (a dia szerint 0-ra).
 *          Konvertald vissza BGR-be es jelenitsd meg. Probald ki a tipusos matrix
 *          (Mat_<Vec3b>) + "for each" valtozatot is.
 * Forras: ocv_gyak2_rgb_hsv_lab_2026.pdf, "Lila tehen? Ki hallott mar olyat!" dia
 *
 * Parameterek (Python-nal merve a milka.jpg-n): a tehen lila pontjai H ~ 125-160
 * (csucs: 136), S > 40 (a szurke/feher pontok kizarasara).
 * H = 0 pirosas lenne; H = 10 es V*0.6 mar barna hatast ad.
 */
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Pixelenkénti_elérés_színterek/";

// lila-e a HSV pixel
bool lila(const Vec3b p) {
	return p[0] >= 125 && p[0] <= 160 && p[1] > 40;  // H a lila tartomanyban, es eleg telitett
}

// 1. valtozat: at<Vec3b>(i, j) indexelessel
void tehenSzinezo(const Mat src, Mat& dest) {
	Mat hsv;
	cvtColor(src, hsv, COLOR_BGR2HSV);
	for (int i = 0; i < hsv.rows; ++i) {
		for (int j = 0; j < hsv.cols; ++j) {
			Vec3b& p = hsv.at<Vec3b>(i, j);  // referencia, hogy a kepbe irjunk vissza
			if (lila(p)) {
				p[0] = 10;                      // szinezet: narancsos-voros (a dia szerint 0 is jo)
				p[2] = saturate_cast<uchar>(p[2] * 0.6);  // sotetebb -> barna
			}
		}
	}
	cvtColor(hsv, dest, COLOR_HSV2BGR);  // vissza BGR-be a megjeleniteshez
}

// 2. valtozat: tipusos matrix + range-based for (nincs index, de itt nem is kell)
void tehenSzinezo2(const Mat src, Mat& dest) {
	Mat hsv;
	cvtColor(src, hsv, COLOR_BGR2HSV);
	Mat_<Vec3b> hs = hsv;          // fejlec-konverzio (az adat kozos), a tipus "be van egetve"
	for (auto& p : hs) {           // auto& -> a pixelt modositjuk, nem egy masolatot
		if (lila(p)) {
			p[0] = 10;
			p[2] = saturate_cast<uchar>(p[2] * 0.6);
		}
	}
	cvtColor(hs, dest, COLOR_HSV2BGR);
}

int main() {
	Mat img = imread(DIR + "milka.jpg", IMREAD_COLOR);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat dest1, dest2;
	tehenSzinezo(img, dest1);
	tehenSzinezo2(img, dest2);

	imshow("eredeti", img);
	imshow("barna tehen (at)", dest1);
	imshow("barna tehen (Mat_ + for each)", dest2);
	waitKey();
	return 0;
}
