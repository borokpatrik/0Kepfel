/*
 * Feladat: Olvasd be az objektumok.png kepet szinesben, alakitsd szurkeskalassa (valojaban
 *          fekete-feher kep lesz), kerd le az objektumok kulso konturjait, es mindegyikre:
 *          rajzold ki a konturt, alkalmazd a convexHull fuggvenyt (returnPoints = true),
 *          es rajzold ki a konvex burkot: polylines(img, hull, true, Scalar(0, 255, 0), 2).
 * Forras: ocv_gyak8_kontur_2026.pdf, "void convexHull(...) Olvassa be az objektumok.png kepet" dia
 */
#include <iostream>
#include <vector>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/geometry.hpp>  // OpenCV 5: convexHull itt van (OpenCV 4-nel torold)

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Kontúrok_kezelése/";

void konvexBurkok(Mat& img) {
	Mat gray;
	cvtColor(img, gray, COLOR_BGR2GRAY);
	vector<vector<Point>> contours;
	findContours(gray, contours, RETR_EXTERNAL, CHAIN_APPROX_NONE);

	for (int i = 0; i < (int)contours.size(); ++i) {
		drawContours(img, contours, i, Scalar(0, 0, 255), 2);
		vector<Point> hull;
		// clockwise = false, returnPoints = true -> a burok csucsainak KOORDINATAI (Point)
		convexHull(contours[i], hull, false, true);
		polylines(img, hull, true, Scalar(0, 255, 0), 2);
	}
}

int main() {
	Mat img = imread(DIR + "objektumok.png", IMREAD_COLOR);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	konvexBurkok(img);

	imshow("kontur (piros) es konvex burok (zold)", img);
	waitKey();
	return 0;
}
