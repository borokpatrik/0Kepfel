/*
 * Feladat: Irj konvertalot, mely BGR kepbol Lab szinterbe valt, ugy, hogy elotte
 *          a [0, 255] tartomanyrol valos [0, 1] tartomanyra ter at:
 *          void convert(const Mat img, Mat& lab);
 *          Olvass be egy kepet, konvertald Lab-ba, kerj le ket egymas melletti pontot,
 *          valamint a bal felso es a jobb felso sarokban levo pontot, es hatarozd meg
 *          a teljes szinkulonbseget (dE = sqrt(dL^2 + da^2 + db^2), cv::norm) mindket parra.
 * Forras: ocv_gyak2_rgb_hsv_lab_2026.pdf, "Irjuk egy konvertalot..." es
 *         "Olvassunk be egy tetszoleges kepet. Konvertaljuk at Lab szinterbe" diak
 */
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Pixelenkénti_elérés_színterek/";

// BGR (CV_8UC3) -> valos [0,1] -> Lab (CV_32FC3; L: 0..100, a, b: kb. -127..127)
void convert(const Mat img, Mat& lab) {
	Mat imgf;
	// CV_32FC3 + 1/255 szorzo: valos tipus es [0, 1] tartomany (igy pontos a Lab konverzio,
	// 8 bites kepnel az OpenCV a Lab erteket is 0..255-re skalazna)
	img.convertTo(imgf, CV_32FC3, 1.0 / 255.0);
	cvtColor(imgf, lab, COLOR_BGR2Lab);
}

// ket Lab szin teljes szinkulonbsege
double deltaE(const Vec3f c1, const Vec3f c2) {
	return norm(c1 - c2);  // euklideszi tavolsag = sqrt(dL^2 + da^2 + db^2)
}

int main() {
	Mat img = imread(DIR + "orange1.jpg", IMREAD_COLOR);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat lab;
	convert(img, lab);

	// FIGYELEM: valos kep -> Vec3f (nem Vec3b!)
	Vec3f p1 = lab.at<Vec3f>(0, 0);              // bal felso
	Vec3f p2 = lab.at<Vec3f>(0, 1);              // a jobb oldali szomszedja
	Vec3f p3 = lab.at<Vec3f>(0, lab.cols - 1);   // jobb felso sarok

	cout << "Lab(0,0) = " << p1 << ", Lab(0,1) = " << p2 << endl;
	cout << "szomszedos pontok dE: " << deltaE(p1, p2) << endl;
	cout << "bal felso - jobb felso sarok dE: " << deltaE(p1, p3) << endl;

	imshow("kep", img);
	waitKey();
	return 0;
}
