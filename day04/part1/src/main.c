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
		char line_[20];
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
	int solutionExist;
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

int main(int argc, char *argv[])
{
	printf("Day 04\nPart 1!\n");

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

	char line[20];
	int ans = 0;
	int ans_ = 0;
	while(fgets(line, 20, file))
	{
		// every string
		printf("\n%s", line);
		ans_ = getMinimumInstructions(line);
		printf("%d\n",ans_);
		ans += ans_;
	} 
	printf("\n");
	// fgets(line, 20, file);
	printf("ans = %d\n", ans);
	fclose(file);
	printf("Done!\n");
	return 0;
}
