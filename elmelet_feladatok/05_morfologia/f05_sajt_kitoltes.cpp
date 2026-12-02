/*
 * Feladat2 (kitoltes): Tavolitsd el a sajt lyukait morfologiai muveletek segitsegevel.
 *          Amennyire lehet, orizd meg az eredeti korvonalat.
 * Forras: ocv_gyak5_morfologia.pdf, "Olvassa be sajt.png kepet... Feladat2" dia
 *
 * Megoldas: zaras (dilatacio, majd erozio) a legnagyobb lyuknal nagyobb, kor alaku
 * strukturaelemmel. Python-nal ellenorizve: r = 40 (81x81-es ellipszis) mellett nem marad lyuk.
 * A kor alak miatt a korvonal (sarkok) is jobban megmarad, mint teglalappal.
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

// lyukak kitoltese zarassal
void lyukKitoltes(const Mat bin, Mat& dest, int r) {
	Mat se = getStructuringElement(MORPH_ELLIPSE, Size(2 * r + 1, 2 * r + 1));
	// zaras: a dilatacio betomi a lyukakat, az erozio visszaallitja a kulso korvonalat
	morphologyEx(bin, dest, MORPH_CLOSE, se);
}

int main() {
	Mat img = imread(DIR + "sajt.png", IMREAD_GRAYSCALE);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat bin, dest;
	sajtMaszk(img, bin);
	lyukKitoltes(bin, dest, 40);

	imshow("maszk", bin);
	imshow("lyukak nelkul (zaras)", dest);
	waitKey();
	return 0;
}
