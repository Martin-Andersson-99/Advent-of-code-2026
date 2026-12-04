#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define INPUT_PATH "input/"
#define DEFAULT_FILE "testInput1.txt"

typedef struct
{
	bool *trees;
	int rows;
	int cols;
	int squares;
} map_type;

FILE *openFile(char *fileName)
{
	char filePath[128];

	snprintf(filePath, sizeof(filePath), "%s%s", INPUT_PATH, fileName);
	return fopen(filePath, "r");
}

int getFileWidth(FILE *file)
{
	int size = 0;
	while (fgetc(file) != '\n')
	{
		size++;
	}
	return size;
}

// Origo bottom left
// 0,0 =>
// row = map.cols - x
// col = y
bool getTree(map_type* map, int x, int y)
{
	int row = map->rows -1 - y;
	int col = x;
	
	if(row < 0 || row >= map->rows ||
		 col < 0 || col >= map->cols)
	{
		return false;
	}
	
	return map->trees[(row * map->cols) + col];
}

void setTree(map_type* map, int x, int y)
{
	int row = map->rows -1 - y;
	int col = x;
	map->trees[(row * map->cols) + col] = true;
}

void printMap(map_type* map)
{
	for (int y = 0; y < map->rows; y++)
	{
		for (int x = 0; x < map->cols; x++)
		{
			if(getTree(map, x, y)) { printf("#"); }
			else 									 { printf("."); }
		}
		printf("\n");
	}
	
}

bool isSquare(map_type* map, int x1, int x2, int y) 
{
	int sideLength = x2 - x1;
	if(getTree(map,x1, y - sideLength) && getTree(map,x2, y - sideLength))
	{
		return true;
	}
	return false;
}

int getSquares(map_type* map, int x, int y)
{
	int ans = 0;
	for (int i = 1; x+i < map->cols; i++)
	{
		if(getTree(map, x+i, y))
		{
			if(isSquare(map, x, x+i, y))
			{
				ans ++;
				printf("found square tree at %d %d\n", x, y);
			}
		}
	}
	return ans;
}


int main(int argc, char *argv[])
{
	printf("Day 03\nPart 1!\n");

	(void)argv;
	char *fileName = DEFAULT_FILE;
	map_type map = {0};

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

	// Get size of file (assumes square text file)
	map.rows = map.cols = getFileWidth(file);
	map.trees = malloc(sizeof(bool) * map.rows * map.cols);
	if (map.trees == NULL)
	{
		printf("Grid malloc failed\n");
		return 1;
	}

	// Reset file
	rewind(file);

	// Fill map.trees
	for (int y = 0; y < map.rows; y++)
	{
		for (int x = 0; x < map.cols; x++)
		{
			char ch = fgetc(file);
			if(ch == '\n'){ ch = fgetc(file); }
			if(ch == '#'){ setTree(&map, x, y); }
		}
	}
	printMap(&map);

	// Idea 
	// loop from top left to bottom right
	// if a tree is found find all trees to the left of it
	// when a tree to the left is found checksquare() with these values checksquare() should return false if we try to access outside of range
	
	// loop from top left to bottom right and find trees
	for (int y = map.rows - 1; y >= 0; y--)
	{
		for (int x = 0; x < map.cols; x++)
		{
			if(getTree(&map, x, y))
			{
				printf("Tree found at x: %d y: %d\n", x, y);
				map.squares += getSquares(&map, x, y);
			}
		}
	}
	printf("Answer: %d\n", map.squares);


	free(map.trees);
	fclose(file);
	printf("Done!\n");
	return 0;
}
