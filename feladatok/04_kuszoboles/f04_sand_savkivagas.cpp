/*
 * Feladat: Olvasd be a sand.png kepet. Hozz letre egy uj kepet, melyen csak a sotet
 *          osszetevok (sotet homokszemek) szerepelnek - savkivagassal.
 *          Savkivagas lepesei: klon, inRange (sav maszkja), maszk invertalasa,
 *          a maszk alatti ertekek 0-ra allitasa (img.setTo(0, maszk)).
 * Forras: ocv_gyak4_kuszoboles.pdf, "Olvassuk be a sand.png kepet" dia
 *
 * Merve (Python, hisztogram): hatter ~0-15, sotet szemek csucsa 40-49, vilagos szemek 70-89
 * -> sav: [30, 55], utana 5x5 median a szemcsehatarokon maradt apro foltok ellen.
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

// savkivagas: a [also, felso] savba eso ertekek megmaradnak, minden mas 0 lesz
void savkivagas(const Mat img, Mat& dest, int also, int felso) {
	dest = img.clone();                   // az eredetit nem rontjuk el

	Mat mask;
	inRange(img, also, felso, mask);      // savkiemeles: savban 255, kivul 0
	medianBlur(mask, mask, 5);            // zajos, apro foltok eltavolitasa a maszkrol

	mask = 255 - mask;                    // invertalas: a savon KIVULI pontok lesznek 255
	dest.setTo(0, mask);                  // a savon kivuli pontok nullazasa
}

int main() {
	Mat img = imread(DIR + "sand.png", IMREAD_GRAYSCALE);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat dest;
	savkivagas(img, dest, 30, 55);

	imshow("eredeti", img);
	imshow("csak a sotet szemek", dest);
	waitKey();
	return 0;
}
