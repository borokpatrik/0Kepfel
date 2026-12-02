/*
 * Feladat: A kekszek_vegyes sorozat 18 kepet kell 3 csoportba sorolni 3 valasztott
 *          alakleiro alapjan. Hozd letre a jellemzomatrixot (18 sor, 3 oszlop, CV_32F), az
 *          i. kepet (i = 1..18) olvasd be, kuszobold (THRESH_OTSU | INV), szurd 5x5-os
 *          medianszurovel, a findContours-szal szedd ki a kulso konturt, es toltsd fel a
 *          jellemzomatrix (i-1). sorat. A jellemzoket standardizald (meanStdDev, oszloponkent:
 *          (x - atlag) / szoras), majd hivd meg a kmeans-t (k = 3, 5 probalkozas). Olvasd be
 *          ujra a kepeket, es jelenitsd meg oket a kmeans altal adott cimkevel
 *          (bestLabels.at<int>(i)).
 * Forras: gyak9_klaszterezes_2025.pdf, "Toltsd le az alabbi sorozatot... kekszek_vegyes.zip",
 *         "Normalizalas / Standardizalas" diak
 *
 * A kekszek_vegyes.zip-et csomagold ki a kepek mappajaba (-> .../kekszek_vegyes/1.png ...).
 * Valasztott alakleirok:
 *   - cirkularitas = 4*pi*terulet / kerulet^2 (korre 1)
 *   - szoliditas   = terulet / konvex burok terulete (konkav reszeknel < 1)
 *   - megnyultsag  = minAreaRect rovidebb / hosszabb oldala (negyzet, kor: ~1)
 * Python-nal ellenorizve: standardizalas utan a 18 kep hibatlanul 3 x 6-os csoportra bomlik
 * (1-6, 7-12, 13-18). Standardizalas nelkul a nagyobb szorasu jellemzo dominalna.
 */
#include <iostream>
#include <string>
#include <vector>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/geometry.hpp>  // OpenCV 5: contourArea, arcLength, convexHull, minAreaRect (OpenCV 4-nel torold)

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Kontúrok_kezelése/kekszek_vegyes/";
const int N = 18;

// a keksz konturja (legnagyobb kulso kontur); ures, ha nincs
void kekszKontur(const Mat gray, vector<Point>& kontur) {
	Mat bin;
	// a keksz sotetebb a hatternel -> INV; Otsu: automatikus kuszob
	threshold(gray, bin, 0, 255, THRESH_BINARY_INV | THRESH_OTSU);
	medianBlur(bin, bin, 5);
	vector<vector<Point>> c;
	findContours(bin, c, RETR_EXTERNAL, CHAIN_APPROX_NONE);
	kontur.clear();
	for (const vector<Point>& k : c)
		if (kontur.empty() || contourArea(k) > contourArea(kontur))
			kontur = k;
}

// harom alakleiro egy konturra
void jellemzok(const vector<Point>& c, float& cirk, float& szolid, float& megnyult) {
	double A = contourArea(c);
	double P = arcLength(c, true);
	vector<Point> hull;
	convexHull(c, hull);
	RotatedRect rr = minAreaRect(c);  // minimalis teruletu (elforgatott) befoglalo teglalap
	cirk = (float)(4 * CV_PI * A / (P * P));
	szolid = (float)(A / contourArea(hull));
	megnyult = min(rr.size.width, rr.size.height) / max(rr.size.width, rr.size.height);
}

// oszloponkenti standardizalas: (x - atlag) / szoras
void standardizal(Mat& data) {
	for (int i = 0; i < data.cols; ++i) {
		Scalar mean, dev;
		meanStdDev(data.col(i), mean, dev);
		data.col(i) = (data.col(i) - mean[0]) / dev[0];  // a col(i) a data-ra mutat, oda ir
	}
}

// a jellemzomatrix feltoltese: az (i-1). sor az i. kep 3 jellemzoje; false, ha hiba volt
bool jellemzoMatrix(Mat& data) {
	data.create(N, 3, CV_32F);  // 18 minta x 3 jellemzo (a kmeans float adatot var)
	for (int i = 1; i <= N; ++i) {
		Mat gray = imread(DIR + to_string(i) + ".png", IMREAD_GRAYSCALE);
		if (gray.empty()) {
			cout << i << ".png nem talalhato (kicsomagoltad a kekszek_vegyes.zip-et?)" << endl;
			return false;
		}
		vector<Point> c;
		kekszKontur(gray, c);
		if (c.empty()) {
			cout << i << ".png: nincs kontur" << endl;
			return false;
		}
		jellemzok(c, data.at<float>(i - 1, 0), data.at<float>(i - 1, 1), data.at<float>(i - 1, 2));
	}
	return true;
}

// 3 klaszter a standardizalt jellemzok alapjan
void klaszterez(Mat& data, Mat& bestLabels) {
	standardizal(data);
	TermCriteria krit(TermCriteria::EPS | TermCriteria::MAX_ITER, 100, 0.001);
	// a kozeppontok itt nem szemleletesek -> noArray()
	kmeans(data, 3, bestLabels, krit, 5, KMEANS_RANDOM_CENTERS, noArray());
}

int main() {
	Mat data, bestLabels;
	if (!jellemzoMatrix(data))
		return -1;
	cout << "jellemzok:\n" << data << endl;

	klaszterez(data, bestLabels);

	// a kepek ujra beolvasasa ugyanabban a sorrendben, megjelenites a cimkevel
	for (int i = 1; i <= N; ++i) {
		Mat img = imread(DIR + to_string(i) + ".png", IMREAD_COLOR);
		if (img.empty())
			continue;
		int cimke = bestLabels.at<int>(i - 1);
		cout << i << ".png -> " << cimke << ". klaszter" << endl;
		putText(img, "klaszter: " + to_string(cimke), Point(10, 30), FONT_HERSHEY_SIMPLEX, 1.0, Scalar(0, 0, 255), 2);
		imshow("klaszter " + to_string(cimke), img);  // klaszterenkent kulon ablak
		waitKey();
	}
	return 0;
}
