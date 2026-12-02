/*
 * Feladat: Toltsd le a hela.zip sorozatot, detektald a kerek sejteket a kepeken, es
 *          rajzold ki oket. A robusztussag teszteleshez duplazd meg a sugar maximumat!
 *          Tul sok a kor? -> noveld a szukseges pontok szamat. Tul keves? -> csokkentsd.
 *          (Ha a korok merete erosen elter, problema lesz: egy nagy kor sok, egy kis kor
 *          keves ponton megy at, igy egyetlen pontszam-kuszob nem jo mindkettore.)
 * Forras: ocv_gyak_6_elkereses.pdf, "Toltse le a hela.zip sorozatot az e-learningbol" dia
 *
 * A hela.zip-et csomagold ki a kepek mappajaba (-> .../hela/0.png ... 9.png).
 * Merve (Python, 256x256-os kepek): a kerek sejtek sugara ~20-28 px. Simitas nelkul a sejtek
 * texturaja miatt 50-90 hamis kor jott; 5x5-os Gauss (sigma 1.5) + dp = 1, minDist = 40,
 * Canny 80, pontszam 30, r = 18..30 -> kepenkent 0-3 kor, a kerek sejteken.
 */
#include <iostream>
#include <vector>
#include <string>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Élkeresés/hela/";

void sejtKereso(const Mat gray, vector<Vec3f>& circles, int maxR) {
	Mat blurred;
	GaussianBlur(gray, blurred, Size(5, 5), 1.5);  // a sejtbelso texturaja ne adjon hamis eleket
	HoughCircles(blurred, circles, HOUGH_GRADIENT, 1, 40, 80, 30, 18, maxR);
}

int main() {
	int maxR = 30;  // robusztussag-teszt: ird at 60-ra (duplazas), es figyeld a hamis korok szamat
	for (int i = 0; i <= 9; ++i) {
		Mat img = imread(DIR + to_string(i) + ".png", IMREAD_COLOR);
		if (img.empty()) {
			cout << i << ".png nem talalhato (kicsomagoltad a hela.zip-et?)" << endl;
			continue;
		}
		Mat gray;
		cvtColor(img, gray, COLOR_BGR2GRAY);

		vector<Vec3f> circles;
		sejtKereso(gray, circles, maxR);
		for (Vec3f c : circles)
			circle(img, Point(cvRound(c[0]), cvRound(c[1])), cvRound(c[2]), Scalar(0, 0, 255), 2);

		cout << i << ".png: " << circles.size() << " kor" << endl;
		imshow("hela", img);
		waitKey();  // billentyure a kovetkezo kep
	}
	return 0;
}
