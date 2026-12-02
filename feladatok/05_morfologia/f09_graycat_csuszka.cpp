/*
 * Feladat: Olvasd be a graycat.jpg kepet. Keszits egy csuszkat a strukturaelem meretenek
 *          szabalyozasahoz. Alkalmazz r x r-es dilataciot es eroziot az eredeti kepre, es
 *          figyeld meg, mikent vilagosodik es sotetedik a kep.
 * Forras: ocv_gyak5_morfologia.pdf, "Olvassa be a graycat.jpg kepet" dia
 *
 * Szurkeskalas kepen a dilatacio = lokalis MAXIMUM (vilagosodik, a vilagos reszek hiznak),
 * az erozio = lokalis MINIMUM (sotetedik, a sotet reszek hiznak).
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

void dilatErod(const Mat img, Mat& dil, Mat& ero, int r) {
	Mat se = getStructuringElement(MORPH_RECT, Size(r, r));  // r x r-es teglalap
	dilate(img, dil, se);
	erode(img, ero, se);
}

int main() {
	Mat img = imread(DIR + "graycat.jpg", IMREAD_GRAYSCALE);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}
	imshow("eredeti", img);

	int r = 3;
	createTrackbar("r", "eredeti", &r, 30);

	Mat dil, ero;
	while (waitKey(30) != 'q') {
		dilatErod(img, dil, ero, max(r, 1));  // 0x0-s elem nem ertelmes -> legalabb 1
		imshow("dilatacio (vilagosodik)", dil);
		imshow("erozio (sotetedik)", ero);
	}
	return 0;
}
