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
	};
	return ret;
}

bool
treeAt(struct CharGrid grid, int x, int y)
{
	return (grid.data[x+y*grid.width] == '#');
}

int
main()
{
	struct CharGrid grid = readInput(fileName);
	
	int maxSquareSide = ( grid.width < grid.height ? grid.width : grid.height );

	int squaresFound = 0;

	for (int squareSide = 1; squareSide <= maxSquareSide; squareSide++) {
		for (int x=0; x < (grid.width - squareSide); x++) {
			for (int y=0; y < (grid.height - squareSide); y++) {
				if (!treeAt(grid, x, y))
					continue;
				if (!treeAt(grid, x+squareSide, y))
					continue;
				if (!treeAt(grid, x, y+squareSide))
					continue;
				if (!treeAt(grid, x+squareSide, y+squareSide))
					continue;
				squaresFound++;
			}
		}
	}

	printf("Squares found: %d\n", squaresFound);

	return 0;
}
