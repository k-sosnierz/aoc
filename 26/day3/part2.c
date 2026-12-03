#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <ctype.h>

// https://adventofcode.com/2026/day/3

char* fileName = "input.txt";

struct CharGrid {
	char *data;
	size_t width;
	size_t height;
	size_t maxDim;
};

struct CharGrid
readInput(char *fileName)
{
	FILE* file = fopen(fileName, "r");
	if (file == NULL) {
		perror(fileName);
		exit(1);
	}

	char line[256] = {};
	fgets(line, 256, file);
	rewind(file);

	int noCols = strcspn(line, "\n");

	char *grid = nullptr;
	int noRows = 0;
	
	while (fgets(line, 256, file)) {
		noRows++;
		grid = realloc(grid, noRows*noCols*sizeof(char));
		memcpy(&grid[(noRows-1)*noCols], line, noCols);
	}

	struct CharGrid ret = {
		.data = grid,
		.height = noRows,
		.width = noCols,
		.maxDim = ( noCols > noRows ? noCols : noRows )
	};
	return ret;
}

bool
treeAt(struct CharGrid grid, int x, int y)
{
	if (x < 0 || x >= grid.width)
		return false;
	if (y < 0 || y >= grid.height)
		return false;
	return (grid.data[x+y*grid.width] == '#');
}

int
seekSquaresAround(struct CharGrid grid, int x, int y)
{
	int squares = 0;
	// let's scan a rectangle below the point
	// if we find another tree, take the vector between them,
	// rotate it and use it to check if the first and second tree
	// are one side of a square
	for (int dx=0; dx < grid.maxDim; dx++) {
		for (int dy=1; dy < grid.maxDim; dy++) {
			if (treeAt(grid, x+dx, y+dy)) { 
				// check if a side exists
				if (treeAt(grid, x+dy, y-dx) && treeAt(grid, x+dx+dy, y+dy-dx))
					squares++;
			}
		}
	}
	return squares;
}

int
main()
{
	struct CharGrid grid = readInput(fileName);
	

	int squaresFound = 0;

	for (int x=0; x < grid.width; x++) {
		for (int y=0; y < grid.height; y++) {
			if (treeAt(grid, x, y))
				squaresFound += seekSquaresAround(grid, x, y);
		}
	}

	printf("Squares found: %d\n", squaresFound);

	return 0;
}
