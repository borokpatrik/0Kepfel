/*
 * Feladat: Egy regi, fenykepezett adatszerkezet ZH (zh.jpg) kuszobolese adaptiv
 *          kuszobolessel. Az eredmenykepen a szoveg fekete hatter elott, feherrel jelenjen meg.
 *          Az ablak meretet es az atlagbol valo levonast (C) a felhasznalo valaszthassa meg
 *          csuszkaval (cikluson belul, esemenykezelo nelkul).
 * Forras: ocv_gyak4_kuszoboles.pdf, "A feladat egy GI-s hallgato altal fenykepezett... zh" dia
 *         (esemenykezelos valtozat: f09_adaptiv_zh_esemenykezelo.cpp)
 *
 * Kiindulo ertekek (Python-nal kiprobalva): blokk = 2*20+3 = 43, C = 10 -> olvashato szoveg.
 */
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Küszöbölés/";

// adaptiv kuszob: minden pont kuszobe a kornyezetenek atlaga - C
void adaptivKuszob(const Mat img, Mat& dest, int sugar, int c) {
	int blokk = 2 * sugar + 3;  // paratlan es legalabb 3 kell legyen
	// BINARY_INV: a hatternel (atlagnal) sotetebb szoveg lesz feher, a papir fekete
	adaptiveThreshold(img, dest, 255, ADAPTIVE_THRESH_MEAN_C, THRESH_BINARY_INV, blokk, c);
}

int main() {
	Mat img = imread(DIR + "zh.jpg", IMREAD_GRAYSCALE);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	string win = "zh";
	namedWindow(win, WINDOW_NORMAL);  // nagy kep -> atmeretezheto ablak
	int sugar = 20, c = 10;
	createTrackbar("sugar", win, &sugar, 100);
	createTrackbar("C", win, &c, 50);

	Mat dest;
	while (waitKey(20) != 'q') {      // a ciklus mindig a csuszkak aktualis erteket hasznalja
		adaptivKuszob(img, dest, sugar, c);
		imshow(win, dest);
	}
	return 0;
}
