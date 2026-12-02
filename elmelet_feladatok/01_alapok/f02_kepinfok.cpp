/*
 * Feladat: Olvass be egy kepet valtozatlan formaban (IMREAD_UNCHANGED).
 *          Ird ki a sorainak es oszlopainak szamat, kerd le a tipusat, es ird ki,
 *          hogy 8 bites szurkeskalas, 24 bites (3x8 bit) RGB, vagy egyeb kep-e.
 * Forras: ocv_gyak1b_2026.pdf, "Tolts le egy kepet a netrol..." dia
 */
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Alapok/";  // ird at, ha mashol vannak a kepek

// a kep tipusanak szoveges leirasa
string tipusLeiras(const Mat img) {
	int t = img.type();  // a melyseg es a csatornaszam egy szamba kodolva (CV_8UC1, CV_8UC3, ...)
	if (t == CV_8UC1)
		return "8-bites szurkeskalas kep";
	if (t == CV_8UC3)
		return "24-bites (3x8 bit) RGB kep";
	return "egyeb (pl. alfa csatornas CV_8UC4, vagy 16 bites kep)";
}

int main() {
	// IMREAD_UNCHANGED: nem alakit at semmit -> pl. egy PNG alfa csatornaja is megmarad
	Mat img = imread(DIR + "griff_black.png", IMREAD_UNCHANGED);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	cout << "sorok szama (magassag): " << img.rows << endl;
	cout << "oszlopok szama (szelesseg): " << img.cols << endl;
	cout << "csatornak szama: " << img.channels() << endl;
	cout << "tipus: " << tipusLeiras(img) << endl;

	imshow("kep", img);
	waitKey();
	return 0;
}
