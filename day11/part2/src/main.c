#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>

#define INPUT_PATH "input/"
#define DEFAULT_FILE "testInput1"

typedef struct
{
	char instruction[200][128]; // 100 strings á 128 chars
	int nInstructions;
} InstructionsObjType;

typedef struct
{
	long long *candidatesPtr;
	int nCandidates;
	int capacity;
} CandidatesObjType;

FILE *openFile(char *fileName)
{
	char filePath[128];

	snprintf(filePath, sizeof(filePath), "%s%s", INPUT_PATH, fileName);
	return fopen(filePath, "r");
}

void executeInstruction(char *instruction, long long *acc)
{
	// conditional?
	// find "acc + "
	const char *pattern1 = "acc = acc + ";
	const char* pattern2 = "acc = ";
	const char* pattern3 = "< ";
	const char* pattern4 = "> ";
	bool conditional = false;
	bool accPlus = false;
	char *loc1 = strstr(instruction, pattern1);
	char *loc3 = strstr(instruction, pattern3);
	char *loc4 = strstr(instruction, pattern4);
	long long num1 = 0;
	long long num2 = 0;
	char *end;
	if (loc1 != NULL)
	{
		num1 = strtoll(instruction + strlen(pattern1), &end, 10);
	} // acc + exists
	else
	{
		num1 = strtoll(instruction + strlen(pattern2), &end, 10);
	} // xxx - acc
	if (loc3 != NULL)
	{
		num2 = strtoll(loc3 + strlen(pattern3), &end, 10);
	} // < condition exists
	if (loc4 != NULL)
	{
		num2 = strtoll(loc4 + strlen(pattern4), &end, 10);
	} // > condition exists
	if (loc3 != NULL || loc4 != NULL)
	{
		conditional = true;
	}
	if (loc1 != NULL)
	{
		accPlus = true;
	}

	if (conditional)
	{
		// check condition
		if (loc3 != NULL) // acc < num2
		{
			if (*acc >= num2)
			{
				return;
			}
		}
		if (loc4 != NULL) // acc > num2
		{
			if (*acc <= num2)
			{
				return;
			}
		}
	}

	if (accPlus) // Acc = acc + num1
	{
		*acc += num1;
	}
	else // Acc = num1 - acc
	{
		*acc = num1 - *acc;
	}

	// printf("=> %lld, %lld\n", num1, num2);
}

void addCandidate(CandidatesObjType *candidatePtr, long long candidate)
{
    for (int i = 0; i < candidatePtr->nCandidates; i++)
    {
        if (candidatePtr->candidatesPtr[i] == candidate)
            return;
    }

    if (candidatePtr->nCandidates == candidatePtr->capacity)
    {
        int newCapacity = candidatePtr->capacity == 0
            ? 16
            : candidatePtr->capacity * 2;

        long long *tmpPtr = realloc(
            candidatePtr->candidatesPtr,
            sizeof(long long) * newCapacity
        );

        if (tmpPtr == NULL)
            return;

        candidatePtr->candidatesPtr = tmpPtr;
        candidatePtr->capacity = newCapacity;
    }

    candidatePtr->candidatesPtr[candidatePtr->nCandidates++] = candidate;
}

void removeCandidate(CandidatesObjType *candidatePtr, long long candidate)
{
	int index = -1;

	// Find candidate
	for (int i = 0; i < candidatePtr->nCandidates; i++)
	{
		if (candidatePtr->candidatesPtr[i] == candidate)
		{
			index = i;
			break;
		}
	}

	// Candidate not found
	if (index == -1)
		return;

	// Shift elements left
	for (int i = index; i < candidatePtr->nCandidates - 1; i++)
	{
		candidatePtr->candidatesPtr[i] = candidatePtr->candidatesPtr[i + 1];
	}

	// Update count
	candidatePtr->nCandidates--;

	// // Resize allocation
	// if (candidatePtr->nCandidates == 0)
	// {
	// 	free(candidatePtr->candidatesPtr);
	// 	candidatePtr->candidatesPtr = NULL;
	// }
	// else
	// {
	// 	long long *tmpPtr = realloc(
	// 			candidatePtr->candidatesPtr,
	// 			sizeof(long long) * candidatePtr->nCandidates);

	// 	if (tmpPtr != NULL)
	// 		candidatePtr->candidatesPtr = tmpPtr;
	// }
}

void printCandidates(CandidatesObjType *candidateObjPtr)
{
	printf("[");
	for (int i = 0; i < candidateObjPtr->nCandidates - 1; i++)
	{
		printf("%lld,", candidateObjPtr->candidatesPtr[i]);
	}
	printf("%lld", candidateObjPtr->candidatesPtr[candidateObjPtr->nCandidates - 1]);
	printf("]\n");
}

void executeInstructionReverse(
    char *instruction,
    long long current,
    CandidatesObjType *candidatesObjPtr)
{
    const char *pattern1 = "acc = acc + ";
    const char *pattern2 = "acc = ";
    const char *pattern3 = "< ";
    const char *pattern4 = "> ";

    char *loc1 = strstr(instruction, pattern1);
    char *loc3 = strstr(instruction, pattern3);
    char *loc4 = strstr(instruction, pattern4);

    bool accPlus = (loc1 != NULL);
    bool conditional = (loc3 != NULL || loc4 != NULL);

    char *end;
    long long num1;
    long long num2 = 0;

    if (accPlus)
        num1 = strtoll(instruction + strlen(pattern1), &end, 10);
    else
        num1 = strtoll(instruction + strlen(pattern2), &end, 10);

    if (loc3 != NULL)
        num2 = strtoll(loc3 + strlen(pattern3), &end, 10);

    if (loc4 != NULL)
        num2 = strtoll(loc4 + strlen(pattern4), &end, 10);

    // Case 1: Instruction was executed.
    long long previous;

    if (accPlus)
        previous = current - num1;
    else
        previous = num1 - current;

    bool executedCondition = true;

    if (loc3 != NULL)
        executedCondition = previous < num2;

    if (loc4 != NULL)
        executedCondition = previous > num2;

    if (executedCondition)
        addCandidate(candidatesObjPtr, previous);

    // Case 2: Instruction was skipped.
    if (conditional)
    {
        bool skippedCondition = false;

        if (loc3 != NULL)
            skippedCondition = current >= num2;

        if (loc4 != NULL)
            skippedCondition = current <= num2;

        if (skippedCondition)
            addCandidate(candidatesObjPtr, current);
    }
}

void solveInstructionReverse(
    char *instruction,
    CandidatesObjType *candidatesObjPtr)
{
    int nCandidatesAtStart = candidatesObjPtr->nCandidates;

    long long *tempCandidates =
        malloc(nCandidatesAtStart * sizeof(long long));

    memcpy(
        tempCandidates,
        candidatesObjPtr->candidatesPtr,
        nCandidatesAtStart * sizeof(long long)
    );

    // Clear the original list.
    candidatesObjPtr->nCandidates = 0;

    // Generate the new candidate list from the snapshot.
    for (int i = 0; i < nCandidatesAtStart; i++)
    {
        executeInstructionReverse(
            instruction,
            tempCandidates[i],
            candidatesObjPtr
        );
    }

    printCandidates(candidatesObjPtr);

    free(tempCandidates);
}

int main(int argc, char *argv[])
{
	printf("Day 11\nPart 2!\n");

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
	InstructionsObjType instructionsObj = {0};
	CandidatesObjType candidatesObj = {0};
	addCandidate(&candidatesObj, 2026);
	char instruction[128];
	while (fgets(instruction, sizeof(instruction), file))
	{
		strcpy(instructionsObj.instruction[instructionsObj.nInstructions], instruction);
		instructionsObj.nInstructions++;
	}

	printf("nInstructions %d\n", instructionsObj.nInstructions);

	// loop backwards through the instructions
	for (int i = instructionsObj.nInstructions - 1; i >= 0; i--)
	{
		printf("=========================\n");
		printf("%s", instructionsObj.instruction[i]);
		printf("\n");
		printf("instruction %d\nCandidates %d\n", i, candidatesObj.nCandidates);
		// solve backwards LOOP OVER CANDIDATES LATER
		// Possible issue if we add candidates while looping...
		// Write wrapper for function below which sovles for all candidates that instruction
		solveInstructionReverse(instructionsObj.instruction[i], &candidatesObj);
		// break;
	}

	printf("Ans = %d\n", candidatesObj.nCandidates);
	////////////////////////////////////////////////////////////
	printf("Done!\n");
	fclose(file);
	return 0;
}
