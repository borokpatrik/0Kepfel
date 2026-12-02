/*
 * Feladat: A perec vedjegye a harom jol lathato lyuk. Olvasd be a perecek mappabol az 1-es
 *          kepet, tedd at HSV szinterbe, nezd meg, melyik a legjobb csatorna a kuszoboleshez,
 *          valaszd el az eloteret es a hatteret. Kerd le a konturokat fa hierarchiaval.
 *          Szamlald a pereceket: a perec a szulo nelkuli kontur; rajzold korbe veletlen szinnel,
 *          jard be es szamold meg a gyerek konturjait (ugyanazzal a szinnel rajzold ki oket);
 *          ha harom gyereket talalt, novelje a szamlalot.
 *          (Alternativ megoldas: szamlalo += gyerekek_szama / 3, egeszosztassal.)
 * Forras: ocv_gyak9_kontur_partII_2026.pdf, "A perec vedjegye, a harom jol lathato lyuk" dia
 *
 * A perecek.zip-et csomagold ki a kepek mappajaba (-> .../perecek/1.png).
 * Merve (Python): legjobb csatorna az S (telitettseg): hatter ~9, perec ~170, Otsu kuszob 91.
 * 5x5 median utan az 1.png-n 18 objektum, ebbol 16 harom lyuku (a tobbi torott/levagott darab).
 */
#include <iostream>
#include <vector>
#include <cstdlib>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Kontúrok_kezelése/perecek/";

int perecSzamlalo(Mat& img) {
	Mat hsv;
	cvtColor(img, hsv, COLOR_BGR2HSV);
	vector<Mat> chs;
	split(hsv, chs);
	// S csatorna: a narancsbarna perec telitett, a szurke-feher hatter nem
	Mat bin;
	threshold(chs[1], bin, 0, 255, THRESH_BINARY | THRESH_OTSU);
	medianBlur(bin, bin, 5);  // apro zajfoltok -> kulonben hamis "lyukak" (gyerekek) lennenek

	vector<vector<Point>> c;
	vector<Vec4i> h;
	findContours(bin, c, h, RETR_TREE, CHAIN_APPROX_NONE);

	int perecek = 0;
	for (int i = 0; i < (int)c.size(); ++i) {
		if (h[i][3] != -1)        // csak a szulo nelkuli (legkulso) konturok a perecek
			continue;
		Scalar szin(rand() % 256, rand() % 256, rand() % 256);
		drawContours(img, c, i, szin, 2);

		// a gyerekek bejarasa: elso gyerek (h[i][2]), majd a testverek (h[k][0]) lancolata
		int gyerekek = 0;
		for (int k = h[i][2]; k != -1; k = h[k][0]) {
			drawContours(img, c, k, szin, 2);
			++gyerekek;
		}
		if (gyerekek == 3)
			++perecek;
		// alternativa: perecek += gyerekek / 3;
	}
	return perecek;
}

int main() {
	Mat img = imread(DIR + "1.png", IMREAD_COLOR);
	if (img.empty()) {
		cout << "A kep nem talalhato! (kicsomagoltad a perecek.zip-et?)" << endl;
		return -1;
	}

	cout << perecSzamlalo(img) << " egesz perec van a kepen" << endl;

	imshow("perecek", img);
	waitKey();
	return 0;
}
