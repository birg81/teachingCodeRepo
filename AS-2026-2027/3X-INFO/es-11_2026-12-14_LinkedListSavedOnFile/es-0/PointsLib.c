#include <stdio.h>
#include "PointsLib.h"

void printPoints(const Point2D* pList, const int size, const char* fname) {
	FILE* outstream = stdout;
	if(fname != NULL)
		outstream = fopen(fname, "a");
	if(outstream == NULL)
		outstream = stdout;
	for(int i = 0; i < size && pList != NULL; i++)
		fprintf(outstream, "%.2f\t%.2f\n", pList[i].x, pList[i].y);
	if(fname != NULL || outstream != stdout)
		fclose(outstream);
}
int readPoints(Point2D* pList, const int size, const char* fname) {
	int count = 0;
	FILE* f = fopen(fname, "r");
	if(f != NULL) {
		for(
			count = 0;
			count < size &&
			!feof(f) &&
			fscanf(f, "%lf\t%lf", &pList[count].x, &pList[count].y) == 2;
			count++
		);
		fclose(f);
	} else {
		do {
			printf("Enter the number of points: ");
			scanf("%d", &count);
		} while(count <= 0 || count > size);
		for(int i = 0; i < count; i++) {
			printf("P[%d / %d].x: ", i, count);
			scanf("%lf", &pList[i].x);
			printf("P[%d / %d].y: ", i, count);
			scanf("%lf", &pList[i].y);
		}
	}
	return count;
}
