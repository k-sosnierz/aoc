#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

struct Node
{
	int connectionCount;
	int connections[4];
};

struct Queue
{
	int value;
	struct Queue *next;
};

void*
err_malloc(size_t size, char *err)
{
	void *ret = malloc(size);
	if (ret == NULL) {
		perror(err);
		exit(1);
	}
	return ret;
}

void
push(struct Queue **ptr, int value)
{
	if (*ptr != nullptr) {
		while ((*ptr)->next != nullptr) {
			ptr = &(*ptr)->next;
		}
		ptr = &(*ptr)->next;
	}
	*ptr = malloc(sizeof(struct Queue));
	(*ptr)->value = value;
	(*ptr)->next = nullptr;
	return;
}

int
pop(struct Queue **ptr)
{
	int ret = (*ptr)->value;
	struct Queue *next = (*ptr)->next;
	free(*ptr);
	*ptr = next;
	return ret;
};

void
connect(int idL, int idR, struct Node *nodes)
{
	struct Node *l = &nodes[idL];
	struct Node *r = &nodes[idR];

	// record r in l
	bool rInL = false;
	for (int i=0; i < l->connectionCount; i++) {
		if (l->connections[i] == idR)
			rInL = true;
	}
	if (!rInL) {
		l->connections[l->connectionCount] = idR;
		l->connectionCount++;
	}

	// record l in r
	bool lInR = false;
	for (int i=0; i < r->connectionCount; i++) {
		if (r->connections[i] == idL)
			lInR = true;
	}
	if (!lInR) {
		r->connections[r->connectionCount] = idL;
		r->connectionCount++;
	}
}

struct Node*
readInput(char *fileName)
{
	FILE *file = fopen(fileName, "r");
	if (file == NULL) {
		perror("fopen failed");
		exit(1);
	}

	struct Node *nodes = nullptr;
	int maxNode = 0;

	char *string = err_malloc(sizeof(char)*64000, "malloc in parse init fail");
	memset(string, '\0', 64000);

	char buf[1024] = {0};
	while (fgets(buf, 1024, file)) {
		int nodeL = atoi(buf);
		if (nodeL > maxNode) {
			nodes = realloc(nodes, sizeof(struct Node)*(nodeL+1));
			memset(&nodes[maxNode+1], 0, sizeof(struct Node)*(nodeL-maxNode));
			maxNode = nodeL;
		}
		char *cursor = strtok(buf, "-,");
		while (cursor = strtok(nullptr, ",")) {
			int nodeR = atoi(cursor);
			if (nodeR > maxNode) {
				nodes = realloc(nodes, sizeof(struct Node)*(nodeR+1));
				memset(&nodes[maxNode+1], 0, sizeof(struct Node)*(nodeR-maxNode));
				maxNode = nodeR;
			}
			connect(nodeL, nodeR, nodes);
		}
	}

	return nodes;
}

int
main()
{
	struct Node *nodes = readInput("input.txt");

	struct Queue *queue = nullptr;

	bool queued[1681] = {false};
	int queuedCount = 0;

	for (int i=1; i<=1680; i++) {
		if (nodes[i].connectionCount == 2) {
			push(&queue, i);
			queuedCount++;
			queued[i] = true;
		}
	}

	while (queue != nullptr) {
		int n = pop(&queue);
		for (int i=0; i < nodes[n].connectionCount; i++) {
			int neighbor = nodes[n].connections[i];
			if (!queued[neighbor]) {
				push(&queue, neighbor);
				queuedCount++;
				queued[neighbor] = true;
			}
		}
		if (queue == nullptr)
			printf("Middle node: %d\n", n);
	}

	return 0;
}
