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

long long getLettersAtItr(char* seed, long long itr)
{
    int len = strlen(seed);
    long long ans = len + (((itr+1) * ((itr+1) - 1)) / 2); 
    // printf("At itr %d there are %lld letters\n", itr, ans);
    return ans;
}

long long getItr(char* seed, long long location)
{
    long long len = strlen(seed);

    if (location <= len)
        return 0;

    long long itr = (long long)(
        (sqrtl(1.0L + 8.0L * (location - len)) - 1.0L) / 2.0L
    );

    // Adjust to ensure we find the correct iteration
    while (getLettersAtItr(seed, itr) < location)
        itr++;

    while (itr > 0 && getLettersAtItr(seed, itr - 1) >= location)
        itr--;

    return itr;
}

// first = 1 not 0
long long getLetterIndexInItr(char* seed, long long location, long long itr)
{
    long long ans;
    ans = location - (strlen(seed) + ( (itr * (itr - 1)) / 2));
    // printf("%lld - %lld - %lld\n", location, strlen(seed), ( (itr * (itr - 1)) / 2));
    // printf("location %lld is index %lld in itr %d\n", location, ans, itr);
    return ans;
}

long long getPreviousLetterLocation(char* seed, long long itr, long long indexInItr)
{
    long long ans;
    ans = 2 * itr - indexInItr;
    // printf("letter location %lld\n", ans);
    return ans;
}

char getLetter(char* seed, long long location)
{
    // recursively search until location < strlen(seed)
    // How many itrs are needed?
    // which letter in the needed itr is it?
    // which letter location is the current location based on?
    // printf("location %lld needs %lld itterations\n", location, itrNeeded);
    if(location <= (long long)strlen(seed))
    {   
        // printf("char is %c\n", seed[location- 1]);
        return seed[location - 1];
    }

    long long itrNeeded = getItr(seed, location);
    long long indexInItr = getLetterIndexInItr(seed, location, itrNeeded);
    long long prevLocation = getPreviousLetterLocation(seed, itrNeeded, indexInItr);
    return getLetter(seed, prevLocation);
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
	long long passwordStart = 0;
	int passwordLength = 0;
	if (fscanf(file,
						 "Seed: %99s\nPassword start: %lld\nPassword length: %d",
						 seed,
						 &passwordStart,
						 &passwordLength) != 3)
	{
		printf("Invalid file format\n");
		fclose(file);
		return 1;
	}
	printf("Seed: %s\nPassword start: %lld\nPassword length: %d\n", seed, passwordStart, passwordLength);

    for (size_t i = passwordStart; i < passwordStart + passwordLength; i++)
    {
        printf("%c", getLetter(seed, i));
    }
    printf("\n");
    

    
	printf("Done!\n");
	fclose(file);
	return 0;
}
