/*
 * Feladat: Toltsd be a sandpaper4.webp kepet. A kordetektalas elott vegezz Gauss szurest.
 *          A kulonbozo meretu korokre kulon vegezd el a detektalast (Canny kuszob 80, dp 2,
 *          minDist 20; a sugar es a pontszam koronkent kulon allitando):
 *            nagy: 500-510 / 100,  kozepso: 40-45 / 30,  kozepes: 24-25 / 30,  kis: 5-10 / 10.
 *          A kis koroknel sok a hamis talalat, ezert szures maszkkal:
 *            - kuszobold a kepet invertalva, vegezz medianszurest (maszk),
 *            - dilatald, majd erodald a maszkot a kis korok eltuntetesehez (maszk2; 15x15 ELLIPSE),
 *            - helyes kor, ha a kozeppontja a maszkon fekete, a maszk2-n viszont feher.
 * Forras: ocv_gyak_6_elkereses.pdf, "Toltsuk be a sandpaper4.webp kepet" dia
 *
 * Merve (Python, 1200x1120-as kep, terulet alapjan): korong r ~ 497, kozepso lyuk r ~ 39,
 * kozepes lyukak r ~ 21, kis lyukak r ~ 4 (!). Ezert a dia ertekeitol eltero sugarak:
 *   - kozepes: 19-23 (a 24-25 csak 7-et talal a 8-bol, a 19-23 mind a 8-at),
 *   - kis: 3-6 (az 5-10 sav nem illik a ~4 px sugaru lyukakra).
 * A nagy (500-510) es a kozepso (40-45) a dia szerint is jo.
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

// egy meretosztaly detektalasa; Canny 80, dp 2, minDist 20 mindegyiknel
void korok(const Mat blurred, vector<Vec3f>& c, int minR, int maxR, int pontszam) {
	HoughCircles(blurred, c, HOUGH_GRADIENT, 2, 20, 80, pontszam, minR, maxR);
}

void rajzol(Mat& canvas, const vector<Vec3f>& c, Scalar szin) {
	for (Vec3f k : c)
		circle(canvas, Point(cvRound(k[0]), cvRound(k[1])), cvRound(k[2]), szin, 2);
}

// csak azok a kis korok maradnak, amelyek kozepe valodi kis lyukba esik
void kisKorSzures(const Mat gray, const vector<Vec3f>& in, vector<Vec3f>& out) {
	Mat mask, mask2;
	// a lyukak (feherek) feketek lesznek, a csiszolopapir feher: BINARY_INV + Otsu
	threshold(gray, mask, 0, 255, THRESH_BINARY_INV | THRESH_OTSU);
	medianBlur(mask, mask, 5);
	// zaras (dilatacio + erozio): a 15x15-nel kisebb lyukak betomodnek a maszk2-n
	Mat se = getStructuringElement(MORPH_ELLIPSE, Size(15, 15));
	dilate(mask, mask2, se);
	erode(mask2, mask2, se);

	out.clear();
	for (Vec3f k : in) {
		int x = cvRound(k[0]), y = cvRound(k[1]);
		// maszkon fekete (lyuk), maszk2-n feher (KIS lyuk volt) -> valodi kis kor
		if (mask.at<uchar>(y, x) == 0 && mask2.at<uchar>(y, x) == 255)
			out.push_back(k);
	}
}

int main() {
	Mat img = imread(DIR + "sandpaper4.webp", IMREAD_COLOR);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}
	Mat gray, blurred;
	cvtColor(img, gray, COLOR_BGR2GRAY);
	GaussianBlur(gray, blurred, Size(5, 5), 1.5);  // a papir szemcsezete ne adjon hamis eleket

	vector<Vec3f> nagy, kozepso, kozepes, kisNyers, kis;
	korok(blurred, nagy, 500, 510, 100);
	korok(blurred, kozepso, 40, 45, 30);
	korok(blurred, kozepes, 19, 23, 30);
	korok(blurred, kisNyers, 3, 6, 10);
	kisKorSzures(gray, kisNyers, kis);

	cout << "nagy: " << nagy.size() << ", kozepso: " << kozepso.size() << ", kozepes: "
		<< kozepes.size() << ", kis: " << kis.size() << " (szures elott " << kisNyers.size() << ")" << endl;

	rajzol(img, nagy, Scalar(255, 0, 0));
	rajzol(img, kozepso, Scalar(0, 0, 255));
	rajzol(img, kozepes, Scalar(0, 255, 0));
	rajzol(img, kis, Scalar(0, 0, 0));

	namedWindow("korok", WINDOW_NORMAL);
	imshow("korok", img);
	waitKey();
	return 0;
}
