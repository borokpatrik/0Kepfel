/*
 * Feladat: (az elozo folytatasa) Invertald Kuramat (az osszes csatornat!) -> ez lesz a maszk.
 *          A kijelolest csusztasd lejjebb: y = bg.rows / 2 + 50. Masold a maszk
 *          segitsegevel Kuramat a hatterkepre, majd mentsd el az eredmenyt.
 * Forras: ocv_gyak1b_2026.pdf, "Invertad kuramat (az osszes csatornat!)" dia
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

// Kurama masolasa a hatterre feher hatter nelkul
void kuramaHatterre(const Mat kurama, Mat& bg) {
	// vizszintesen kozepen, fuggolegesen a kozepnel 50 pixellel lejjebb ("alljon a foldon")
	Rect r(bg.cols / 2 - kurama.cols / 2, bg.rows / 2 + 50, kurama.cols, kurama.rows);

	// mindharom csatorna invertalasa: a feher hatterbol fekete (0) lesz a maszkon
	Mat mask = Scalar(255, 255, 255) - kurama;

	// ahol a maszk 0 (feher hatter), ott a hatterkep marad
	kurama.copyTo(bg(r), mask);
}

int main() {
	Mat kurama = imread(DIR + "kurama.jpg");
	Mat bg = imread(DIR + "background.jpg");
	if (kurama.empty() || bg.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}
	resize(kurama, kurama, Size(200, 200));

	kuramaHatterre(kurama, bg);

	imwrite("eredmeny.png", bg);  // mentes a munkakonyvtarba
	imshow("eredmeny", bg);
	waitKey();
	return 0;
}
