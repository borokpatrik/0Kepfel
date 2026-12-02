/*
 * Feladat: Olvasd be a leaves.jpg kepet szinesben, konvertald szurkeskalaba (a szineset orizd
 *          meg), kuszobold, nyerd ki a kulso konturokat. Jard be a kontur vektort:
 *          - keresd meg a befoglalo teglalapot (r), vagd ki a szines keprol az objektumot (small),
 *          - hozz letre egy csatornas fekete kepet (small_mask) a small meretevel,
 *          - rajzold ra a konturt kitoltve (cv::FILLED), eltolassal: -r.x, -r.y,
 *          - invertald a kis maszkot, a kis szines kepen allitsd 0-ra a felesleges pontokat,
 *          - mentsd le a kis szines kepet egyedi neven.
 * Forras: ocv_gyak9_kontur_partII_2026.pdf, "Olvassa be leaves.jpg kepet szinesben" dia
 *
 * Merve (Python): 230-as kuszob (INV) -> 28 kontur, ebbol 25 nagyobb 200 pixelnel.
 */
#include <iostream>
#include <vector>
#include <string>
#include <climits>  // INT_MAX
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/geometry.hpp>  // OpenCV 5: boundingRect, contourArea (OpenCV 4-nel torold)

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Kontúrok_kezelése/";

int maszkoltKivagas(const Mat img) {
	Mat gray, bin;
	cvtColor(img, gray, COLOR_BGR2GRAY);
	threshold(gray, bin, 230, 255, THRESH_BINARY_INV);

	vector<vector<Point>> c;
	findContours(bin, c, RETR_EXTERNAL, CHAIN_APPROX_NONE);

	int db = 0;
	for (int i = 0; i < (int)c.size(); ++i) {
		if (contourArea(c[i]) < 200)  // zajfoltok kihagyasa
			continue;
		Rect r = boundingRect(c[i]);
		// clone: a nullazas ne az eredeti kepet rontsa el (a ROI csak "ablak" lenne ra)
		Mat small = img(r).clone();

		Mat small_mask = Mat::zeros(small.size(), CV_8UC1);
		// az i. kontur kitoltve; offset (-r.x, -r.y): a nagy kep koordinatait a kis kepre tolja
		drawContours(small_mask, c, i, Scalar(255), FILLED, LINE_8, noArray(), INT_MAX, Point(-r.x, -r.y));

		small.setTo(0, 255 - small_mask);  // invertalt maszk: a konturon KIVULI pontok nullazasa
		imwrite("level_" + to_string(db) + ".png", small);
		imshow("level_" + to_string(db), small);
		++db;
	}
	return db;
}

int main() {
	Mat img = imread(DIR + "leaves.jpg", IMREAD_COLOR);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	cout << maszkoltKivagas(img) << " level mentve" << endl;
	waitKey();
	return 0;
}
