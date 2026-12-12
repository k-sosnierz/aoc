#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

struct Vec2
{
	double x;
	double y;
};

enum RuleType
{
	KNOWN,
	OFFSET,
	BETWEEN
};

struct Rule
{
	enum RuleType type;
	char x[8];
	char y[8];
	char z[8];
	struct Location *xp, *yp, *zp;
	union {
		// KNOWN
		struct Vec2 coords; // x == coords

		// OFFSET
		struct Vec2 offset; // y == x + offset

		// BETWEEN
		// z == (x + y) / 2
	};
};

struct Location
{
	char name[8];
	struct Vec2 coords;
	bool pinned;
};

struct Input
{
	struct Location *locations; // we'll store em alphabetically so we can bsearch
	int locationCount;
	struct Rule *rules;
	int ruleCount;
};

struct Rule
readRule(char *string)
{
	struct Rule ret = {};
	int chars = 0;
	char name[64] = {'\0'};
	if (sscanf(string, "%s is at %lf,%lf%n", &ret.x, &ret.coords.x, &ret.coords.y, &chars) == 3) {
		ret.type = KNOWN;
		return ret;
	}
	if (sscanf(string, "%s is %lf,%lf from %s%n", &ret.y, &ret.offset.x, &ret.offset.y, &ret.x, &chars) == 4) {
		ret.type = OFFSET;
		return ret;
	}
	if (sscanf(string, "%s is between %s and %s%n", &ret.z, &ret.x, &ret.y, &chars) == 3) {
		ret.type = BETWEEN;
		return ret;
	}
	printf("Failed to interpret location: %s", string);
	exit(1);
}

int
compareLocationNames(const void *l, const void *r)
{
	char *ll = (char*)l;
	char *lr = (char*)r;
	return strcmp(ll, lr);
}

void
recordLocation(char *name, struct Vec2 coords, struct Input *input, bool pinned)
{
	for (int i=0; i < input->locationCount; i++)
		if (strcmp(name, input->locations[i].name) == 0)
			return;

	input->locationCount++;
	input->locations = realloc(input->locations, input->locationCount*sizeof(struct Location));
	memcpy(input->locations[input->locationCount-1].name, name, 8*sizeof(char));
	input->locations[input->locationCount-1].coords = coords;
	input->locations[input->locationCount-1].pinned = pinned;
	return;
}

struct Location *
findLocation(char *name, struct Input input)
{
	struct Location *location = bsearch(name, input.locations, input.locationCount, sizeof(struct Location), compareLocationNames);
	return location;
}

struct Input
readInput(char *fileName)
{
	FILE* file = fopen(fileName, "r");
	if (file == NULL) {
		perror(fileName);
		exit(1);
	}

	struct Input ret = {
		.ruleCount = 0,
		.rules = nullptr,
		.locationCount = 0,
		.locations = nullptr
	};

	char input[64] = {};
	while (fgets(input, 64, file)) {
		struct Rule rule = readRule(input);
		ret.ruleCount++;
		ret.rules = realloc(ret.rules, ret.ruleCount*sizeof(struct Rule));
		ret.rules[ret.ruleCount-1] = rule;
	}

	for (int r=0; r < ret.ruleCount; r++) {
		struct Rule rule = ret.rules[r];
		struct Vec2 defaultCoords = {10000, 10000};
		switch (rule.type) {
			case KNOWN:
				recordLocation(rule.x, rule.coords, &ret, true);
				break;
			case OFFSET:
				recordLocation(rule.x, defaultCoords, &ret, false);
				recordLocation(rule.y, defaultCoords, &ret, false);
				break;
			case BETWEEN:
				recordLocation(rule.x, defaultCoords, &ret, false);
				recordLocation(rule.y, defaultCoords, &ret, false);
				recordLocation(rule.z, defaultCoords, &ret, false);
				break;
		}
	}

	// sort alphabetically
	qsort(ret.locations, ret.locationCount, sizeof(struct Location), compareLocationNames);

	// make shortcuts to avoid searching later
	for (int r=0; r < ret.ruleCount; r++) {
		struct Rule *rule = &ret.rules[r];
		switch (rule->type) {
			case KNOWN:
				rule->xp = findLocation(rule->x, ret);
				break;
			case OFFSET:
				rule->xp = findLocation(rule->x, ret);
				rule->yp = findLocation(rule->y, ret);
				break;
			case BETWEEN:
				rule->xp = findLocation(rule->x, ret);
				rule->yp = findLocation(rule->y, ret);
				rule->zp = findLocation(rule->z, ret);
				break;
		}
	}

	return ret;
}

void
enforceRule(struct Rule rule, struct Input input)
{
	struct Location *x, *y, *z;
	struct Vec2 error;
	double factor = 1.5; // overrelaxation
	switch (rule.type) {
		case KNOWN:
			x = rule.xp;
			x->coords = rule.coords;
			x->pinned = true;
			return;
		case OFFSET:
			x = rule.xp;
			y = rule.yp;
			error.x = (y->coords.x - x->coords.x) - rule.offset.x; error.x *= factor;
			error.y = (y->coords.y - x->coords.y) - rule.offset.y; error.y *= factor;
			if (!x->pinned && !y->pinned) {
				x->coords = (struct Vec2){x->coords.x + 0.5*error.x, x->coords.y + 0.5*error.y};
				y->coords = (struct Vec2){y->coords.x - 0.5*error.x, y->coords.y - 0.5*error.y};
			} else if (x->pinned && y->pinned) {
				return;
			} else if (x->pinned) {
				y->coords = (struct Vec2){y->coords.x - error.x, y->coords.y - error.y};
			} else if (y->pinned) {
				x->coords = (struct Vec2){x->coords.x + error.x, x->coords.y + error.y};
			}
			return;
		case BETWEEN:
			x = rule.xp;
			y = rule.yp;
			z = rule.zp;
			error.x = 2 * z->coords.x - x->coords.x - y->coords.x; error.x *= factor;
			error.y = 2 * z->coords.y - x->coords.y - y->coords.y; error.y *= factor;
			if (!z->pinned)
				z->coords = (struct Vec2){z->coords.x - (2./6.)*error.x, z->coords.y - (2./6.)*error.y};
			if (!x->pinned)
				x->coords = (struct Vec2){x->coords.x + (1./6.)*error.x, x->coords.y + (1./6.)*error.y};
			if (!y->pinned)
				y->coords = (struct Vec2){y->coords.x + (1./6.)*error.x, y->coords.y + (1./6.)*error.y};
			return;
	};
}

double
calculateGlobalDeviation(struct Input input)
{
	double ret = 0;
	for (int i=0; i < input.ruleCount; i++) {
		struct Rule rule = input.rules[i];
		struct Location *x, *y, *z;
		struct Vec2 error;
		switch (rule.type) {
			case KNOWN:
				x = rule.xp;
				error.x = x->coords.x - rule.coords.x;
				error.y = x->coords.y - rule.coords.y;
				break;
			case OFFSET:
				x = rule.xp;
				y = rule.yp;
				error.x = (y->coords.x - x->coords.x) - rule.offset.x;
				error.y = (y->coords.y - x->coords.y) - rule.offset.y;
				break;
			case BETWEEN:
				x = rule.xp;
				y = rule.yp;
				z = rule.zp;
				error.x = 2 * z->coords.x - x->coords.x - y->coords.x;
				error.y = 2 * z->coords.y - x->coords.y - y->coords.y;
				break;
		};
		ret += fabs(error.x) + fabs(error.y);
	}
	return ret;
}

int
main()
{
	struct Input input = readInput("input.txt");

	struct Location *x = findLocation("X", input);

	double deviation = calculateGlobalDeviation(input);

	while (true) { // CTRL + C when it gets close enough :D
		for (int i=0; i<100; i++) {
			for (int r=0; r < input.ruleCount; r++)
				enforceRule(input.rules[r], input);
		}

		printf("Deviation: %lf\n", calculateGlobalDeviation(input));
		printf("Coordinates: {%d,%d}\n", (int)round(x->coords.x), (int)round(x->coords.y));
	}

	return 0;
}
