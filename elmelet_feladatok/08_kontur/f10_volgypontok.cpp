/*
 * Feladat: Olvasd be az objektumok.png kepet szinesben, alakitsd szurkeskalassa, kerd le a
 *          kulso konturokat, es mindegyikre: alkalmazd a convexHull-t, de most returnPoints =
 *          false (vector<int> hull2), hivd meg a convexityDefects-et (vector<Vec4i> defects),
 *          jard be a defects vektort, es rajzold ki a volgypontokat (drawMarker).
 *          (d[2] csak index -> a rajzolando pont: contours[i][d[2]])
 * Forras: ocv_gyak8_kontur_2026.pdf, "convexityDefects... Olvassa be az objektumok.png kepet" dia
 */
#include <iostream>
#include <vector>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/geometry.hpp>  // OpenCV 5: convexHull, convexityDefects (OpenCV 4-nel torold)

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Kontúrok_kezelése/";

void volgypontok(Mat& img) {
	Mat gray;
	cvtColor(img, gray, COLOR_BGR2GRAY);
	vector<vector<Point>> contours;
	findContours(gray, contours, RETR_EXTERNAL, CHAIN_APPROX_NONE);

	for (int i = 0; i < (int)contours.size(); ++i) {
		drawContours(img, contours, i, Scalar(0, 0, 255), 1);

		vector<int> hull2;
		// returnPoints = false: a burokcsucsok konturbeli INDEXEIT kapjuk -> ez kell a convexityDefects-nek
		convexHull(contours[i], hull2, false, false);
		if (hull2.size() < 3)   // 3 pontnal kevesebbol nincs burok -> a convexityDefects hibat dobna
			continue;

		vector<Vec4i> defects;
		convexityDefects(contours[i], hull2, defects);
		for (Vec4i d : defects) {
			// d[0], d[1]: a szakasz kezdo/veg pontjanak indexe, d[2]: volgypont indexe,
			// d[3]: tavolsag a buroktol * 256
			Point p = contours[i][d[2]];
			drawMarker(img, p, Scalar(255, 0, 0), MARKER_CROSS, 10, 2);
		}
	}
}

int main() {
	Mat img = imread(DIR + "objektumok.png", IMREAD_COLOR);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	volgypontok(img);

	imshow("volgypontok", img);
	waitKey();
	return 0;
}
