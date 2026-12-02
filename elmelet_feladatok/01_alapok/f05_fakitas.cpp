/*
 * Feladat: Olvass be egy kepet szurkeskalaban, adj hozza minden kepponthoz egy
 *          pozitiv egeszet (pl. 50), es jelenitsd meg az eredetit es a fakobb valtozatot.
 *          A dian levo vilagosit1 / vilagosit2 kerdeseire is valaszol:
 *          "Miert valtozik az eredeti kep?" es "Miert kell a & jel?"
 * Forras: ocv_gyak1b_2026.pdf, "Olvass be egy kepet szurkeskalaban... adj hozza pl. 50-et" dia
 */
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Alapok/";

// A Mat ertek szerint atadva is csak a FEJLEC masolodik, az adat kozos.
// Az "img = img + 50" a meglevo (azonos meretu/tipusu) adatteruletbe irja az
// eredmenyt -> ezert valtozik meg a hivo oldali (eredeti) kep is.
void vilagosit1(Mat img) {
	img = img + 50;
}

// A dest-nek referencianak (&) kell lennie: a fuggvenyben uj adatterulet foglalodik
// a dest-nek, es ezt a hivonak is latnia kell. & nelkul a hivo oldali Mat ures maradna.
void vilagosit2(const Mat img, Mat& dest) {
	dest = img + 50;  // CV_8U eseten a 255 feletti ertek 255-re vagodik (szaturacio, nincs tulcsordulas)
}

int main() {
	Mat img = imread(DIR + "kurama.jpg", IMREAD_GRAYSCALE);  // 1 csatornas, 8 bites kep
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	// a "rendes" megoldas: az eredmeny kulon kepbe kerul
	Mat dest;  // a kep meg ures, a fuggveny tolti fel
	vilagosit2(img, dest);
	imshow("eredeti", img);
	imshow("fakobb (vilagosit2)", dest);

	// a vilagosit1 az atadott kepet modositja -> klonon probaljuk ki, hogy az img megmaradjon
	Mat masolat = img.clone();
	vilagosit1(masolat);
	imshow("vilagosit1 utan a masolat is fakobb", masolat);

	waitKey();
	return 0;
}
