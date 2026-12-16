#include <stdio.h>
#include "PointsLib.h"

int main(int argc, char** argv) {
	LinkedList* points = NULL;
	readPoints(&points, MAX_POINTS, FILE_NAME);
	printPoints(points, NULL);
	printPoints(points, OUT_FILE_NAME);
	freeList(points);

	return 0;
}
