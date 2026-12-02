/*
 * Feladat3 (kitoltes ugyesebben): Mi tortenik, ha a sajt_keskeny_keret.png-t hasznaljuk
 *          (az elozo zarassal), es miert? Hogyan kezelhetjuk a helyzetet?
 * Forras: ocv_gyak5_morfologia.pdf, "Olvassa be sajt.png kepet... Feladat3" dia
 *
 * Valasz: a sajt kozel van a kep szelehez (~17-20 px). A nagy (81x81) dilatacio "kilog"
 * a kepbol, a kep szelen a keret is kitoltodik; az erozio a kepen kivuli reszt nem latja
 * (a hataron alapertelmezesben "elotternek" tekinti), ezert nem huzza vissza a szelet
 * -> Python-nal kiprobalva: a TELJES kep feher lesz.
 * Megoldas: a zaras elott fekete kerettel (copyMakeBorder, r pixel) kibovitjuk a kepet,
 * igy a dilatacio "kifer", majd a zaras utan levagjuk a keretet.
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

void sajtMaszk(const Mat gray, Mat& bin) {
	threshold(gray, bin, 250, 255, THRESH_BINARY_INV);
	medianBlur(bin, bin, 5);
}

// naiv zaras (a kep szelenel hibazik)
void lyukKitoltes(const Mat bin, Mat& dest, int r) {
	Mat se = getStructuringElement(MORPH_ELLIPSE, Size(2 * r + 1, 2 * r + 1));
	morphologyEx(bin, dest, MORPH_CLOSE, se);
}

// zaras kibovitett kepen: r pixeles fekete keret, zaras, keret levagasa
void lyukKitoltesKerettel(const Mat bin, Mat& dest, int r) {
	Mat tmp;
	copyMakeBorder(bin, tmp, r, r, r, r, BORDER_CONSTANT, Scalar(0));  // fekete keret
	Mat se = getStructuringElement(MORPH_ELLIPSE, Size(2 * r + 1, 2 * r + 1));
	morphologyEx(tmp, tmp, MORPH_CLOSE, se);
	// az eredeti meretu belso resz kivagasa; clone, hogy ne a nagy kepre mutasson
	dest = tmp(Rect(r, r, bin.cols, bin.rows)).clone();
}

int main() {
	Mat img = imread(DIR + "sajt_keskeny_keret.png", IMREAD_GRAYSCALE);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat bin, naiv, jo;
	sajtMaszk(img, bin);
	lyukKitoltes(bin, naiv, 40);
	lyukKitoltesKerettel(bin, jo, 40);

	imshow("maszk", bin);
	imshow("naiv zaras (hibas)", naiv);
	imshow("zaras kibovitett kepen", jo);
	waitKey();
	return 0;
}
