#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

struct Vec2
{
	int x;
	int y;
};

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
	//printf("Pushed %d\n", value);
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
	//printf("Popped %d\n", ret);
	struct Queue *next = (*ptr)->next;
	free(*ptr);
	*ptr = next;
	return ret;
};

void
clearQueue(struct Queue *queue)
{
	if (queue == nullptr) return;
	do {
		struct Queue *next = queue->next;
		free(queue);
		queue = next;
		if (queue == nullptr) return;
	} while (queue->next != nullptr);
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
findDistance(int l, int r, struct Node *nodes)
{
	int distance[2027];
	for (int i=0; i<2027; i++)
		distance[i] = -1;

	struct Queue *queue = nullptr;

	push(&queue, l);
	distance[l] = 0;

	int n = l;

	while (n != r) {
		n = pop(&queue);
		for (int i=0; i < nodes[n].connectionCount; i++) {
			int neighbor = nodes[n].connections[i];
			if (distance[neighbor] == -1) {
				push(&queue, neighbor);
				distance[neighbor] = distance[n] + 1;
			}
		}
	}

	clearQueue(queue);

	return distance[n];
}

struct Vec2
determinePoint(int point, struct Vec2 *points, bool *pointKnown, struct Node *nodes)
{
	int distances[2027];

	// all coordinates that are the given distance away from point 1
	distances[1] = findDistance(1, point, nodes);
	int candidatesCount = distances[1] * 4;
	struct Vec2 *candidates = calloc(candidatesCount, sizeof(struct Vec2));

	int j = 0;
	for (int dy = -distances[1]; dy <= distances[1]; dy++) {
		if (abs(dy) == distances[1]) {
			candidates[j].x = points[1].x;
			candidates[j].y = points[1].y + dy;
			j++;
		} else {
			candidates[j].x = points[1].x - (distances[1] - abs(dy));
			candidates[j].y = points[1].y + dy;
			j++;
			candidates[j].x = points[1].x + (distances[1] - abs(dy));
			candidates[j].y = points[1].y + dy;
			j++;
		}
	}

	// triangulate by removing candidates that don't fit the other known points
	for (int p=2; p <= 1680; p++) {
		if (candidatesCount == 1)
			break;
		if (!pointKnown[p])
			continue;
		distances[p] = findDistance(p, point, nodes);
		for (int c=0; c < candidatesCount; c++) {
			int check = abs(points[p].x - candidates[c].x) + abs(points[p].y - candidates[c].y);
			if (check != distances[p]) { // point invalid
				candidatesCount--;
				memmove(&candidates[c], &candidates[c+1], sizeof(struct Vec2)*(candidatesCount-c));
				c--;
			}
		}
	}

	//printf("Candidates for point %d: %d\n", point, candidatesCount);
	if (candidatesCount == 1) {
		struct Vec2 ret = {candidates[0].x, candidates[0].y};
		free(candidates);
		pointKnown[point] = true;
		//printf("Determined point %d\n", point);
		return ret;
	} else {
		struct Vec2 ret = {-1,-1};
		free(candidates);
		return ret;
	}
}

int
main()
{
	struct Node *nodes = readInput("input.txt");

	struct Vec2 points[2027] = { {0,0}, {47,30}, {29,59}, {56,35} };
	bool pointKnown[2027] = {false, true, true, true};

	struct Vec2 coords = {-1,-1}; // initialize to invalid

	while (coords.x == -1 && coords.y == -1) {
		for (int p=4; p<=1680; p++)
			if (!pointKnown[p])
				points[p] = determinePoint(p, points, pointKnown, nodes);
		coords = determinePoint(2026, points, pointKnown, nodes);
	}

	printf("Coordinates of point 2026: {%d,%d}\n", coords.x, coords.y);

	return 0;
}
