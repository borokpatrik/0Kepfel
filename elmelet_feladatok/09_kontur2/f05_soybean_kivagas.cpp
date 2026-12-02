/*
 * Feladat: Olvasd be a soybean_leafminer.jpg kepet szinesben, konvertald szurkeskalaba
 *          (a szineset orizd meg), kuszobold, nyerd ki a kulso konturokat. Jard be a kontur
 *          vektort: keresd meg a kontur (objektum) befoglalo teglalapjat, ez alapjan vagd ki
 *          a szines keprol az objektumot, es mentsd le egyedi neven.
 *          Csereld ki a kepet a leaves.jpg-re. Milyen problemat tapasztalsz? Hogyan lehetne megoldani?
 * Forras: ocv_gyak9_kontur_partII_2026.pdf, "Olvassa be a soybeen_leafminer.jpg kepet" dia
 *
 * Merve (Python): feher hatter, 200-as kuszob (INV) -> 4 level (~19-24 ezer pixel) + 1 zajpont.
 * leaves.jpg problema: a levelek befoglalo teglalapjai atfednek, igy a kivagott kepre a
 * szomszedos levelek darabjai is rakerulnek. Megoldas: maszkolt kivagas (f06_leaves_maszkkal.cpp).
 */
#include <iostream>
#include <vector>
#include <string>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/geometry.hpp>  // OpenCV 5: boundingRect, contourArea (OpenCV 4-nel torold)

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Kontúrok_kezelése/";

// minden objektum kivagasa a befoglalo teglalapja alapjan; a kivagott darabok szama
int kivagas(const Mat img, const string prefix) {
	Mat gray, bin;
	cvtColor(img, gray, COLOR_BGR2GRAY);
	threshold(gray, bin, 200, 255, THRESH_BINARY_INV);  // feher hatter -> a levelek feherek

	vector<vector<Point>> c;
	findContours(bin, c, RETR_EXTERNAL, CHAIN_APPROX_NONE);

	int db = 0;
	for (int i = 0; i < (int)c.size(); ++i) {
		if (contourArea(c[i]) < 100)   // zajpontok kihagyasa (kulonben 1-2 pixeles kepeket mentene)
			continue;
		Rect r = boundingRect(c[i]);   // tengelyekkel parhuzamos befoglalo teglalap
		Mat obj = img(r);              // ROI a SZINES keprol
		imwrite(prefix + to_string(db) + ".png", obj);  // egyedi nev: sorszam
		imshow(prefix + to_string(db), obj);
		++db;
	}
	return db;
}

int main() {
	Mat img = imread(DIR + "soybean_leafminer.jpg", IMREAD_COLOR);  // ird at: "leaves.jpg"
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	cout << kivagas(img, "level_") << " objektum mentve" << endl;
	waitKey();
	return 0;
}
