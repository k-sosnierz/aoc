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

struct Queue
{
	int value;
	struct Queue *next;
};

void
push(struct Queue **ptr, int value)
{
	if (*ptr != nullptr) {
		while ((*ptr)->next != nullptr) {
			ptr = &(*ptr)->next;
		}
		ptr = &(*ptr)->next;
	}
	*ptr = malloc(sizeof(struct Queue));
	(*ptr)->value = value;
	(*ptr)->next = nullptr;
	return;
}

int
pop(struct Queue **ptr)
{
	int ret = (*ptr)->value;
	struct Queue *next = (*ptr)->next;
	free(*ptr);
	*ptr = next;
	return ret;
}

struct Button
readButton(char *string)
{
	struct Button ret = {};
	int chars = 0;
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
safePushButton(struct Button button, int value)
{
	if (pushButton(button, value) < 10000)
		return pushButton(button, value);
	else
		return value;
}

int
main()
{
	struct Microwave mike = readInput("input.txt");

	struct Queue *queue = nullptr;

	bool encountered[10000] = {false};
	push(&queue, 0);
	encountered[0] = true;

	int sum = 0;

	while (queue != nullptr) {
		int value = pop(&queue);
		for (int i=0; i < mike.buttonCount; i++) {
			int newValue = safePushButton(mike.buttons[i], value);
			if (!encountered[newValue]) {
				sum += newValue;
				push(&queue, newValue);
				encountered[newValue] = true;
			}
		}
	}

	printf("Sum of all numbers reachable: %d\n", sum);

	return 0;
}
