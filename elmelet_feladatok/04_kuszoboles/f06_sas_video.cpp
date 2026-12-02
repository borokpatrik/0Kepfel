/*
 * Feladat: A sas.avi video minden kepkockajan nullazd ki az eget (savkizaras).
 *          A cikluson belul: klonozd a kepet, alakitsd szurkeskalassa (cvtColor),
 *          az inRange-dzsel hatarozd meg a hatter maszkjat (also hatar: 100, felso: 155),
 *          mosd el a maszkot 5x5-os medianszurovel, a klon kepen nullazd ki a maszk ala eso
 *          pontokat (setTo), jelenitsd meg / mentsd el az eredeti es az eredmenykepet,
 *          varakoztass 33 ms-t.
 * Forras: ocv_gyak4_kuszoboles.pdf, "Toltse le a sas.avi videot" + "A cikluson belul" diak
 */
#include <iostream>
#include <string>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/videoio.hpp>  // VideoCapture

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
// A VideoCapture (FFmpeg) Windows alatt UTF-8 utvonalat var: ha az ekezetes mappa miatt nem nyilik
// meg a video, masold a sas.avi-t ekezet nelkuli mappaba, es ird at a DIR-t.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Küszöbölés/";

// egy kepkocka: az eg (szurke 100..155) nullazasa
void egEltavolitas(const Mat img, Mat& dest) {
	dest = img.clone();                      // az eredetit meg megjelenitjuk, ezert klon
	Mat gray, mask;
	cvtColor(img, gray, COLOR_BGR2GRAY);
	// az eget egy intenzitassav irja le (a sashoz ketto kellene) -> az eget zarjuk ki
	inRange(gray, 100, 155, mask);
	medianBlur(mask, mask, 5);               // a maszk zajos pontjainak eltavolitasa
	dest.setTo(0, mask);                     // ahol a maszk 255 (eg), ott fekete lesz
}

int main() {
	VideoCapture cap;
	cap.open(DIR + "sas.avi");
	if (!cap.isOpened()) {                   // sikerult-e megnyitni a videot
		cout << "A video nem nyithato meg!" << endl;
		return -1;
	}

	Mat img, dest;
	int n = 0;
	while (true) {
		cap >> img;                          // kovetkezo kepkocka
		if (img.empty())                     // vege a videonak
			break;

		egEltavolitas(img, dest);

		imshow("eredeti", img);
		imshow("eg nelkul", dest);
		// mentes (ha kell): imwrite("sas_" + to_string(n) + ".png", dest);
		++n;
		if (waitKey(33) == 'q')              // ~30 kepkocka/s; 'q'-ra kilep
			break;
	}
	cout << n << " kepkocka feldolgozva" << endl;
	waitKey();
	return 0;
}
