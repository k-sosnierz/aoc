#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

struct Input
{
	char seed[16];
	int passwordStart;
	int passwordLength;
};

struct Input
readInput(char *fileName)
{
	FILE* file = fopen(fileName, "r");
	if (file == NULL) {
		perror(fileName);
		exit(1);
	}

	struct Input ret = {};

	char input[64] = {};
	fgets(input, 64, file);
	sscanf(input, "Seed: %s", ret.seed);
	fgets(input, 64, file);
	sscanf(input, "Password start: %d", &ret.passwordStart);
	fgets(input, 64, file);
	sscanf(input, "Password length: %d", &ret.passwordLength);

	return ret;
}

void
reverseString(char *string)
{
	int len = strlen(string);
	for (int i=0; i < len/2; i++) {
		char tmp = string[i];
		string[i] = string[len-1-i];
		string[len-1-i] = tmp;
	}
}

int
main()
{
	struct Input input = readInput("input.txt");
	printf("Input: %s, %d, %d\n", input.seed, input.passwordStart, input.passwordLength);

	char *string = calloc(input.passwordStart + input.passwordLength, sizeof(char));
	memcpy(string, input.seed, strlen(input.seed) * sizeof(char));

	for (int i=0; strlen(string) < input.passwordStart + input.passwordLength; i++) {
		char *addition = strndup(&string[i], i+1);
		reverseString(addition);
		strcat(string, addition);
		free(addition);

		printf("Step %d:\n%s\n", i+1, string);
	}

	char *password = strndup(&string[input.passwordStart-1], input.passwordLength);
	printf("Password: %s\n", password);

	return 0;
}
