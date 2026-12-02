/*
 * Feladat: Tolts be egy kepet szurkearnyalatoskent, alkalmazz ra Gauss szurest, jelenitsd
 *          meg a Laplacian fuggveny altal adott kepet (ddepth: CV_16S). Valosits meg egy
 *          nullaatmenet figyelo fuggvenyt (short): a kep erteke legyen 255, ha a Laplace
 *          eredmenye 0, vagy ket szomszedos pont elojele ellentetes; minden mas esetben 0.
 *          Megjeleniteshez konvertald bajtra (convertScaleAbs).
 * Forras: ocv_gyak_6_elkereses.pdf, "Toltse be egy kepet... Alkalmazzon ra Gauss szurest...
 *         Valositson meg egy nullaatmenet figyelo fuggvenyt" dia
 *
 * Megj. (Python-nal kiprobalva a go2.png-n): a dia szerinti valtozat a sima feluleteken is
 * rengeteg pontot jelol (ott a Laplace 0 vagy a zaj miatt elojelet valt, a pixelek ~41%-a).
 * Ezert van egy masodik valtozat is: csak akkor nullaatmenet, ha az elojelvaltas "eros"
 * (a ket ertek kulonbsege > kuszob, pl. 20) -> tiszta elkep (~8%).
 */
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Élkeresés/";

// a dia szerinti nullaatmenet: lap CV_16S, dest CV_8U
void nullaatmenet(const Mat lap, Mat& dest) {
	dest = Mat::zeros(lap.size(), CV_8U);
	for (int i = 0; i < lap.rows - 1; ++i) {
		for (int j = 0; j < lap.cols - 1; ++j) {
			short v = lap.at<short>(i, j);
			short jobb = lap.at<short>(i, j + 1);   // jobb oldali szomszed
			short also = lap.at<short>(i + 1, j);   // also szomszed
			// elojelvaltas: a ket ertek szorzata negativ (int-ben, hogy ne csorduljon tul)
			if (v == 0 || (int)v * jobb < 0 || (int)v * also < 0)
				dest.at<uchar>(i, j) = 255;
		}
	}
}

// javitott: csak az eros elojelvaltas szamit (a gyenge, zaj okozta valtasokat elhagyja)
void nullaatmenetKuszobbel(const Mat lap, Mat& dest, int kuszob) {
	dest = Mat::zeros(lap.size(), CV_8U);
	for (int i = 0; i < lap.rows - 1; ++i) {
		for (int j = 0; j < lap.cols - 1; ++j) {
			int v = lap.at<short>(i, j);
			int jobb = lap.at<short>(i, j + 1);
			int also = lap.at<short>(i + 1, j);
			if ((v * jobb < 0 && abs(v - jobb) > kuszob) || (v * also < 0 && abs(v - also) > kuszob))
				dest.at<uchar>(i, j) = 255;
		}
	}
}

int main() {
	Mat img = imread(DIR + "go2.png", IMREAD_GRAYSCALE);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat blurred, lap, lapViz;
	// a masodik derivalt nagyon zajerzekeny -> elotte Gauss simitas
	GaussianBlur(img, blurred, Size(5, 5), 1.5, 1.5);
	// CV_16S: a Laplace eredmenye elojeles (a nullaatmenethez kell az elojel!)
	Laplacian(blurred, lap, CV_16S, 3);
	convertScaleAbs(lap, lapViz);  // csak a megjeleniteshez: |ertek| -> CV_8U

	Mat zc1, zc2;
	nullaatmenet(lap, zc1);
	nullaatmenetKuszobbel(lap, zc2, 20);

	imshow("Laplace (abszolut ertek)", lapViz);
	imshow("nullaatmenet (dia szerint)", zc1);
	imshow("nullaatmenet (kuszobbel)", zc2);
	waitKey();
	return 0;
}
