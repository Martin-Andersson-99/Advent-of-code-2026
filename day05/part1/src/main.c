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
	// int array?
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

int removeDuplicates(int arr[], int size)
{
	int newSize = 0;

	for (int i = 0; i < size; i++)
	{
		bool duplicate = false;

		for (int j = 0; j < newSize; j++)
		{
			if (arr[i] == arr[j])
			{
				duplicate = true;
				break;
			}
		}

		if (!duplicate)
		{
			arr[newSize] = arr[i];
			newSize++;
		}
	}

	return newSize;
}

int main(int argc, char *argv[])
{
	printf("Day 05\nPart 1!\n");
	microwave_type microwave =
			{
					.buttons = NULL,
					.numberOfButtons = 0};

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
	// function to evaluate a button press on a number
	int capacity = 16;
	int *answers = malloc(capacity * sizeof(int));
	int index = 0;
	for (size_t a = 0; a < (size_t)microwave.numberOfButtons; a++)
	{
		for (size_t b = 0; b < (size_t)microwave.numberOfButtons; b++)
		{
			for (size_t c = 0; c < (size_t)microwave.numberOfButtons; c++)
			{
				int val = 0;
				val = buttonPress(val, microwave.buttons[a]);
				val = buttonPress(val, microwave.buttons[b]);
				val = buttonPress(val, microwave.buttons[c]);
				printf("%d: [%s][%s][%s]\n", val,
							 microwave.buttons[a],
							 microwave.buttons[b],
							 microwave.buttons[c]);
				if (index > capacity)
				{
					capacity *= 2;
					int *temp = realloc(answers, capacity * sizeof(int));
					printf("capacity %d\n", capacity);
					answers = temp;
				}

				answers[index] = val;
				index++;
			}
		}
	}

	// Remove duplicates from answers
	int newSize = 0;
	int ans = 0;
	newSize = removeDuplicates(answers, index);
	for (int i = 0; i < newSize; i++)
	{
		ans += answers[i];
		printf("%d\n",answers[i]);
	}
	
	printf("Ans %d\n",ans);
	printf("Done!\n");
	return 0;
}
