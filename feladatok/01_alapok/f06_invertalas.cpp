/*
 * Feladat: Olvass be egy kepet szurkeskalaban, ellenorizd a beolvasast (empty),
 *          invertald (elmeleti maximum: 255), jelenitsd meg az eredetit es az invertaltat.
 * Forras: ocv_gyak1b_2026.pdf, "Olvass be egy kepet szurkeskalaban... Invertald a kepet" dia
 */
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Alapok/";

// invertalas: uj = 255 - regi (8 bites, 1 csatornas kepre)
void invertalas(const Mat img, Mat& dest) {
	dest = 255 - img;  // pontonkenti muvelet, minden pixelt kivon 255-bol
}

int main() {
	Mat img = imread(DIR + "kurama.jpg", IMREAD_GRAYSCALE);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	Mat dest;
	invertalas(img, dest);

	imshow("eredeti", img);
	imshow("invertalt", dest);
	waitKey();
	return 0;
}
