#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

enum ButtonType
{
	APPEND_BUTTON,
	MULTIPLY_BUTTON,
	DIVIDE_BUTTON,
	REPLACE_BUTTON,
	OCTAL_BUTTON,
	BKSP_BUTTON
};

struct Button
{
	enum ButtonType type;
	int a;
	int b;
};

struct Microwave
{
	int buttonCount;
	struct Button *buttons;
};

struct Record
{
	int value;
	struct Record *next;
};

void
recordDistinctValue(int value, struct Record **ptr)
{
	if (*ptr != nullptr) {
		while ((*ptr)->next != nullptr) {
			if ((*ptr)->value == value) // we only want distinct values recorder
				return;
			ptr = &(*ptr)->next;
		}
		if ((*ptr)->value == value)
			return;
		ptr = &(*ptr)->next;
	}
	*ptr = malloc(sizeof(struct Record));
	(*ptr)->value = value;
	//printf("Recorded %d\n", value);
	(*ptr)->next = nullptr;
	return;
}

int
sumOfRecord(struct Record *ptr)
{
	int ret = 0;
	while (ptr != nullptr) {
		ret += ptr->value;
		ptr = ptr->next;
	}
	return ret;
}

struct Button
readButton(char *string)
{
	struct Button ret = {};
	int chars = 0;
	//printf("%s\n", string);
	if (sscanf(string, "\[%d]%n", &ret.a, &chars) == 1 && chars == 3) {
		ret.type = APPEND_BUTTON;
		return ret;
	}
	if (sscanf(string, "\[*%d]%n", &ret.a, &chars) == 1 && chars == 4) {
		ret.type = MULTIPLY_BUTTON;
		return ret;
	}
	if (sscanf(string, "\[/%d]%n", &ret.a, &chars) == 1 && chars == 4) {
		ret.type = DIVIDE_BUTTON;
		return ret;
	}
	if (sscanf(string, "\[%d->%d]%n", &ret.a, &ret.b, &chars) == 2 && chars == 6) {
		ret.type = REPLACE_BUTTON;
		return ret;
	}
	if (strcmp(string, "[oct]") == 0) {
		ret.type = OCTAL_BUTTON;
		return ret;
	}
	if (strcmp(string, "[bksp]") == 0) {
		ret.type = BKSP_BUTTON;
		return ret;
	}
	perror("WTF");
}

void
printButton(struct Button button)
{
	char *names[] = {
		"APPEND_BUTTON",
		"MULTIPLY_BUTTON",
		"DIVIDE_BUTTON",
		"REPLACE_BUTTON",
		"OCTAL_BUTTON",
		"BKSP_BUTTON"
	};
	printf("%s: %d, %d\n", names[button.type], button.a, button.b);
}

struct Microwave
readInput(char *fileName)
{
	FILE* file = fopen(fileName, "r");
	if (file == NULL) {
		perror(fileName);
		exit(1);
	}

	char input[256] = {};
	fgets(input, 256, file);

	struct Microwave ret = {
		.buttonCount = 0,
		.buttons = nullptr
	};

	char *cursor = strtok(input, " \n");
	if (cursor == nullptr) {
		perror("empty input");
		exit(1);
	}

	do {
		ret.buttonCount++;
		ret.buttons = realloc(ret.buttons, ret.buttonCount*sizeof(struct Button));
		ret.buttons[ret.buttonCount-1] = readButton(cursor);
		//printButton(readButton(cursor));
	} while (cursor = strtok(nullptr, " \n"));

	return ret;
}

int
pushButton(struct Button button, int value)
{
	char buf[16] = {0};
	switch (button.type) {
		case APPEND_BUTTON:
			return value*10 + button.a;
		case MULTIPLY_BUTTON:
			return value * button.a;
		case DIVIDE_BUTTON:
			return value / button.a;
		case REPLACE_BUTTON:
			sprintf(buf, "%d", value);
			for (char *c = buf; *c != '\0'; c++)
				if (*c == '0' + button.a)
					*c = '0' + button.b;
			return atoi(buf);
		case OCTAL_BUTTON:
			sprintf(buf, "%o", value);
			int ret;
			sscanf(buf, "%d", &ret);
			return ret;
		case BKSP_BUTTON:
			return value / 10;
	};
}

int
main()
{
	struct Microwave mike = readInput("input.txt");

	struct Record *record = nullptr;

	for (int stepCount = 1; stepCount <= 3; stepCount++) {
		//printf("\n\n\n%d STEPS\n\n", stepCount);
		int *counters = calloc(stepCount, sizeof(int));
		for (int i=0; i < lround(pow(mike.buttonCount, stepCount)); i++) {
			/*
			printf("Value of counters: ");
			for (int j=0; j < stepCount; j++)
				printf(" %d ", counters[j]);
			printf("\n");
			*/
			int value = 0;
			//printf("\n\nCombination %d:\n", i);
			for (int step = 0; step < stepCount; step++) {
				value = pushButton(mike.buttons[counters[step]], value);
				//printButton(mike.buttons[counters[step]]);
				//printf("Value: %d\n", value);
			}
			recordDistinctValue(value, &record);
			// increment counter
			counters[0]++;
			for (int j=0; j<stepCount; j++) {
				if (counters[j] == mike.buttonCount) {
					counters[j] = 0;
					counters[j+1]++;
				}
			}
		}
		free(counters);
	}
	
	printf("Sum of numbers reachable with 3 steps: %d\n", sumOfRecord(record));

	return 0;
}
