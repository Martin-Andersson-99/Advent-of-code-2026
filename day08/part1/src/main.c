#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define INPUT_PATH "input/"
#define DEFAULT_FILE "testInput1"

FILE *openFile(char *fileName)
{
	char filePath[128];

	snprintf(filePath, sizeof(filePath), "%s%s", INPUT_PATH, fileName);
	return fopen(filePath, "r");
}

void reverseString(char *string)
{
	int len = (int)strlen(string);
	char *tempString = malloc((len + 1) * sizeof(char));
	for (int i = 0; i < len; i++)
	{
		tempString[i] = string[len - 1 - i];
	}
	tempString[len] = '\0';
	printf("-%s- -> -%s-\n", string, tempString);
	memcpy(string, tempString, len);
}

void updateSeed(char **seed, int itr)
{
	printf("step %d\n", itr);

	int length = itr + 1;

	// Extract itr + 1 characters
	char *tempString = malloc(length + 1);

	memcpy(tempString, &((*seed)[itr]), length);
	tempString[length] = '\0';

	printf("extracted word: %s\n", tempString);

	reverseString(tempString);

	printf("reversed word: %s\n", tempString);

	// Append to seed
	size_t oldLen = strlen(*seed);

	char *temp = realloc(*seed, oldLen + length + 1);

	if (temp == NULL)
	{
		free(tempString);
		return;
	}

	*seed = temp;
	strcat(*seed, tempString);

	free(tempString);
}

int main(int argc, char *argv[])
{
	printf("Day 07\nPart 2!\n");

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
		return 1;
	}
	else
	{
		printf("Successfully loaded %s\n", fileName);
	}
	int capacity = 100;
	char *seed = malloc((capacity + 1) * sizeof(char));
	int passwordStart = 0;
	int passwordLength = 0;
	if (fscanf(file,
						 "Seed: %99s\nPassword start: %d\nPassword length: %d",
						 seed,
						 &passwordStart,
						 &passwordLength) != 3)
	{
		printf("Invalid file format\n");
		fclose(file);
		return 1;
	}
	printf("Seed: %s\nPassword start: %d\nPassword length: %d\n", seed, passwordStart, passwordLength);

	int itr = 0;
	while(strlen(seed) < (passwordStart + passwordLength + 10))
	{
		updateSeed(&seed, itr);
		itr++;
		printf("seed: %s\n", seed);
	}

	char ans[passwordLength + 1];
	memcpy(ans, &seed[passwordStart - 1], passwordLength);
	ans[passwordLength] = '\0';
	printf("ANS: %s\n", ans);

	printf("Done!\n");
	fclose(file);
	return 0;
}
