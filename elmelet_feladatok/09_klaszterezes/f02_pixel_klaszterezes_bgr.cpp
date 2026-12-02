/*
 * Feladat: Kep szegmentalasa a pixelek klaszterezesevel (egy pixel jellemzoi: B, G, R).
 *          Olvass be egy kepet szinesben, konvertald CV_32FC3 tipusuva (a kmeans tavolsagot
 *          szamol -> float kell), alakitsd a mintak jellemzomatrixava
 *          (data = img.reshape(1, img.rows*img.cols): soronkent egy pixel, 3 oszlop).
 *          Kriterium: EPS|MAX_ITER, 100, 0.001; kmeans(data, 2, labels, krit, 3,
 *          KMEANS_RANDOM_CENTERS). A labels-t formazd vissza kepszeruve, es konvertald CV_8U-ra
 *          255/(k-1)-es szorzoval a megjeleniteshez.
 * Forras: gyak9_klaszterezes_2025.pdf, "Egy pixel jellemzoje a pixel B, G es R erteke lesz" diak
 */
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

using namespace std;
using namespace cv;

// a klaszterezos diak kepei a Konturok mappaban vannak
// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Kontúrok_kezelése/";

// k klaszteres szegmentalas BGR jellemzokkel; dest: CV_8U cimkekep
void klaszterezBGR(const Mat img, Mat& dest, int k) {
	Mat imgf;
	img.convertTo(imgf, CV_32FC3);  // a kmeans CV_32F adatot var

	// reshape(csatornak, sorok): 1 csatornas, rows*cols soros -> 3 oszlop (B, G, R)
	// (a convertTo folytonos matrixot ad, ezert a reshape mukodik)
	Mat data = imgf.reshape(1, img.rows * img.cols);

	TermCriteria krit(TermCriteria::EPS | TermCriteria::MAX_ITER, 100, 0.001);
	Mat labels;  // CV_32S, rows*cols x 1: a data i. soranak (pixelenek) klasztere
	kmeans(data, k, labels, krit, 3, KMEANS_RANDOM_CENTERS);

	labels = labels.reshape(1, img.rows);           // vissza kep alakba: (i, j) -> pixel cimkeje
	labels.convertTo(dest, CV_8U, 255.0 / (k - 1)); // 0..k-1 -> 0..255, hogy lathato legyen
}

int main() {
	Mat img = imread(DIR + "flower_field.jpg", IMREAD_COLOR);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat dest;
	klaszterezBGR(img, dest, 2);

	imshow("eredeti", img);
	imshow("2 klaszter (BGR)", dest);
	waitKey();
	return 0;
}
