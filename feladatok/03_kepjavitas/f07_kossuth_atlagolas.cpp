/*
 * Feladat: A Kossuth teren athalado emberek es jarmuvek ("zaj") eltuntetese tobb kep
 *          pontonkenti atlagolasaval. Olvass be egy kepet, keszits vele azonos meretu
 *          fekete CV_64FC3 matrixot (acc), szamlald a kepeket. A SnapShot-20180731_173715.jpg
 *          ... _173918.jpg kepekre: ha letezik, noveld a szamlalot, jelenitsd meg, varakoztass,
 *          add hozza az acc-hoz (accumulate). Vegul: acc.convertTo(dest, CV_8U, 1.0/n).
 * Forras: ocv_gyak3_kepjavitas.pdf, "A 'zaj' a Kossuth teren athalado embereket..." dia
 *
 * A KossuthSquare.zip-et csomagold ki a kepek mappajaba (-> .../KossuthSquare/SnapShot-...jpg).
 */
#include <iostream>
#include <string>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>  // accumulate

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Képjavítás/KossuthSquare/";

// a sorozat kepeinek pontonkenti atlaga
void atlagkep(Mat& dest) {
	Mat img = imread(DIR + "SnapShot-20180731_173715.jpg");  // az elso kep a meret miatt kell
	if (img.empty())
		return;  // ures dest -> a main jelzi a hibat

	// 64 bites valos osszegzo: 8 bites kepen az osszeg tulcsordulna (255 felett vagna)
	Mat acc = Mat::zeros(img.size(), CV_64FC3);
	int n = 0;  // a tenylegesen beolvasott kepek szama

	// a fajlnevek: ..._173715 ... _173918 (nem minden masodperchez van kep -> ellenorzes)
	for (int i = 715; i <= 918; ++i) {
		img = imread(DIR + "SnapShot-20180731_173" + to_string(i) + ".jpg");
		if (img.empty())
			continue;
		++n;
		imshow("sorozat", img);
		waitKey(5);              // "video lejatszo" hatas
		accumulate(img, acc);    // acc += img (pontonkent, valos tipusban)
	}

	// atlag = osszeg / n, es vissza 8 bites, 3 csatornas kepre
	acc.convertTo(dest, CV_8U, 1.0 / n);
	cout << n << " kep atlaga" << endl;
}

int main() {
	Mat dest;
	atlagkep(dest);
	if (dest.empty()) {
		cout << "A kepek nem talalhatok! (kicsomagoltad a KossuthSquare.zip-et?)" << endl;
		return -1;
	}

	imshow("atlagolt (zajmentes) kep", dest);
	waitKey();
	return 0;
}
