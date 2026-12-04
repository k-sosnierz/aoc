#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#include <string.h>

// https://adventofcode.com/2025/day/4

char *fileName = "input.txt";

const char colors[6] = {'r', 'o', 'y', 'g', 'b', 'v'};

struct Line {
	char code[9];
	uint8_t len;
	struct Line *next; // linked list
};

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

uint8_t
colorToOffset(char color)
{
	switch (color) {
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
			printf("Invalid color: %c\n", color);
			exit(1);
	};
}

struct Line*
parse(const char *fileName)
{
	FILE *file = fopen(fileName, "r");
	if (file == NULL) {
		perror("fopen failed");
		exit(1);
	}

	struct Line *ptr = err_malloc(sizeof(struct Line), "malloc in parse init fail");
	struct Line *head = ptr;
	bool first = true;

	char buf[1024] = {0};
	while (fgets(buf, 1024, file)) {
		if (first)
			first = false;
		else
			ptr = ptr->next;

		int bufLen = strlen(buf);
		ptr->len = bufLen-1;
		strncpy(ptr->code, buf, bufLen-1); // drop \n
		ptr->next = err_malloc(sizeof(struct Line), "struct malloc in parse loop fail");
	}

	free(ptr->next);
	ptr->next = NULL;

	return head;
}

void
// basically a counter, rb -> rv, rv -> gr
advanceSubstr(char *substr, uint8_t len)
{
	for (int8_t i = len-1; i >= 0; i--) {
		if (substr[i] == colors[5]) {
			substr[i] = colors[0];
		} else {
			substr[i] = colors[colorToOffset(substr[i])+1];
			break;
		}
	}
}

bool
substrFits(char *substring, uint8_t substrLen, char *string, uint8_t strLen)
{
	for (uint8_t i = 0; i < strLen; i++)
		if ((string[i] != '?') && (string[i] != substring[i % substrLen]))
			return false;

	return true;
}

int
ipow(int in, int exp)
{
	int ret = 1;
	for (;;)
	{
		if (exp & 1)
			ret *= in;
		exp >>= 1;
		if (!exp)
			break;
		in *= in;
	}
	return ret;
}

int
analyzeLine(struct Line* line)
{
	// trim trailing question marks
	for (uint8_t i = line->len-1; line->code[i] == '?' && i >= 0; i--)
		line->code[i] = '\0';
	line->len = strlen(line->code);
	if (line->len == 0) // all question marks
		return 1;

	// try all combinations
	for (uint8_t substringLength = 1; substringLength <= line->len; substringLength++) {
		char substring[8] = "rrrrrrrr";
		substring[substringLength] = '\0';

		int combinations = ipow(6, substringLength);
		for (int i=0; i<combinations; i++) {
			if (substrFits(substring, substringLength, line->code, line->len))
				return substringLength;
			advanceSubstr(substring, substringLength);
		}
	}
	
	printf("no valid substring found for %s\n", line->code);
	return 999;
}

int
main()
{
	int sum = 0;
	struct Line *input = parse(fileName);

	for (struct Line *ptr = input; ptr != nullptr; ptr = ptr->next)
		sum += analyzeLine(ptr);

	printf("The total number of required instructions is %d\n", sum);
	return 0;
}
