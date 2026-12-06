#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <string.h>

#define INPUT_PATH "input/"
#define DEFAULT_FILE "testInput1"

typedef struct
{
    int x;
    int y;
    int visited;
    int distance1;
    int distance2;
    int distance3;
} coordinate_type;

typedef struct
{
    int up;
    int right;
    int down;
    int left;
} directional_connections;

typedef struct
{
    coordinate_type coordinate;
    int connection[4];
    int nConnections;
    directional_connections directions;
} light_type;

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
	for (int i = 0; i < grid->maxLight + 1; i++)
	{
		for (int j = 0; j < grid->lights[i].nConnections; j++)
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

int findCommonNeighbour(grid_type *grid, int a, int b, int exclude)
{
    for (int i = 0; i < grid->lights[a].nConnections; i++)
    {
        int candidate = grid->lights[a].connection[i];

        if (candidate == exclude)
            continue;

        for (int j = 0; j < grid->lights[b].nConnections; j++)
        {
            if (grid->lights[b].connection[j] == candidate)
                return candidate;
        }
    }

    return -1;
}


#define MAX_LIGHTS 2048


void bfs(grid_type *grid, int start, int *distance)
{
    int queue[MAX_LIGHTS];
    int visited[MAX_LIGHTS] = {0};

    int front = 0;
    int back = 0;

    for (int i = 0; i < MAX_LIGHTS; i++)
        distance[i] = -1;

    queue[back++] = start;
    visited[start] = 1;
    distance[start] = 0;

    while (front < back)
    {
        int current = queue[front++];

        for (int i = 0; i < grid->lights[current].nConnections; i++)
        {
            int next = grid->lights[current].connection[i];

            if (!visited[next])
            {
                visited[next] = 1;
                distance[next] = distance[current] + 1;
                queue[back++] = next;
            }
        }
    }
}


void printPath(int start, int target, int *parent)
{
    int path[MAX_LIGHTS];
    int length = 0;

    int current = target;

    while (current != -1)
    {
        path[length++] = current;
        current = parent[current];
    }

    printf("Path %d -> %d:\n", start, target);

    for (int i = length - 1; i >= 0; i--)
    {
        printf("%d ", path[i]);
    }

    printf("\nPath length: %d\n", length - 1);
}

void findCorners(grid_type *grid, int corners[4])
{
    int count = 0;

    for (int i = 0; i <= grid->maxLight; i++)
    {
        if (grid->lights[i].nConnections == 2)
        {
            if (count < 4)
            {
                corners[count++] = i;
                printf("Corner %d: light %d\n", count, i);
            }
        }
    }

    if (count != 4)
    {
        printf("ERROR: Expected 4 corners, found %d\n", count);
    }
}

void findAdjacentCorners(
    grid_type *grid,
    int corners[4],
    int *cornerA,
    int *cornerB)
{
    int distance[MAX_LIGHTS];

    for (int i = 0; i < 4; i++)
    {
        bfs(grid, corners[i], distance);

        for (int j = i + 1; j < 4; j++)
        {
            printf("Distance %d -> %d: %d\n",
                   corners[i], corners[j], distance[corners[j]]);

            if (distance[corners[j]] == grid->sideLength - 1)
            {
                *cornerA = corners[i];
                *cornerB = corners[j];

                printf("Adjacent corners: %d and %d\n",
                       *cornerA, *cornerB);
                return;
            }
        }
    }

    printf("ERROR: No adjacent corners found\n");
    *cornerA = -1;
    *cornerB = -1;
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
		// printf("%s",line);
		char* start = line;
		char* end = strchr(start, '-');
		size_t len = end - start;
		memcpy(temp, start, len);
		baseNumber = atoi(temp);
		// printf("First number: %d\n", baseNumber);
		start = end + 1;

		// loop until no more ',' are found
		while(end = strchr(start, ','))
		{
			char temp_[10] = {0};
			len = end - start;
			memcpy(temp_, start, len);
			// printf("other numbers: %s\n", temp_);
			secondaryNumber = atoi(temp_);
			addToGrid(&grid, baseNumber, secondaryNumber);
			addToGrid(&grid, secondaryNumber, baseNumber);
			start = end + 1;
		}
		end = strchr(start, '\0');
		len = end - start;
		memcpy(temp__, start, len);
		// printf("last number: %s\n", temp__);
		secondaryNumber = atoi(temp__);
		addToGrid(&grid, baseNumber, secondaryNumber);
		addToGrid(&grid, secondaryNumber, baseNumber);
	}
	grid.nLights = getNumberOfLights(&grid);
	grid.sideLength = sqrt(grid.nLights);
	grid.centerLocation = (grid.sideLength / 2);
	// printGrid(&grid);

	////////////////////////////
	// Find the four corners
	int corners[4] = {-1, -1, -1, -1};
	findCorners(&grid, corners);

	// Find two adjacent corners
	int cornerA = -1;
	int cornerB = -1;

	findAdjacentCorners(&grid, corners, &cornerA, &cornerB);

	if (cornerA == -1 || cornerB == -1)
	{
		printf("Could not find adjacent corners\n");
		return 1;
	}

	// BFS from both corners
	int distanceA[MAX_LIGHTS];
	int distanceB[MAX_LIGHTS];

	bfs(&grid, cornerA, distanceA);
	bfs(&grid, cornerB, distanceB);
	////////////////////////////

	int id = 2026;

	int x = (distanceA[id] - distanceB[id] + 40) / 2;
	int y = (distanceA[id] + distanceB[id] - 40) / 2;

	// Transform into the correctly oriented grid
	int finalX = 60 - y;
	int finalY = 26 + x;

	printf("\nFinal coordinates of light %d:\n", id);
	printf("X: %d\n", finalX);
	printf("Y: %d\n", finalY);
	printf("Answer: (%d, %d)\n", finalX, finalY);
	printf("Done!\n");
	return 0;
}
