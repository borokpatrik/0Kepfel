/*
 * Feladat: Olvasd be a szitakoto.jpg kepet. Kuszobolessel tavolitsd el a hatteret, majd
 *          morfologiai muveletekkel tuntesd el az erhalozat folton kivuli reszeit (a korvonal
 *          ne terjen el nagy mertekben az eredetitol). A szarnytot a koordinatak alapjan valaszd
 *          le a keprol (img(Rect(x, y, w, h))), es hatarozd meg a ket folt osszmeretet pixelben
 *          (countNonZero).
 * Forras: ocv_gyak5_morfologia.pdf, "Olvassa be a szitakoto.jpg kepet" dia
 *
 * Merve (Python):
 *  - hatter ~200, sotet folt ~30-40, a folt also, vilagosabb resze miatt 100 helyett 140-es kuszob
 *  - nyitas 11x11-es ellipszissel: az erhalo eltunik, a ket folt marad (+ a ket szarnyto x < 300-nal)
 *  - a foltok x >= ~590-tol kezdodnek -> Rect(400, 0, ...) levalasztja a szarnytoket
 *  - eredmeny: kb. 237 000 pixel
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

void foltMaszk(const Mat gray, Mat& dest) {
	Mat bin;
	// a szarny sotetebb a hatternel -> BINARY_INV, hogy a szarny legyen feher
	threshold(gray, bin, 140, 255, THRESH_BINARY_INV);
	// nyitas: a vekony (11 pixelnel keskenyebb) erek eltunnek, a nagy foltok alakja
	// (a kor alaku elem miatt) nagyjabol megmarad
	Mat se = getStructuringElement(MORPH_ELLIPSE, Size(11, 11));
	morphologyEx(bin, dest, MORPH_OPEN, se);
}

int main() {
	Mat img = imread(DIR + "szitakoto.jpg", IMREAD_GRAYSCALE);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat mask;
	foltMaszk(img, mask);

	// a szarnytovek a kep bal szelen vannak (x < 300) -> csak a jobb oldali reszt nezzuk
	int x = 400;
	Mat foltok = mask(Rect(x, 0, mask.cols - x, mask.rows));

	cout << "a ket folt osszmerete: " << countNonZero(foltok) << " pixel" << endl;

	namedWindow("maszk", WINDOW_NORMAL);
	imshow("maszk", mask);
	imshow("foltok (szarnyto nelkul)", foltok);
	waitKey();
	return 0;
}
