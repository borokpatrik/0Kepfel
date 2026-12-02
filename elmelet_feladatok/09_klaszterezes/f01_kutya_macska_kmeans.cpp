/*
 * Feladat: Generalj adathalmazt a bunda es a suly adatokhoz: n = 15 kutya es n = 15 macska
 *          jellemzoivel toltsd fel a 2n x 2-es (CV_32F) adatmatrixot (normalis eloszlas,
 *          <random>): kutya suly kozepertek 40 kg, bunda 10 cm; macska suly 4 kg, bunda 5 cm;
 *          a szorasokat tetszes szerint. Keszits leallasi kriteriumot (TermCriteria), vegezd el
 *          a klaszterezest (kmeans, k = 2). Rajzold ki: 400x400-as feher kep, a pontok
 *          drawMarker-rel; x = 160 + 2*x, y = 205 - 2*y; a szin a klasztercimke
 *          (labels.at<int>(i)), a marker formaja az eredeti osztaly (kutya: kereszt,
 *          macska: rombusz).
 * Forras: gyak9_klaszterezes_2025.pdf, "Generaljunk adathalmazt a bunda es a suly adatokhoz" diak
 */
#include <iostream>
#include <random>
#include <algorithm>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

using namespace std;
using namespace cv;

// adatmatrix: 0. oszlop = suly (kg), 1. oszlop = bundahossz (cm); elso n sor kutya, utana macska
void adatGeneralas(Mat& data, int n) {
	default_random_engine generator;                    // (fix seed -> minden futas ugyanaz)
	normal_distribution<float> kutyaSuly(40.0f, 10.0f); // (kozepertek, szoras)
	normal_distribution<float> kutyaBunda(10.0f, 3.0f);
	normal_distribution<float> macskaSuly(4.0f, 1.5f);
	normal_distribution<float> macskaBunda(5.0f, 2.0f);

	data.create(2 * n, 2, CV_32F);  // a kmeans float (CV_32F) adatot var: soronkent egy minta
	for (int i = 0; i < n; ++i) {
		// max(..., 0): negativ suly / bundahossz nem ertelmes
		data.at<float>(i, 0) = max(kutyaSuly(generator), 0.0f);
		data.at<float>(i, 1) = max(kutyaBunda(generator), 0.0f);
		data.at<float>(n + i, 0) = max(macskaSuly(generator), 0.0f);
		data.at<float>(n + i, 1) = max(macskaBunda(generator), 0.0f);
	}
}

void kirajzol(const Mat data, const Mat labels, int n, Mat& canvas) {
	canvas = Mat(400, 400, CV_8UC3, Scalar(255, 255, 255));  // feher kep
	Scalar szinek[2] = { Scalar(0, 0, 255), Scalar(255, 0, 0) };  // klaszterenkent egy szin
	for (int i = 0; i < data.rows; ++i) {
		Point p(cvRound(160 + 2 * data.at<float>(i, 0)), cvRound(205 - 2 * data.at<float>(i, 1)));
		int cimke = labels.at<int>(i);                    // a labels CV_32S (int) tipusu
		int marker = (i < n) ? MARKER_CROSS : MARKER_DIAMOND;  // eredeti osztaly: kutya / macska
		drawMarker(canvas, p, szinek[cimke], marker, 10, 2);
	}
}

// ket klaszterre bontas k-kozeppel
void klaszterez(const Mat data, Mat& labels) {
	// leallas: max. 100 iteracio VAGY ha a kozeppontok 1.0-nal kevesebbet mozdulnak
	TermCriteria krit(TermCriteria::EPS | TermCriteria::MAX_ITER, 100, 1.0);
	// labels ures: KMEANS_RANDOM_CENTERS eseten a kmeans tolti ki (CV_32S, soronkent egy cimke)
	// k = 2 klaszter, 3 probalkozas (a legjobb eredmenyt tartja meg), veletlen kezdo kozeppontok
	kmeans(data, 2, labels, krit, 3, KMEANS_RANDOM_CENTERS);
}

int main() {
	int n = 15;
	Mat data, labels;
	adatGeneralas(data, n);
	klaszterez(data, labels);

	Mat canvas;
	kirajzol(data, labels, n, canvas);

	imshow("kutyak (kereszt) es macskak (rombusz)", canvas);
	waitKey();
	return 0;
}
