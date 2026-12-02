/*
 * Feladat: Alakitsd at a korabbi sajtkorvonal-kinyero programot ugy, hogy a belso konturokat
 *          (lyukakat) is rajzolja ki: olvasd be szinesben, konvertald szurkeskalassa, kuszobold,
 *          a findContours-szal nyerd ki az osszes korvonalat listakent (RETR_LIST), rajzold ki
 *          a szines kepre es jelenitsd meg.
 * Forras: ocv_gyak8_kontur_2026.pdf, "Alakitsd at a korabbi sajtkorvonal kinyero programot" dia
 */
#include <iostream>
#include <vector>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Kontúrok_kezelése/";

void osszesKontur(const Mat img, vector<vector<Point>>& contours) {
	Mat gray, bin;
	cvtColor(img, gray, COLOR_BGR2GRAY);
	threshold(gray, bin, 250, 255, THRESH_BINARY_INV);
	medianBlur(bin, bin, 5);  // zajpontok nelkul csak a sajt es a valodi lyukak maradnak
	// RETR_LIST: minden kontur (kulso es lyuk is), hierarchia nelkul
	findContours(bin, contours, RETR_LIST, CHAIN_APPROX_NONE);
}

int main() {
	Mat img = imread(DIR + "sajt.png", IMREAD_COLOR);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	vector<vector<Point>> contours;
	osszesKontur(img, contours);
	cout << contours.size() << " kontur (sajt + lyukak)" << endl;

	drawContours(img, contours, -1, Scalar(0, 0, 255), 2);
	imshow("sajt es lyukai", img);
	waitKey();
	return 0;
}
