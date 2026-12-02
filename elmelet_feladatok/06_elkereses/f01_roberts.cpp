/*
 * Feladat: Toltsd be a go2.png kepet szurkeskalaban. Hozz letre ket azonos meretu
 *          CV_16S (short) kepet, es hatarozd meg (I az eredeti kep):
 *            G1(x, y) = I(x, y) - I(x+1, y+1)
 *            G2(x, y) = I(x+1, y) - I(x, y+1)
 *          A gradiens erosseg kozelitese: G = |G1| + |G2|. Konvertald bajtra
 *          (convertScaleAbs), jelenitsd meg, majd kuszobolj a hamis elek elnyomasara
 *          es jelenitsd meg az elkepet. (Roberts-operator)
 * Forras: ocv_gyak_6_elkereses.pdf, "Toltse be az go2.png kepet szurkeskalaban... CV_16S" dia
 *
 * Kuszob: 50 (tanari kod). Merve (Python): a G ertekek 90%-a 58 alatt van -> 50 korul
 * a racs vonalai es a korongok szelei megmaradnak, a sima feluletek zaja eltunik.
 */
#include <iostream>
#include <cmath>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Élkeresés/";

// Roberts gradiens erosseg (8 bites eredmeny)
void roberts(const Mat img, Mat& dest) {
	// CV_16S (short): a kulonbseg negativ is lehet (-255..255), ez uchar-ban nem ferne el
	Mat g1 = Mat::zeros(img.size(), CV_16S);
	Mat g2 = Mat::zeros(img.size(), CV_16S);

	// az utolso sort/oszlopot kihagyjuk, mert ott nincs (i+1, j+1) szomszed
	for (int i = 0; i < img.rows - 1; ++i) {
		for (int j = 0; j < img.cols - 1; ++j) {
			// at<uchar>(sor, oszlop) -> int-re konvertalodik, igy nincs tulcsordulas
			g1.at<short>(i, j) = img.at<uchar>(i, j) - img.at<uchar>(i + 1, j + 1);
			g2.at<short>(i, j) = img.at<uchar>(i, j + 1) - img.at<uchar>(i + 1, j);
		}
	}
	Mat g = abs(g1) + abs(g2);   // pontonkenti abszolut ertek osszege (meg mindig CV_16S)
	convertScaleAbs(g, dest);    // |ertek|, 255-re vagas, CV_8U -> megjelenitheto
}

int main() {
	Mat img = imread(DIR + "go2.png", IMREAD_GRAYSCALE);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat grad, elek;
	roberts(img, grad);
	// csak 2-2 pontra epit -> a zaj is eros gradienst ad; a kuszob ezeket nyomja el
	threshold(grad, elek, 50, 255, THRESH_BINARY);

	imshow("eredeti", img);
	imshow("Roberts gradiens erosseg", grad);
	imshow("elkep (kuszob 50)", elek);
	waitKey();
	return 0;
}
