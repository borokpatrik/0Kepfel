/*
 * Feladat: Olvasd be a dog.jpg-t (eszkimo kutya) szurkeskalaban, kuszobold 100-as
 *          kuszobertekkel, es morfologiai muveletekkel tavolitsd el az aprobb zajokat:
 *          erozio -> eltavolit, dilatacio -> kiterjeszti a megmaradt pontokat
 *          (a korvonalak valamennyire helyreallnak); egybegyurva: nyitas.
 *          Kerdes: inverz muvelete-e a dilatacio az erozionak?
 * Forras: ocv_gyak5_morfologia.pdf, "Olvassa be a dog.jpg-t szurkeskalaban" dia
 *
 * Valasz: NEM. Az erozio altal teljesen eltuntetett (a strukturaelemnel kisebb) objektumokat
 * a dilatacio nem hozza vissza, es a hegyes reszek is lekerekitve allnak vissza.
 * A Morfologia mappaban a nagy felbontasu valtozat van (American_Eskimo_Dog.jpg),
 * ezert a tanari megoldashoz hasonloan a felere kicsinyitjuk.
 */
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Morfológia/";

// zajszures nyitassal (erozio + dilatacio ugyanazzal a strukturaelemmel)
void zajszuresNyitassal(const Mat bin, Mat& eroded, Mat& opened) {
	Mat se = getStructuringElement(MORPH_ELLIPSE, Size(5, 5));
	erode(bin, eroded, se);                    // az 5x5-nel kisebb feher zajok eltunnek
	dilate(eroded, opened, se);                // a megmaradt objektumok visszanonek
	// ugyanez egy lepesben: morphologyEx(bin, opened, MORPH_OPEN, se);
}

int main() {
	Mat img = imread(DIR + "American_Eskimo_Dog.jpg", IMREAD_GRAYSCALE);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}
	resize(img, img, Size(img.cols / 2, img.rows / 2));

	Mat bin;
	threshold(img, bin, 100, 255, THRESH_BINARY);  // a vilagos kutya lesz feher

	Mat eroded, opened;
	zajszuresNyitassal(bin, eroded, opened);

	imshow("kuszobolt", bin);
	imshow("erodalt", eroded);
	imshow("nyitas (erodalt + dilatalt)", opened);
	waitKey();
	return 0;
}
