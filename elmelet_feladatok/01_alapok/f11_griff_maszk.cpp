/*
 * Feladat: A griffes kep fekete-feher (de 3 csatornas). Keszits egy maszkot, ahol
 *          a griff feher, a tobbi pont fekete (invertalassal, mindharom csatornat!),
 *          majd masold ra a zaszlora a copyTo-val, a maszkot 2. parameterkent atadva.
 * Forras: ocv_gyak1b_2026.pdf, "A griffines kep fekete-feher (de 3 csatornas)" dia
 */
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Alapok/";

void zaszlo(Mat& dest) {
	dest.create(400, 600, CV_8UC3);
	dest.setTo(Scalar(0, 0, 255));
	dest(Rect(0, 0, dest.cols, dest.rows / 2)).setTo(Scalar(0, 255, 255));
}

// csak a griff (fekete) pontjait masolja a zaszlo kozepere
void cimerRaMaszkkal(const Mat cimer, Mat& flag) {
	Rect kozep(flag.cols / 2 - cimer.cols / 2, flag.rows / 2 - cimer.rows / 2, cimer.cols, cimer.rows);

	// invertalas mindharom csatornan: Scalar(255,255,255) - kep
	// (a "255 - kep" 3 csatornas kepnel csak az elso csatornat invertalna!)
	// -> a fekete griff feher lesz, a feher hatter fekete
	Mat mask = Scalar(255, 255, 255) - cimer;

	// copyTo(cel, maszk): csak ott masol, ahol a maszk nem 0 -> a hatter nem kerul at
	cimer.copyTo(flag(kozep), mask);
}

int main() {
	Mat griff = imread(DIR + "griff_black.png");
	if (griff.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}
	resize(griff, griff, Size(300, 300));

	Mat flag;
	zaszlo(flag);
	cimerRaMaszkkal(griff, flag);

	imshow("zaszlo cimerrel (maszk)", flag);
	waitKey();
	return 0;
}
