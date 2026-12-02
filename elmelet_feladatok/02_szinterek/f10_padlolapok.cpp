/*
 * Feladat: Egy etalon kep es mas, azonos meretu kepek teljes, atlagos szinkulonbsegenek
 *          meghatarozasa (padlolapok). Olvasd be az etalont, majd ciklussal a fa_1.png,
 *          fa_2.png, ... kepeket, jelenitsd meg oket. Konvertald mindet Lab-ba (convert),
 *          irj osszehasonlito fuggvenyt (compareImg: pontonkenti dE atlaga), es egy
 *          fuggvenyt, ami a tablazat szerinti kategoriat adja vissza (get_category).
 *          Jelenitsd meg minden kepre a mert szinkulonbseget es a kategoriat.
 * Forras: ocv_gyak2_rgb_hsv_lab_2026.pdf, "A cel egy etalon kep es mas, azonos meretu kepek..." diak
 *
 * A padlolapok.zip-et csomagold ki a kepek mappajaba (-> .../padlolapok/etalon.png, fa_1.png ...).
 * A dia fa_8-ig hivatkozik, a zipben fa_1..fa_7 van -> a hianyzo kepet atugorjuk.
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
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Pixelenkénti_elérés_színterek/padlolapok/";

// BGR -> valos [0,1] -> Lab
void convert(const Mat img, Mat& lab) {
	Mat imgf;
	img.convertTo(imgf, CV_32FC3, 1.0 / 255.0);
	cvtColor(imgf, lab, COLOR_BGR2Lab);
}

// ket Lab kep pontonkenti teljes szinkulonbsegenek atlaga
double compareImg(const Mat etalon_lab, const Mat img_lab) {
	Mat diff = etalon_lab - img_lab;   // dL, da, db (valos, lehet negativ is)
	Mat diff2 = diff.mul(diff);        // pontonkenti negyzet: dL^2, da^2, db^2
	vector<Mat> chs;
	split(diff2, chs);                 // 3 kulon csatorna
	Mat dist;
	cv::sqrt(chs[0] + chs[1] + chs[2], dist);  // pontonkenti dE = sqrt(dL^2 + da^2 + db^2)
	return mean(dist)[0];              // a dE matrix atlaga (1 csatorna -> [0])
}

// tablazat: 0-0.5 / 0.5-1.5 / 1.5-3.0 / 3.0-6.0 / 6.0-
string get_category(double diff) {
	if (diff < 0.5) return "Szemmel nem erzekelheto";
	if (diff < 1.5) return "Alig erzekelheto";
	if (diff < 3.0) return "Erzekelheto";
	if (diff < 6.0) return "Jol lathato";
	return "Nagy szininger kulonbseg";
}

int main() {
	Mat etalon = imread(DIR + "etalon.png", IMREAD_COLOR);
	if (etalon.empty()) {
		cout << "Az etalon kep nem talalhato! (kicsomagoltad a padlolapok.zip-et?)" << endl;
		return -1;
	}
	imshow("etalon", etalon);

	Mat etalon_lab;
	convert(etalon, etalon_lab);

	for (int i = 1; i <= 8; ++i) {
		Mat img = imread(DIR + "fa_" + to_string(i) + ".png", IMREAD_COLOR);
		if (img.empty())   // nem letezo kep -> kihagyjuk
			continue;

		string wname = "fa_" + to_string(i);
		imshow(wname, img);
		moveWindow(wname, 300, 40 + (i - 1) * 90);  // egymas ala rendezzuk az ablakokat

		Mat img_lab;
		convert(img, img_lab);
		double d = compareImg(etalon_lab, img_lab);
		cout << wname << ": dE = " << d << " -> " << get_category(d) << endl;
	}

	waitKey();
	return 0;
}
