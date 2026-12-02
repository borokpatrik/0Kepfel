/*
 * Feladat: Toltsd be a madar.jpg kepet szinesben, bontsd szet a csatornakat, vegezz
 *          kuszobolest a B csatornan: a madar pontjai legyenek feherek, a tobbi fekete
 *          (a tonk egy resze a kepen maradhat). Az eredeti keprol masold a madarat egy
 *          uj fekete kepre (img.copyTo(C, maszk)), es jelenitsd meg az eredmenyt.
 * Forras: ocv_gyak4_kuszoboles.pdf, "Toltse be a madar.jpg kepet szinesben" dia
 *
 * Merve (Python): a kek madar a B csatornan vilagos (~190), a hatter sotetebb (~80),
 * az Otsu kuszob 148 -> THRESH_BINARY | THRESH_OTSU jol elvalasztja.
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
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Küszöbölés/";

void madarKivago(const Mat img, Mat& dest) {
	vector<Mat> chs;
	split(img, chs);  // chs[0] = B, chs[1] = G, chs[2] = R

	Mat mask;
	// a kek madar a B csatornan emelkedik ki leginkabb a barnas-szurke hatterbol;
	// BINARY: a vilagosabb (madar) pontok lesznek feherek; OTSU: automatikus kuszob
	threshold(chs[0], mask, 0, 255, THRESH_BINARY | THRESH_OTSU);

	dest = Mat::zeros(img.size(), img.type());  // uj fekete kep
	img.copyTo(dest, mask);                     // csak a maszk feher pontjai masolodnak
}

int main() {
	Mat img = imread(DIR + "madar.jpg", IMREAD_COLOR);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat dest;
	madarKivago(img, dest);

	imshow("eredeti", img);
	imshow("madar", dest);
	waitKey();
	return 0;
}
