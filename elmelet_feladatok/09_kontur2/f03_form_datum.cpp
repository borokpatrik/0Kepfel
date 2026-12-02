/*
 * Feladat: Olvasd be a form.png kepet, alakitsd szurkeskalassa, kuszobold (th = 240,
 *          THRESH_BINARY_INV), gyujtsd ossze az osszes konturt fa hierarchiaval (RETR_TREE),
 *          es jelold ki a kep aljan levo datumot tartalmazo mezoket.
 *          Tipp: keresd meg azt a legfelso szintu konturt, melynek befoglalo teglalapjanak
 *          y koordinataja > img.rows * 0.8; kerd le a gyerek konturjat (child_idx), annak a
 *          gyereket (gchild_idx), majd ennek kovetkezo elemet (gchild_next), es annak a
 *          kovetkezojet (gchild_next2).
 * Forras: ocv_gyak9_kontur_partII_2026.pdf, "Olvassuk be a form.png kepet" dia
 *
 * Python-nal ellenorizve: a lanc mindharom datummezot (ev, honap, nap) megtalalja.
 */
#include <iostream>
#include <vector>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/geometry.hpp>  // OpenCV 5: boundingRect (OpenCV 4-nel torold)

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Kontúrok_kezelése/";

void datumMezok(Mat& img) {
	Mat gray, mask;
	cvtColor(img, gray, COLOR_BGR2GRAY);
	threshold(gray, mask, 240, 255, THRESH_BINARY_INV);  // a sotet vonalak/betuk lesznek feherek

	vector<vector<Point>> c;
	vector<Vec4i> h;  // h[i]: [0] kovetkezo, [1] elozo, [2] elso gyerek, [3] szulo
	findContours(mask, c, h, RETR_TREE, CHAIN_APPROX_NONE);  // teljes fa: mezo -> mezon beluli mezo ...

	for (int i = 0; i < (int)c.size(); ++i) {
		// legfelso szintu (nincs szuloje) es a kep also 20%-aban kezdodik
		if (h[i][3] != -1 || boundingRect(c[i]).y <= img.rows * 0.8)
			continue;
		drawContours(img, c, i, Scalar(255, 0, 0), 2);

		// minden lepesnel ellenorizzuk, hogy letezik-e (-1 = nincs), kulonben tulindexelnenk
		int child = h[i][2];
		if (child == -1) continue;
		int gchild = h[child][2];               // a datumdoboz belsejeben az elso mezo
		if (gchild == -1) continue;
		drawContours(img, c, gchild, Scalar(0, 0, 255), 2);
		int gchild_next = h[gchild][0];         // ugyanazon a szinten a kovetkezo mezo
		if (gchild_next == -1) continue;
		drawContours(img, c, gchild_next, Scalar(0, 0, 255), 2);
		int gchild_next2 = h[gchild_next][0];   // es az azutani
		if (gchild_next2 == -1) continue;
		drawContours(img, c, gchild_next2, Scalar(0, 0, 255), 2);
	}
}

int main() {
	Mat img = imread(DIR + "form.png", IMREAD_COLOR);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	datumMezok(img);

	imshow("datum mezok", img);
	waitKey();
	return 0;
}
