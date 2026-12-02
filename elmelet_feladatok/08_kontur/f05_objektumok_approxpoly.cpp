/*
 * Feladat: Folytasd az elozo feladatot: CHAIN_APPROX_SIMPLE helyett alkalmazz poligon
 *          approximaciot. A konturok bejarasakor hozz letre egy vektort a kozelito poligon
 *          csucsainak, kozelitsd a konturt (approxPolyDP), rajzold ki a poligont (polylines),
 *          es a kontur merete helyett a poligon meretet (csucsszamat) jelenitsd meg.
 * Forras: ocv_gyak8_kontur_2026.pdf, "Folytassuk az elozo feladatot... poligon approximaciot" dia
 *
 * eps = 5 pixel (tanari kod): a poligon oldalai legfeljebb ennyire terhetnek el a konturtol.
 */
#include <iostream>
#include <vector>
#include <string>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/geometry.hpp>  // OpenCV 5: approxPolyDP itt van (OpenCV 4-nel torold)

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Kontúrok_kezelése/";

void poligonKozelites(const Mat img, Mat& dest, double eps) {
	Mat gray;
	cvtColor(img, gray, COLOR_BGR2GRAY);
	vector<vector<Point>> contours;
	findContours(gray, contours, RETR_EXTERNAL, CHAIN_APPROX_NONE);

	dest = img.clone();
	for (const vector<Point>& c : contours) {
		vector<Point> poly;                          // a kozelito poligon csucsai
		approxPolyDP(c, poly, eps, true);            // true: zart gorbe
		polylines(dest, poly, true, Scalar(255, 0, 0), 2);
		// a csucsszam alakfelismeresre is jo: 3 - haromszog, 4 - negyszog, sok - kor/gorbe
		putText(dest, to_string(poly.size()), c[0], FONT_HERSHEY_PLAIN, 1.0, Scalar(0, 255, 0));
	}
}

int main() {
	Mat img = imread(DIR + "objektumok.png", IMREAD_COLOR);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat dest;
	poligonKozelites(img, dest, 5.0);

	imshow("poligon kozelites", dest);
	waitKey();
	return 0;
}
