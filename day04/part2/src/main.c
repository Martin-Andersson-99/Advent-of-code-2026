#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define INPUT_PATH "input/"
#define DEFAULT_FILE "testInput1"

FILE *openFile(char *fileName)
{
	char filePath[128];

	snprintf(filePath, sizeof(filePath), "%s%s", INPUT_PATH, fileName);
	return fopen(filePath, "r");
}

int getNumberOfUniqueChars(char* str)
{
	int r = 0;
	int o = 0;
	int y = 0;
	int g = 0;
	int b = 0;
	int v = 0;
	for (size_t i = 0; str[i] != '\0'; i++)
	{
		switch (str[i])
		{
			case 'r': r = 1; break;
			case 'o': o = 1; break;
			case 'y': y = 1; break;
			case 'g': g = 1; break;
			case 'b': b = 1; break;
			case 'v': v = 1; break;
		}
	}
	return r+o+y+g+b+v; 
}

// Can the string be recreated with num chars?
bool doesASolutionexist(char* str, int num)
{
	bool ans = true;
	int stringLength = strlen(str);
	for (int i = 0; i < num; i++)
	{
		// get every ith char and verify that only one or zero unique char exist
		int index = i;
		int charIndex = 0;
		char* line_ = malloc(strlen(str));
		while(index <= stringLength)
		{
			line_[charIndex] = str[index];
			// printf("%c ", str[index]);
			index += num;
			charIndex++;
		}
		line_[charIndex] = '\0';
		// printf("line_: %s unique %d\n", line_, getNumberOfUniqueChars(line_));
		if(getNumberOfUniqueChars(line_) > 1) { ans = false; }
	}
	// printf("\n\n");
	return ans;
}

int getMinimumInstructions(char* barcode)
{
	// get number of unique characters
	int uniqueChars = getNumberOfUniqueChars(barcode);
	int solutionExist = false;
	if(uniqueChars == 0)  // freebie :)
	{
		printf("solution with 1 letter exitst!\n");
		 return 1;
	}
	while(solutionExist == false)
	{
		solutionExist = doesASolutionexist(barcode, uniqueChars);
		if(solutionExist) { printf("solution with %d letters exitst!\n", uniqueChars); }
		else
		{ 
			printf("solution with %d letters does not exitst!\n", uniqueChars);
			uniqueChars++;
		}
		
	}
	return uniqueChars;
}

char* readFile(FILE* file)
{

	int capacity = 16; // 16 chars to start
	int ch;
	char* string = malloc(capacity);
	int currentChar = 0;
	while((ch = fgetc(file)) != EOF)
	{
		if (ch == '\n' || ch == '\r')
		{
    	continue;
		}
		if(currentChar + 1 >= capacity)
		{
			// reallocate memory
			capacity *= 2;
			printf("capacity = %d\n", capacity);
			char* _temp = realloc(string, capacity);
			if(_temp == NULL)
			{
				printf("realloc failed\n");
				free(string);
				return NULL;
			}
			else
			{
				string = _temp;
			}
		}
		string[currentChar] = ch;
		currentChar++;
		// printf("%c", ch);
	}
	string[currentChar] = '\0';
	printf("=========\n%s\n=========\n", string);
	return string;
}

int main(int argc, char *argv[])
{
	printf("Day 04\nPart 2!\n");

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

	// read file into one very large string....
	char* barcode = readFile(file);	
	int ans = getMinimumInstructions(barcode);
	printf("ans = %d\n", ans);

	free(barcode);
	fclose(file);
	printf("Done!\n");
	return 0;
}
