#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define INPUT_PATH "input/"
#define DEFAULT_FILE "testInput1"

typedef struct
{
	char **buttons;
	int numberOfButtons;
	int dfsCounter;
	bool visited[10000];
} microwave_type;

FILE *openFile(char *fileName)
{
	char filePath[128];

	snprintf(filePath, sizeof(filePath), "%s%s", INPUT_PATH, fileName);
	return fopen(filePath, "r");
}

int decimalToOctal(int decimal)
{
	int octal = 0;
	int multiplier = 1;

	while (decimal > 0)
	{
		octal += (decimal % 8) * multiplier;
		decimal /= 8;
		multiplier *= 10;
	}

	return octal;
}

int buttonPress(int currentNumber, char *button)
{
	int newvalue = 0;
	if (strcmp(button, "bksp") == 0)
	{
		if (currentNumber < 10)
		{
			newvalue = 0;
		}
		else
		{
			newvalue = currentNumber / 10;
		}
	}
	else if (strcmp(button, "oct") == 0)
	{
		newvalue = decimalToOctal(currentNumber);
	}
	else if (button[0] == '*')
	{
		char *factorStr = &(button[1]);
		int factor = atoi(factorStr);
		newvalue = currentNumber * factor;
	}
	else if (button[0] == '/')
	{
		char *factorStr = &(button[1]);
		int denominator = atoi(factorStr);
		newvalue = currentNumber / denominator;
	}
	else if (strstr(button, "->") != NULL)
	{
		char NumberStr[128];
		char value1 = button[0];
		char value2 = button[3];
		snprintf(NumberStr, 128, "%d", currentNumber);
		size_t len = strlen(NumberStr);
		for (size_t i = 0; i < len; i++)
		{
			if (NumberStr[i] == value1)
			{
				NumberStr[i] = value2;
			}
		}
		newvalue = atoi(NumberStr);
	}
	else
	{
		newvalue = (currentNumber * 10) + atoi(button);
	}
	return newvalue;
}

void dfs(int prevAns, int *answerAry, microwave_type *mircowave)
{
	mircowave->dfsCounter++;
	printf("dfs %d\n", mircowave->dfsCounter);
	for (int i = 0; i < mircowave->numberOfButtons; i++)
	{
		int currentAns = buttonPress(prevAns, mircowave->buttons[i]);
		// break if ans is the same or more than 4 digits
		if (currentAns == prevAns || currentAns > 9999)
		{
			continue;
		}
		if(mircowave->visited[currentAns])
		{
			continue;
		}
		mircowave->visited[currentAns] = true;

		dfs(currentAns, answerAry, mircowave);

	}
}

int main(int argc, char *argv[])
{
	printf("Day 05\nPart 2!\n");
	microwave_type microwave =
			{
					.buttons = NULL,
					.numberOfButtons = 0,
					.dfsCounter = 0,
					.visited = {0}};

	(void)argv;
	char *fileName = DEFAULT_FILE;

	for (int i = 1; i < argc; i++)
	{
		printf("Argv %d: %s\n", i, argv[i]);
		if (i == 1)
		{
			fileName = argv[i];
			printf("file selected: %s\n", fileName);
		}
	}

	// Open file
	FILE *file = openFile(fileName);
	if (file == NULL)
	{
		printf("failed to load %s\n", fileName);
		fclose(file);
		return 1;
	}
	else
	{
		printf("Successfully loaded %s\n", fileName);
	}

	// get buttons
	char str[128];
	fgets(str, 128, file);
	fclose(file);
	char *start = str;

	while ((start = strchr(start, '[')) != NULL)
	{
		char *end = strchr(start, ']');

		if (end == NULL)
			break;

		size_t len = end - start - 1;

		char *token = malloc(len + 1);

		memcpy(token, start + 1, len);
		token[len] = '\0';

		char **temp = realloc(microwave.buttons, (microwave.numberOfButtons + 1) * sizeof(char *));

		microwave.buttons = temp;

		start = end + 1;
		microwave.buttons[microwave.numberOfButtons] = token;
		microwave.numberOfButtons++;
		printf("Button [%d]: %s\n", microwave.numberOfButtons, token);
	}

	// We have a list of all buttons
	// Depth first search append answer at every step screen for duplicates at every append
	// stop if value did non change or digits > 4
	microwave.visited[0] = true;
	dfs(0, NULL, &microwave);

	int ans = 0;
	for (size_t i = 0; i < 10000; i++)
	{
		if(microwave.visited[i])
		{
			printf("%d\n", i);
			ans += i;
		}
	}
	printf("ans %d\n", ans);

	printf("Done!\n");
	return 0;
}
