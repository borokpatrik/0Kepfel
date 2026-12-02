/*
 * Feladat: Olvasd be a some_objects.png kepet szinesben, konvertald szurkeskalaba, vegezz
 *          3x3-as medianszurest, detektald a kulso konturokat. Keszits duplaciklust: a kulso (i)
 *          0-tol a vektor vegeig, a belso (j) 0-tol i-ig menjen. Hozz letre egy klont a szines
 *          keprol, rajzolj ra egy vonalat, mely osszekoti az i. es j. kontur 0. elemet (line),
 *          szamold ki a ket kontur kozti elterest (matchShapes, CONTOURS_MATCH_I2), jelenitsd
 *          meg putText-tel a contours[j][0] pontba irva, majd jelenitsd meg a kepet es varj
 *          billentyure (a cikluson belul).
 * Forras: ocv_gyak8_kontur_2026.pdf, "Olvasd be a some_objects.png kepet szinesben" dia
 */
#include <iostream>
#include <vector>
#include <string>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/geometry.hpp>  // OpenCV 5: matchShapes itt van (OpenCV 4-nel torold)

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Kontúrok_kezelése/";

void kulsoKonturok(const Mat img, vector<vector<Point>>& contours) {
	Mat gray;
	cvtColor(img, gray, COLOR_BGR2GRAY);
	medianBlur(gray, gray, 3);  // a szelek apro zajai kulon kis konturokat adnanak
	findContours(gray, contours, RETR_EXTERNAL, CHAIN_APPROX_NONE);
}

// egy kontur-par osszehasonlitasa: vonal a ket kontur 0. pontja kozott + az elteres szovege
void parHasonlitas(const Mat img, const vector<Point>& ci, const vector<Point>& cj, Mat& canvas) {
	canvas = img.clone();  // minden parhoz tiszta kep
	line(canvas, ci[0], cj[0], Scalar(0, 0, 255), 2);
	// Hu-momentum alapu elteres: 0 = azonos alak; forgatasra, meretezesre invarians
	double d = matchShapes(ci, cj, CONTOURS_MATCH_I2, 0.0);
	putText(canvas, to_string(d), cj[0], FONT_HERSHEY_PLAIN, 1.5, Scalar(0, 255, 0), 2);
}

int main() {
	Mat img = imread(DIR + "some_objects.png", IMREAD_COLOR);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	vector<vector<Point>> c;
	kulsoKonturok(img, c);

	for (int i = 0; i < (int)c.size(); ++i) {
		for (int j = 0; j < i; ++j) {  // j < i: minden part egyszer, onmagaval nem hasonlitjuk
			Mat canvas;
			parHasonlitas(img, c[i], c[j], canvas);
			imshow("hasonlitas", canvas);
			if (waitKey() == 'q')  // billentyure tovabb, 'q'-ra kilep
				return 0;
		}
	}
	return 0;
}
