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

bool getTree(map_type *map, int row, int col)
{
	if (row < 0 || row >= map->rows ||
			col < 0 || col >= map->cols)
	{
		return false;
	}

	return map->trees[(row * map->cols) + col];
}

void setTree(map_type *map, int row, int col)
{
	map->trees[(row * map->cols) + col] = true;
}

void printMap(map_type *map)
{
	for (int row = 0; row < map->rows; row++)
	{
		for (int col = 0; col < map->cols; col++)
		{
			printf("%c", getTree(map, row, col) ? '#' : '.');
		}
		printf("\n");
	}
}

int getSquares(map_type *map, int row, int col)
{
	int ans = 0;
	// Check every possible side length? with dRow and dCol?
	int dr1 = 0;
	int dc1 = 0;
	int dr2 = 0;
	int dc2 = 0;
	int dr3 = 0;
	int dc3 = 0;
	for (int dRow = -map->rows; dRow < map->rows; dRow++)
	{
		for (int dCol = -map->cols; dCol < map->cols; dCol++)
		{
			dr1 = dRow;
			dc1 = dCol;
			if (dr1 == 0 && dc1 == 0)
			{
				continue;
			}
			if (getTree(map, row + dr1, col + dc1))
			{
				printf("square at %d,%d has a tree at %d, %d with dRow %d and dCol %d\n", row, col, row + dr1, col + dc1, dr1, dc1);

				// rotate side 90deg ccw and try again
				dr2 =  dc1;
				dc2 = -dr1;
				if (getTree(map, row + dr1 + dr2, col + dc1 + dc2))
				{
					printf("square at %d,%d has a 3rd corner at %d, %d \n", row, col, row + dr1 + dr2, col + dc1 + dc2);
					dr3 =  dc2;
					dc3 = -dr2;
					if (getTree(map, row + dr1 + dr2 + dr3, col + dc1 + dc2 + dc3))
					{
						printf("\tFound forth corner!\n");
						ans ++;
					}
				}

			}
		}
	}

	printf("debug\n");
	printf("%d\n", getTree(map, 0, 4));

	return ans;
}

int main(int argc, char *argv[])
{
	printf("Day 03\nPart 2!\n");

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
	for (int row = 0; row < map.rows; row++)
	{
		for (int col = 0; col < map.cols; col++)
		{
			char ch = fgetc(file);

			if (ch == '#')
			{
				setTree(&map, row, col);
			}
		}
		fgetc(file);
	}
	printMap(&map);

	// Part 2
	// brute force each tree and divide ans by 4 (not pretty :) )

	// loop over entire forest and find all trees
	for (int row = 0; row < map.rows; row++)
	{
		for (int col = 0; col < map.cols; col++)
		{
			if (getTree(&map, row, col))
			{
				printf("Tree found at row: %d col: %d\n", row, col);
				map.squares += getSquares(&map, row, col);
			}
		}
	}
	printf("Answer: %d\n", map.squares / 4);

	free(map.trees);
	fclose(file);
	printf("Done!\n");
	return 0;
}
