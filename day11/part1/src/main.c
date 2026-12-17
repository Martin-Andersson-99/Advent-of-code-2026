#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>

#define INPUT_PATH "input/"
#define DEFAULT_FILE "testInput1"

FILE *openFile(char *fileName)
{
	char filePath[128];

	snprintf(filePath, sizeof(filePath), "%s%s", INPUT_PATH, fileName);
	return fopen(filePath, "r");
}

void executeInstruction(char* instruction, long long* acc)
{
	// conditional?
	// find "acc + "
	const char* pattern1 = "acc = acc + ";
	const char* pattern2 = "acc = ";
	const char* pattern3 = "< ";
	const char* pattern4 = "> ";
	bool conditional = false;
	bool accPlus = false;
	char* loc1 = strstr(instruction, pattern1);
	char* loc2 = strstr(instruction, pattern2);
	char* loc3 = strstr(instruction, pattern3);
	char* loc4 = strstr(instruction, pattern4);
	long long num1 = 0;
	long long num2 = 0;
	char* end;
	if(loc1 != NULL) { num1 = strtoll(instruction + strlen(pattern1), &end, 10); } // acc + exists
	else 			 { num1 = strtoll(instruction + strlen(pattern2), &end, 10); } // xxx - acc
	if(loc3 != NULL) { num2 =  strtoll(loc3 + strlen(pattern3), &end, 10); } // < condition exists
	if(loc4 != NULL) { num2 =  strtoll(loc4 + strlen(pattern4), &end, 10); } // > condition exists
	if(loc3 != NULL || loc4 != NULL) { conditional = true; }
	if(loc1 != NULL) 				 { accPlus = true; }

	if(conditional)
	{
		// check condition
		if(loc3 != NULL) // acc < num2
		{
			if(*acc > num2) { return; }
		}
		if(loc4 != NULL) // acc > num2
		{
			if(*acc < num2) { return; }
		}
	}

	if(accPlus) // Acc = acc + num1
	{
		*acc += num1;
	}
	else // Acc = num1 - acc
	{
		*acc = num1 - *acc;
	}

	// printf("=> %lld, %lld\n", num1, num2);

}

int main(int argc, char *argv[])
{
	printf("Day 11\nPart 1!\n");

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
	////////////////////////////////////////////////////////////
	char instruction[100]; 
	long long acc = 2026;
	while(fgets(instruction, sizeof(instruction), file))
	{
		executeInstruction(instruction, &acc);
		printf("%s", instruction);
		// printf("Acc = %lld\n", acc);
		// break;
	}
	printf("\n####################\n");
	printf("acc = %lld\n", acc);

	////////////////////////////////////////////////////////////
	printf("Done!\n");
	fclose(file);
	return 0;
}
