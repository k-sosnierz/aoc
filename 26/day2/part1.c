#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>

char*
readInput(char *fileName)
{
	FILE *fp = fopen(fileName, "r");
	if(!fp) {
		perror(fileName);
		exit(1);
	}
	
	fseek(fp, 0L, SEEK_END);
	int size = ftell(fp);
	rewind(fp);
	
	char *buffer = malloc(size+1);
	if(!buffer) {
		perror("malloc fail");
		exit(1);
	}
	
	if(1!=fread(buffer, size, 1, fp)) {
		perror("read fail");
		exit(1);
	}

	fclose(fp);
	return buffer;
}

int
colorToOffset(char c)
{
	switch (c) {
		case 'r':
			return 0;
		case 'o':
			return 1;
		case 'y':
			return 2;
		case 'g':
			return 3;
		case 'b':
			return 4;
		case 'v':
			return 5;
		default:
			printf("invalid waypoint: %c\n", c);
			exit(1);
	};
}

int
main()
{
	char *program = readInput("input.txt");

	// position mod 6 == the current color

	int position = 0;

	for (char *c=program; *c != '\n'; c++) {
		int offset = colorToOffset(*c);
		if (offset <= (position % 6))
			position += 6;
		position += offset - (position % 6);
	}

	printf("Traveled: %d\n", position);
}
