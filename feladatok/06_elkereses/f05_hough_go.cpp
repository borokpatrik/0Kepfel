/*
 * Feladat: Olvasd be a go2.png-t szurkeskalaban, es vegezz kordetektalast a HoughCircles
 *          segitsegevel: felezd a felbontast (dp = 2), a minR es maxR a korong merete alapjan
 *          legyen beallitva, legalabb 50 kepponton menjen at a kor, a (Canny) kuszob kb. 80.
 *          Jard be a kapott kor vektort, a kozeppont vilagossagkodja alapjan hatarozd meg,
 *          mely korong melyik jatekose, es kulonbozo szinnel rajzold korbe a ket jatekos
 *          korongjait (circle).
 * Forras: ocv_gyak_6_elkereses.pdf, "Olvassuk be a go2.png-t szurkeskalaban. Vegezzen kordetektalast" dia
 *
 * Sugar: 22-26 px (tanari kod). Python-nal ellenorizve: 160 kor, 78 fekete (kozep < 50),
 * 82 feher (kozep > 150), koztes ertek nincs.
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
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Élkeresés/";

void korongKereso(const Mat gray, vector<Vec3f>& circles) {
	// parameterek: kep, eredmeny (x, y, r), modszer, dp (felbontas inverze),
	// minDist (korok kozeppontjai kozti min. tavolsag), param1 (Canny felso kuszob),
	// param2 (hany ponton menjen at legalabb), minR, maxR
	HoughCircles(gray, circles, HOUGH_GRADIENT, 2, 10, 80, 50, 22, 26);
}

void korongRajzolo(const Mat gray, const vector<Vec3f>& circles, Mat& canvas) {
	for (Vec3f c : circles) {
		Point kp(cvRound(c[0]), cvRound(c[1]));   // kozeppont (x, y)
		int r = cvRound(c[2]);                    // sugar
		uchar v = gray.at<uchar>(kp.y, kp.x);     // at(sor, oszlop) = at(y, x)!
		if (v < 50)                               // sotet kozep -> fekete jatekos
			circle(canvas, kp, r, Scalar(0, 0, 255), 2);
		else if (v > 150)                         // vilagos kozep -> feher jatekos
			circle(canvas, kp, r, Scalar(0, 255, 0), 2);
		else                                      // egyik sem -> valoszinuleg hamis kor
			circle(canvas, kp, r, Scalar(128, 128, 128), 2);
	}
}

int main() {
	Mat img = imread(DIR + "go2.png", IMREAD_COLOR);  // szines: erre rajzolunk
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}
	Mat gray;
	cvtColor(img, gray, COLOR_BGR2GRAY);  // a HoughCircles szurkeskalas kepet var

	vector<Vec3f> circles;
	korongKereso(gray, circles);
	cout << circles.size() << " korong" << endl;

	korongRajzolo(gray, circles, img);
	imshow("korongok (piros: fekete, zold: feher)", img);
	waitKey();
	return 0;
}
