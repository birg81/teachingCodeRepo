#include <stdio.h>
#include "PointsLib.h"

int main(int argc, char** argv) {
	Point2D points[MAX_POINTS];
	/*= {
		{0.12, 0.34},
		{0.56, 0.78}
	};*/
	const int POINTS_LEN = readPoints(points, MAX_POINTS, FILE_NAME);
	Point2D* p = &points[POINTS_LEN > 3 ? POINTS_LEN - 2 : 0];
	(*p).x = 0.01;
	p->y = 0.01;
	printPoints(p, 1, NULL);
	printf("-------------------\n");
	printPoints(points, POINTS_LEN, NULL);
	printPoints(points, POINTS_LEN, FILE_NAME);

	return 0;
}
