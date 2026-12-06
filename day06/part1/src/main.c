#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define INPUT_PATH "input/"
#define DEFAULT_FILE "testInput1"

typedef struct
{
	int connection[4];
	int nConnections;
}light_type;

typedef struct
{
	light_type *lights;
	int maxLight;
	int nLights;
	int sideLength;
	int centerLocation;
}grid_type;


FILE *openFile(char *fileName)
{
	char filePath[128];

	snprintf(filePath, sizeof(filePath), "%s%s", INPUT_PATH, fileName);
	return fopen(filePath, "r");
}

void addToGrid(grid_type* grid, int baseValue, int secondaryValue)
{
	// Check if grid->lights[baseValue].connection already contains secondaryValue
	if(grid->lights[baseValue].connection[0] != secondaryValue &&
	   grid->lights[baseValue].connection[1] != secondaryValue &&
	   grid->lights[baseValue].connection[2] != secondaryValue &&
	   grid->lights[baseValue].connection[3] != secondaryValue)
	{
		// The number has not been connected before
		int nConnections = grid->lights[baseValue].nConnections++;
		if(baseValue > grid->maxLight) { grid->maxLight = baseValue; }
		grid->lights[baseValue].connection[nConnections] = secondaryValue;
		grid->nLights++;
	}
}

void printGrid(grid_type* grid)
{
	printf("nLights %d\n", grid->nLights);
	for (size_t i = 0; i < grid->maxLight + 1; i++)
	{
		for (size_t j = 0; j < grid->lights[i].nConnections; j++)
		{
			printf("light %d is connected to %d\n", i, grid->lights[i].connection[j]);
		}
		printf("\n");
	}
	printf("number of lights %d\n", grid->nLights);
	printf("Side length %d\n", grid->sideLength);
	printf("Center location %d\n", grid->centerLocation);
	
}

int getNumberOfLights(grid_type* grid)
{
	int ans = 0;
	for (size_t i = 0; i <= grid->maxLight; i++)
	{
		if(grid->lights[i].nConnections != 0) { ans ++; }
	}
	return ans;
}

int getNextDiag(grid_type* grid, int orgValue, int value1, int value2)
{
	// Get the value which has value 1 and value 2 as neighbors and isnt orgValue
	// printf("\nGetNextDiag: nLights = %d\n", grid->nLights);
	for (int i = 1; i <= grid->maxLight; i++)
	{
		// printf("i %d\n", i);
		if(i == orgValue) { continue; }
		if((grid->lights[i].connection[0] == value1 ||
		    grid->lights[i].connection[1] == value1 ||
		    grid->lights[i].connection[2] == value1 ||
		    grid->lights[i].connection[3] == value1) &&
		   (grid->lights[i].connection[0] == value2 ||
		    grid->lights[i].connection[1] == value2 ||
			grid->lights[i].connection[2] == value2 ||
		    grid->lights[i].connection[3] == value2))
		{
			// printf("Found %d\n", i);

			return i;
		}
	}
	printf("Failed to find next corner\n");
	return 0;
}

int main(int argc, char *argv[])
{
	printf("Day 06\nPart 1!\n");
	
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

	// get size of grid sqrt(maxValue)
	// Get a list of which lights are connected to which
	// All with 2 connections are corners and all with 3 are sides
	grid_type grid = {0};
	grid.lights = calloc(2048, sizeof(light_type));

	char line[128];
	while(fgets(line, sizeof(line), file) != NULL)
	{
		int baseNumber = 0;
		int secondaryNumber = 0;
		char temp[10] = {0};
		char temp__[10] = {0};
		printf("%s",line);
		char* start = line;
		char* end = strchr(start, '-');
		size_t len = end - start;
		memcpy(temp, start, len);
		baseNumber = atoi(temp);
		printf("First number: %d\n", baseNumber);
		start = end + 1;

		// loop until no more ',' are found
		while(end = strchr(start, ','))
		{
			char temp_[10] = {0};
			len = end - start;
			memcpy(temp_, start, len);
			printf("other numbers: %s\n", temp_);
			secondaryNumber = atoi(temp_);
			addToGrid(&grid, baseNumber, secondaryNumber);
			addToGrid(&grid, secondaryNumber, baseNumber);
			start = end + 1;
		}
		end = strchr(start, '\0');
		len = end - start;
		memcpy(temp__, start, len);
		printf("last number: %s\n", temp__);
		secondaryNumber = atoi(temp__);
		addToGrid(&grid, baseNumber, secondaryNumber);
		addToGrid(&grid, secondaryNumber, baseNumber);
	}
	grid.nLights = getNumberOfLights(&grid);
	grid.sideLength = sqrt(grid.nLights);
	grid.centerLocation = (grid.sideLength / 2);
	printGrid(&grid);

	// Get one corner
	int startCorner = 0;
	for (int i = 0; i < grid.nLights; i++)
	{
		if(grid.lights[i].nConnections == 2)
		{
			// corner
			startCorner = i;
			printf("%d is the selected corner\n", i);
			break;
		}
	}
	
	// given a corner get the element diagonally towards the center.
	int nextCorner = 0;
	int value1 = grid.lights[startCorner].connection[0];
	int value2 = grid.lights[startCorner].connection[1];

	for (size_t i = 0; i < grid.centerLocation; i++)
	{
		// printf("At %d with sides %d and %d finding next\n", startCorner, grid.lights[startCorner].connection[0], grid.lights[startCorner].connection[1]);
		nextCorner = getNextDiag(&grid, startCorner, value1, value2);
		printf("i = %d => %d\n", i, nextCorner);
		// Next value 1 neightbour of next corner but not the same as value 2
		int newValue1 = 0;
		int newValue2 = 0;
		int newValue1j = 0;
		for (int j = 0; j < 4; j++)
		{
			if(grid.lights[nextCorner].connection[j] != value1 && grid.lights[nextCorner].connection[j] != value2)
			{
				newValue1 = grid.lights[nextCorner].connection[j];
				newValue1j = j;
			}
		}
		for (int j = 0; j < 4; j++)
		{
			if(j!= newValue1j && grid.lights[nextCorner].connection[j] != value1 && grid.lights[nextCorner].connection[j] != value2)
			{
				newValue2 = grid.lights[nextCorner].connection[j];
			}
		}
		value1 = newValue1;
		value2 = newValue2;
		startCorner = nextCorner;
	}
	

	printf("next 1:  %d\n", grid.lights[startCorner].connection[0]);
	printf("next 2:  %d\n", grid.lights[startCorner].connection[1]);
	printf("next corner is %d\n", nextCorner);

	printf("Done!\n");
	return 0;
}
