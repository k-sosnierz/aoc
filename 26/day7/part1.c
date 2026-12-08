#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

struct Vec2
{
	int x;
	int y;
};

enum LocationType
{
	KNOWN,
	OFFSET,
	BETWEEN
};

struct Location
{
	char name[8];
	enum LocationType type;
	union {
		// KNOWN
		struct Vec2 coords;

		// OFFSET
		struct { 
			char waypointName[8];
			struct Vec2 offset;
		};

		// BETWEEN
		struct { 
			char aName[8];
			char bName[8];
		};
	};
};

struct Locations
{
	struct Location *table; // we'll store em alphabetically so we can bsearch
	int count;
};

struct Location
readLocation(char *string)
{
	struct Location ret = {};
	int chars = 0;
	char name[64] = {'\0'};
	if (sscanf(string, "%s is at %d,%d%n", &ret.name, &ret.coords.x, &ret.coords.y, &chars) == 3) {
		ret.type = KNOWN;
		return ret;
	}
	if (sscanf(string, "%s is %d,%d from %s%n", &ret.name, &ret.offset.x, &ret.offset.y, &ret.waypointName, &chars) == 4) {
		ret.type = OFFSET;
		return ret;
	}
	if (sscanf(string, "%s is between %s and %s%n", &ret.name, &ret.aName, &ret.bName, &chars) == 3) {
		ret.type = BETWEEN;
		return ret;
	}
	printf("Failed to interpret location: %s", string);
	exit(1);
}

/*
void
printLocation(struct Location location)
{
	char *names[] = {
		"APPEND_BUTTON",
		"MULTIPLY_BUTTON",
		"DIVIDE_BUTTON",
		"REPLACE_BUTTON",
		"OCTAL_BUTTON",
		"BKSP_BUTTON"
	};
	printf("%s: %d, %d\n", names[button.type], button.a, button.b);
}
*/


int
compareLocationNames(const void *l, const void *r)
{
	char *ll = (char*)l;
	char *lr = (char*)r;
	return strcmp(ll, lr);
}

struct Locations
readInput(char *fileName)
{
	FILE* file = fopen(fileName, "r");
	if (file == NULL) {
		perror(fileName);
		exit(1);
	}

	struct Locations ret = {
		.count = 0,
		.table = nullptr
	};

	char input[64] = {};
	while (fgets(input, 64, file)) {
		struct Location location = readLocation(input);
		ret.count++;
		ret.table = realloc(ret.table, ret.count*sizeof(struct Location));
		ret.table[ret.count-1] = location;
	}

	// sort alphabetically
	qsort(ret.table, ret.count, sizeof(struct Location), compareLocationNames);

	return ret;
}


struct Location
findLocation(char *name, struct Locations locations)
{
	struct Location *location = bsearch(name, locations.table, locations.count, sizeof(struct Location), compareLocationNames);
	return *location;
}

struct Vec2
determineLocationCoords(char *name, struct Locations locations)
{
	struct Vec2 ret = {0};
	struct Location location = findLocation(name, locations);
	switch (location.type) {
		case KNOWN:
			return location.coords;
		case OFFSET:
			ret = determineLocationCoords(findLocation(location.waypointName, locations).name, locations);
			ret.x += location.offset.x;
			ret.y += location.offset.y;
			return ret;
		case BETWEEN:
			struct Vec2 a = determineLocationCoords(findLocation(location.aName, locations).name, locations);
			struct Vec2 b = determineLocationCoords(findLocation(location.bName, locations).name, locations);
			ret.x = (a.x + b.x) / 2;
			ret.y = (a.y + b.y) / 2;
			return ret;
	};
}

int
main()
{
	struct Locations locations = readInput("input.txt");

	struct Vec2 shovelCoords = determineLocationCoords("SHOVEL", locations);
	printf("Coordinates: {%d,%d}\n", shovelCoords.x, shovelCoords.y);

	return 0;
}
