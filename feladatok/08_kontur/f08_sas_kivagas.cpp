/*
 * Feladat: Folytasd a sas.avi feldolgozasat: minden kepkockarol vagd ki a sast es mentsd el
 *          uj kepkent. Az eg maszkjanak meghatarozasa utan: invertald a maszkot (eg -> sas),
 *          dilatald (MORPH_ELLIPSE, legalabb 9x9 -> kis keret a sas korul), keresd meg a kulso
 *          konturokat (RETR_EXTERNAL, CHAIN_APPROX_SIMPLE), jard be oket: ha a terulet nagyobb
 *          1000 pixelnel, hatarozd meg a befoglalo teglalapot (boundingRect), vagd ki a keprol
 *          es mentsd el (imwrite).
 * Forras: ocv_gyak8_kontur_2026.pdf, "Folytassuk a sas.avi video feldolgozasat" dia
 */
#include <iostream>
#include <vector>
#include <string>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/videoio.hpp>   // VideoCapture
#include <opencv2/geometry.hpp>  // OpenCV 5: contourArea, boundingRect (OpenCV 4-nel torold)

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
// A VideoCapture (FFmpeg) Windows alatt UTF-8 utvonalat var: ha az ekezetes mappa miatt nem nyilik
// meg a video, masold a sas.avi-t ekezet nelkuli mappaba, es ird at a DIR-t.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Küszöbölés/";  // a sas.avi itt van

// a sas(ok) befoglalo teglalapjai egy kepkockan
void sasKereso(const Mat img, vector<Rect>& rects) {
	Mat gray, mask;
	cvtColor(img, gray, COLOR_BGR2GRAY);
	inRange(gray, 100, 155, mask);  // eg maszk (ld. kuszobolos gyakorlat)
	medianBlur(mask, mask, 5);
	mask = 255 - mask;              // invertalas: most a sas (es minden nem-eg) feher
	// dilatacio: a sas maszkja kitagul -> a kivagott kepen nem vagjuk le a szarnyveget
	dilate(mask, mask, getStructuringElement(MORPH_ELLIPSE, Size(11, 11)));

	vector<vector<Point>> contours;
	findContours(mask, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

	rects.clear();
	for (const vector<Point>& c : contours)
		if (contourArea(c) > 1000)            // a kis zajfoltokat kihagyjuk
			rects.push_back(boundingRect(c)); // a konturt befoglalo, tengelyekkel parhuzamos teglalap
}

int main() {
	VideoCapture cap(DIR + "sas.avi");
	if (!cap.isOpened()) {
		cout << "A video nem nyithato meg!" << endl;
		return -1;
	}

	Mat img;
	int frame = 0;
	while (true) {
		cap >> img;
		if (img.empty())
			break;

		vector<Rect> rects;
		sasKereso(img, rects);
		for (int k = 0; k < (int)rects.size(); ++k) {
			Mat sas = img(rects[k]);  // ROI: a teglalap altal kijelolt kepresz
			imwrite("sas_" + to_string(frame) + "_" + to_string(k) + ".png", sas);
			imshow("sas", sas);
		}
		imshow("video", img);
		++frame;
		if (waitKey(33) == 'q')
			break;
	}
	return 0;
}
