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

void
countOccurences(char *input, int *table, int tableSize)
{
	char *token = strtok(input, "\n");

	while (token != NULL) {
		int index = strtol(token, nullptr, 10);
		assert(index < tableSize);
		table[index]++;
		
	    token = strtok(NULL, "\n");
	}
}

int
findMinIndex(int *table, int N)
{
	// we ignore items with a value of 0
	bool foundAny = false;
	int ret = 0;
	for (int i=0; i<N; i++) {
		if (table[i] == 0)
			continue;
		if (!foundAny) {
			ret = i;
			foundAny = true;
		}
		if (foundAny && table[i] < table[ret])
			ret = i;
	}
	return ret;
}

int
main()
{
	int table[1000] = {0};

	char *input = readInput("input.txt");

	countOccurences(input, table, 1000);

	int result = 1;
	for (int i=0; i<3; i++) {
		int minIndex = findMinIndex(table, 1000);
		printf("In bottom 3: %d\n", minIndex);
		result *= minIndex;
		table[minIndex] = 0;
	}
	printf("Result: %d\n", result);
}
