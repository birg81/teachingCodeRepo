#ifndef POINTS_LIB_H
#define POINTS_LIB_H

#define MAX_POINTS 10
#define FILE_NAME "pointsList.txt"

typedef struct {
	double x;
	double y;
} Point2D;

int readPoints(Point2D*, const int, const char*);
void printPoints(const Point2D*, const int, const char*);

#endif
