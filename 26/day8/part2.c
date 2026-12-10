#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>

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
	ret.passwordStart--; // 1-index to 0-index
	fgets(input, 64, file);
	sscanf(input, "Password length: %d", &ret.passwordLength);

	return ret;
}

char
determineChar(uint64_t position, struct Input input)
{
	if (position < strlen(input.seed))
		return input.seed[position];

	// determine in which step the position was added
	// using the fact that after step n, the length of the string is strlen(input.seed) + T(n), where T is the nth triangle number
	uint64_t step = ceil( -0.5 + sqrt( 0.25 + 2*(round(1 + position - strlen(input.seed)) ) ) );

	// from which position was this position copied?
	uint64_t prevPosition = step + (step*(step+1))/2 - (position - strlen(input.seed)) - 2;
	//printf("%d: %d\n", position, prevPosition);

	return determineChar(prevPosition, input);
}

int
main()
{
	struct Input input = readInput("input.txt");
	printf("Input: %s, %d, %d\n", input.seed, input.passwordStart, input.passwordLength);

	char *password = calloc(input.passwordLength + 1, sizeof(char));

	uint64_t offset = 100'000'000'000'000;

	for (int i=0; i < input.passwordLength; i++)
		password[i] = determineChar(input.passwordStart+i+offset, input);

	printf("Password: %s\n", password);

	return 0;
}
