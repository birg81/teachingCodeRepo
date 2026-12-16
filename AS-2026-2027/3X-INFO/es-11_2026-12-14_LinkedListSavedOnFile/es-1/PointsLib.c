#include <stdio.h>
#include <stdlib.h>
#include "PointsLib.h"

// Aggiunge in coda; restituisce 0 se malloc fallisce
static int appendNode(LinkedList** head, LinkedList** tail, const Node* n) {
	LinkedList* newNode = malloc(sizeof(LinkedList));
	if(newNode == NULL)
		return 0;
	newNode->node = *n;
	newNode->next = NULL;
	if(*head == NULL)
		*head = newNode;
	else
		(*tail)->next = newNode;
	*tail = newNode;
	return 1;
}

void printPoints(const LinkedList* pList, const char* fname) {
	FILE* outstream = stdout;
	if(fname != NULL)
		outstream = fopen(fname, "a");
	if(outstream == NULL)
		outstream = stdout;
	for(const LinkedList* cur = pList; cur != NULL; cur = cur->next)
		fprintf(outstream, "%.2f\t%.2f\n", cur->node.x, cur->node.y);
	if(outstream != stdout)
		fclose(outstream);
}

int readPoints(LinkedList** head, const int size, const char* fname) {
	int count = 0;
	LinkedList* tail = NULL;
	Node tmp;
	*head = NULL;
	FILE* f = fopen(fname, "r");
	if(f != NULL) {
		for(count = 0;
			count < size &&
			!feof(f) &&
			fscanf(f, "%lf\t%lf", &tmp.x, &tmp.y) == 2 &&
			appendNode(head, &tail, &tmp);
			count++;
		);
		fclose(f);
	} else {
		int n = 0;
		do {
			printf("Enter the number of points: ");
			scanf("%d", &n);
		} while(n <= 0 || n > size);
		for(int i = 0; i < n; i++) {
			printf("P[%d / %d].x: ", i, n);
			scanf("%lf", &tmp.x);
			printf("P[%d / %d].y: ", i, n);
			scanf("%lf", &tmp.y);
			if(!appendNode(head, &tail, &tmp))
				break;
			count++;
		}
	}
	return count;
}

void freeList(LinkedList* pList) {
	while(pList != NULL) {
		LinkedList* next = pList->next;
		free(pList);
		pList = next;
	}
}
