#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>

const char colors[6] = {'r', 'o', 'y', 'g', 'b', 'v'};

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
	for (int i=0; i<6; i++)
		if (c == colors[i])
			return i;
	printf("invalid waypoint: %c\n", c);
	exit(1);
}

int
countCharacter(char c, char *text)
{
	int ret = 0;
	for (char *c2 = text; *c2 != '\n'; c2++)
		if (c == *c2)
			ret++;
	return ret;
}

int
main()
{
	char *program = readInput("input.txt");
	int instructions[6] = {0};
	int numInstructions = 0;

	for (int i=0; i<6; i++) {
		instructions[i] = countCharacter(colors[i], program);
		numInstructions += instructions[i];
	}

	// position mod 6 == the current color

	int position = 0;

	for (int i=0; i<numInstructions; i++) {
		for (int j=6; j>0; j--) {
			int nextColor = (position + j) % 6;

			if (instructions[nextColor] > 0) {
				instructions[nextColor]--;
				if (nextColor <= (position % 6))
					position += 6;
				position += nextColor - (position % 6);
				break;
			}
		}
	}

	printf("Traveled: %d\n", position);
}
