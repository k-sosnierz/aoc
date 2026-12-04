#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#include <string.h>

// https://adventofcode.com/2026/day/4

char *fileName = "input.txt";

const char colors[6] = {'r', 'o', 'y', 'g', 'b', 'v'};

struct Line {
	char *code;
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

int
colorToOffset(char color)
{
	for (int i=0; i<6; i++)
		if (colors[i] == color)
			return i;
	printf("Invalid color: %c\n", color);
	exit(1);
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

	char buf[1024] = {0};
	while (fgets(buf, 1024, file)) {
		if (ptr->code != NULL)
			ptr = ptr->next;
		ptr->code = err_malloc(strlen(buf), "string malloc in parse loop fail");
		strncpy(ptr->code, buf, strlen(buf)-1); // drop \n
		ptr->next = err_malloc(sizeof(struct Line), "struct malloc in parse loop fail");
	}

	free(ptr->next);
	ptr->next = NULL;

	return head;
}

void
// basically a counter, rb -> rv, rv -> gr
advanceSubstr(char *substr)
{
	for (int i = strlen(substr)-1; i >= 0; i--) {
		if (substr[i] == colors[5]) {
			substr[i] = colors[0];
		} else { 
			substr[i] = colors[colorToOffset(substr[i])+1];
			break;
		}
	}
}

bool
isSubstrFinal(char *substr)
{
	for (int i = 0; i < strlen(substr); i++)
		if (substr[i] != colors[5])
			return false;
	return true;
}

bool
substrFits(char *substring, char *string)
{
	int substrLength = strlen(substring);

	for (int i = 0; i < strlen(string); i++)
		if ((string[i] != '?') && (string[i] != substring[i % substrLength]))
			return false;

	return true;
}

int
analyzeLine(struct Line* line)
{
	// trim trailing question marks
	for (int i = strlen(line->code)-1; line->code[i] == '?' && i >= 0; i--)
		line->code[i] = '\0';
	if (strlen(line->code) == 0) // all question marks
		return 1;

	// try all combinations
	for (int substringLength = 1; substringLength <= strlen(line->code); substringLength++) {
		char *substring = err_malloc(sizeof(char) * (substringLength+1), "substring alloc fail");
		memset(substring, colors[0], substringLength);
		substring[substringLength] = '\0';

		while (!isSubstrFinal(substring) && !substrFits(substring, line->code))
			advanceSubstr(substring);

		if (substrFits(substring, line->code))
			return substringLength;

		free(substring);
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
