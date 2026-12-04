#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#include <string.h>

// https://adventofcode.com/2026/day/4

char *fileName = "input.txt";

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

char*
parse(const char *fileName)
{
	FILE *file = fopen(fileName, "r");
	if (file == NULL) {
		perror("fopen failed");
		exit(1);
	}

	char *string = err_malloc(sizeof(char)*64000, "malloc in parse init fail");
	memset(string, '\0', 64000);

	char buf[1024] = {0};
	while (fgets(buf, 1024, file)) {
		strncat(string, buf, strlen(buf)-1); // drop \n
	}

	return string;
}

int
analyzeLine(char *string)
{
	// trim trailing question marks
	for (int i = strlen(string)-1; string[i] == '?' && i >= 0; i--)
		string[i] = '\0';
	int stringLen = strlen(string);
	if (stringLen == 0) // all question marks
		return 1;
	
	// find a substringLength that lets us avoid collisions
	for (int substringLength = 1; substringLength <= stringLen; substringLength++) {
		char *substring = err_malloc(sizeof(char) * (substringLength+1), "substring alloc fail");
		memset(substring, '?', substringLength);
		substring[substringLength] = '\0';

		bool *setInStone = err_malloc(sizeof(bool) * substringLength, "substring alloc fail");
		memset(setInStone, false, substringLength);
	
		bool solved = true;

		for (int i=0; i<substringLength; i++) {
			for (int j = i; j < stringLen; j += substringLength) {
				if (string[j] == '?') {
					continue;
				}
				if (!setInStone[i]) {
					substring[i] = string[j];
					setInStone[i] = true;
				} else {
					if (substring[i] != string[j]) {
						solved = false;
						break;
					}
				}
			}
		}

		if (solved)
			return substringLength;

		free(substring);
		free(setInStone);
	}
	
	perror("no valid substring found\n");
	exit(1);
}

int
main()
{
	char *string = parse(fileName);

	int sum = analyzeLine(string);

	printf("The total number of required instructions is %d\n", sum);
	return 0;
}
