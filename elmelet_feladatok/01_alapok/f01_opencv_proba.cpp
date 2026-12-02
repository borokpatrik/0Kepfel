/*
 * Feladat: Az elso OpenCV program. Olvass be egy kepet, jelenitsd meg egy
 *          ablakban es varj egy billentyu lenyomasara.
 *          (Elotte: ures C++ projekt, x64, include + lib utvonal, opencv_world500(d).lib.)
 * Forras: ocv_gyak1a_2026.pdf, "Kep beolvasas, megjelenites, varakoztatas" dia
 */
#include <iostream>
#include <opencv2/core.hpp>     // Mat es alap tipusok
#include <opencv2/highgui.hpp>  // imread, imshow, waitKey

using namespace std;
using namespace cv;

// A kepek mappaja. A relativ utvonal a program munkakonyvtarahoz (VS-ben a projekt
// mappaja) kepest ertendo -> ha nem talalja a kepet, ird at abszolut utvonalra.
// Ha az ekezetes mappanev miatt nem olvashato a kep, masold ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Alapok/";

int main() {
	// kep beolvasasa (alapertelmezes: 3 csatornas, BGR szines kep)
	Mat img = imread(DIR + "kurama.jpg");

	// ha rossz az utvonal, az imread nem dob hibat, csak ures Mat-ot ad -> ellenorizni kell
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	imshow("proba", img);  // megjelenites egy "proba" nevu ablakban
	waitKey();             // varakozas billentyure (nelkule azonnal bezarodna az ablak)
	return 0;
}
