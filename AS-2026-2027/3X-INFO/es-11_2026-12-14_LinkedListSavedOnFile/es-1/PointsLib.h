#ifndef POINTS_LIB_H
#define POINTS_LIB_H

#define MAX_POINTS 10
#define FILE_NAME "pointsList.txt"
#define OUT_FILE_NAME "pointsListOut.txt"

typedef struct {
	double x;
	double y;
} Point2D;

// Per cambiare tipo di dato basta cambiare questa riga
typedef Point2D Node;

typedef struct LinkedList {
	Node node;
	struct LinkedList* next;
} LinkedList;

int readPoints(LinkedList**, const int, const char*);
void printPoints(const LinkedList*, const char*);
void freeList(LinkedList*);

#endif
