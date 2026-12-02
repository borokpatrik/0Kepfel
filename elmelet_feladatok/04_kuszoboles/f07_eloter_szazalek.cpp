/*
 * Feladat: Irj fuggvenyt, mely az eloter szazalek alapjan meghatarozza az idealis kuszobot:
 *          int calc_th_value(const Mat src, float ratio = 0.1f);
 *          Szamold ki az eloterpontok elvart szamat (n_fg), keszits hisztogramot (calcHist),
 *          kezdd el a tomb elejetol osszegezni; ha az osszeg meghaladja n_fg-t, add vissza
 *          az i indexet (kuszob); a fuggveny vegen 255-ot adj vissza.
 *          Toltsd be a scanned3.png-t szurkeskalaban, hatarozd meg a kuszobot (a kep 10%-a
 *          eloter), kuszobold a kepet a kapott ertekkel, es jelenitsd meg.
 * Forras: ocv_gyak4_kuszoboles.pdf, "Irjon fuggvenyt, mely az eloter szazalek alapjan..." es
 *         "Toltse be a scanned3.png-t" diak
 *
 * Merve (Python): ratio = 0.1 mellett a kuszob 140 lesz a scanned3.png-n.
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

// 256 elemu hisztogram egy szurkeskalas keprol (float elemek, 256 x 1 matrix)
void createHisto(const Mat img, Mat& hiszto) {
	vector<Mat> kepek;
	kepek.push_back(img);                  // egy kepet hasznalunk
	vector<int> csatornak;
	csatornak.push_back(0);                // annak a 0. csatornajat
	vector<int> hiszto_meretek;
	hiszto_meretek.push_back(256);         // minden szurkeseg kulon "rekeszbe"
	vector<float> hiszto_tartomanyok;
	hiszto_tartomanyok.push_back(0.0f);    // tartomany eleje
	hiszto_tartomanyok.push_back(256.0f);  // tartomany vege (felso hatar kizarva -> 255 is bekerul)
	// noArray(): nincs maszk; false: nem akkumulal (nullazza a hisztogramot)
	calcHist(kepek, csatornak, noArray(), hiszto, hiszto_meretek, hiszto_tartomanyok, false);
}

// az a legkisebb kuszob, amelyig (bezarolag) a pixelek ratio resze tart
int calc_th_value(const Mat src, float ratio = 0.1f) {
	double n_fg = src.rows * src.cols * ratio;  // eloterpontok elvart szama
	Mat histo;
	createHisto(src, histo);

	// nem kell a kepet 256-szor kuszobolni: a hisztogram kumulalt osszegebol leolvashato
	double s = 0;
	for (int i = 0; i < histo.rows; ++i) {
		s += histo.at<float>(i);   // calcHist -> float elemek
		if (s > n_fg)
			return i;
	}
	return 255;  // pl. ha a felhasznalo 1 feletti ratio-t adott
}

int main() {
	Mat img = imread(DIR + "scanned3.png", IMREAD_GRAYSCALE);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	int th = calc_th_value(img, 0.1f);
	cout << "kuszob: " << th << endl;

	Mat dest;
	// a sotet szoveg az eloter (a hisztogram eleje) -> BINARY_INV, hogy a szoveg feher legyen
	threshold(img, dest, th, 255, THRESH_BINARY_INV);

	imshow("eredeti", img);
	imshow("kuszobolt (10% eloter)", dest);
	waitKey();
	return 0;
}
