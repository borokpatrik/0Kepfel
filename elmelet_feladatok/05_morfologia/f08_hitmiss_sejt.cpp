/*
 * Feladat: Olvasd be az annotalt_sejt.png kepet. Kuszobolessel emeld ki a piros kereszteket
 *          (az R csatornan, magas kuszobbel, pl. 250). A MORPH_HITMISS operatorral keresd meg
 *          a kereszt alaku binaris mintat (morphologyEx, 3x3-as kereszt alaku maszk).
 *          Jard be a kepet, gyujtsd vektorba az eloterpontokat a HIT&MISS utani kepen, majd
 *          a vektor alapjan jelold be a kereszteket zold szinnel az eredeti kepen (drawMarker).
 * Forras: ocv_gyak5_morfologia.pdf, "Olvassa be az annotalt_sejt.png kepet" dia
 */
#include <iostream>
#include <vector>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

using namespace std;
using namespace cv;

// A kepek mappaja (a munkakonyvtarhoz, VS-ben a projekt mappajahoz kepest). Ird at, ha mashol vannak.
// Ha az ekezetes utvonal miatt nem toltodik be a kep, masold a kepeket ekezet nelkuli mappaba.
string DIR = "../../infok/elearning/kepek/Gyakorlat_-_Morfológia/";

// a kereszt kozeppontok osszegyujtese
void keresztKereso(const Mat img, vector<Point>& pts) {
	vector<Mat> chs;
	split(img, chs);
	Mat bin;
	// a tiszta piros jelolesek R erteke ~255, a sejtek szurkek -> 250 feletti R a jeloles
	// (a feher pontoknak is magas az R-je, de azok nem kereszt alakuak)
	threshold(chs[2], bin, 250, 255, THRESH_BINARY);

	Mat hm;
	// HIT&MISS: ott lesz 255, ahol a 3x3-as kereszt minta PONTOSAN illeszkedik
	// (a kereszt pontjai elotter, a sarkok hatter)
	morphologyEx(bin, hm, MORPH_HITMISS, getStructuringElement(MORPH_CROSS, Size(3, 3)));

	pts.clear();
	for (int i = 0; i < hm.rows; ++i)
		for (int j = 0; j < hm.cols; ++j)
			if (hm.at<uchar>(i, j))
				pts.push_back(Point(j, i));  // Point(x, y) = Point(oszlop, sor) -> forditott sorrend!
}

int main() {
	Mat img = imread(DIR + "annotalt_sejt.png", IMREAD_COLOR);
	if (img.empty()) {
		cout << "A kep nem talalhato!" << endl;
		return -1;
	}

	vector<Point> pts;
	keresztKereso(img, pts);
	cout << pts.size() << " kereszt" << endl;

	Mat dest = img.clone();
	for (Point p : pts)
		drawMarker(dest, p, Scalar(0, 255, 0), MARKER_CROSS, 10, 2);  // zold kereszt

	imshow("eredeti", img);
	imshow("jelolt keresztek", dest);
	waitKey();
	return 0;
}
