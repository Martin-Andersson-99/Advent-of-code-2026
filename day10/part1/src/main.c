#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define INPUT_PATH "input/"
#define DEFAULT_FILE "testInput1"

#define MAX_REGIONS 10
#define MAX_ROWS 200
#define MAX_COLS 400

char grids[MAX_REGIONS][MAX_ROWS][MAX_COLS];
int row_counts[MAX_REGIONS] = {0};

FILE *openFile(char *fileName)
{
	char filePath[128];

	snprintf(filePath, sizeof(filePath), "%s%s", INPUT_PATH, fileName);
	return fopen(filePath, "r");
}

int bfs(char grid[MAX_ROWS][MAX_COLS],
				int rows, int cols,
				int start_r, int start_c)
{

	int queue_r[MAX_ROWS * MAX_COLS];
	int queue_c[MAX_ROWS * MAX_COLS];

	int dist[MAX_ROWS][MAX_COLS];

	// Initialize distances to -1 (unvisited)
	for (int r = 0; r < rows; r++)
	{
		for (int c = 0; c < cols; c++)
		{
			dist[r][c] = -1;
		}
	}

	int front = 0;
	int back = 0;

	// Add starting position
	queue_r[back] = start_r;
	queue_c[back] = start_c;
	back++;

	dist[start_r][start_c] = 0;

	// Movement directions: up, down, left, right
	int dr[] = {-1, 1, 0, 0};
	int dc[] = {0, 0, -1, 1};

	while (front < back)
	{

		int r = queue_r[front];
		int c = queue_c[front];
		front++;

		// Found shelter
		if (grid[r][c] == 'S')
		{
			return dist[r][c];
		}

		// Explore neighbors
		for (int i = 0; i < 4; i++)
		{

			int nr = r + dr[i];
			int nc = c + dc[i];

			// Check boundaries
			if (nr < 0 || nr >= rows ||
					nc < 0 || nc >= cols)
			{
				continue;
			}

			// Skip walls and visited cells
			if (grid[nr][nc] == '#' || dist[nr][nc] != -1)
			{
				continue;
			}

			// Set distance
			dist[nr][nc] = dist[r][c] + 1;

			// Add to queue
			queue_r[back] = nr;
			queue_c[back] = nc;
			back++;
		}
	}

	return -1; // No reachable shelter
}

int main(int argc, char *argv[])
{
	printf("Day 10\nPart 1!\n");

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

	char line[MAX_COLS];
	int region = 0;

	while (fgets(line, sizeof(line), file))
	{
		line[strcspn(line, "\r\n")] = '\0';

		if (line[0] == '\0')
		{
			if (row_counts[region] > 0)
				region++;
			continue;
		}

		strcpy(grids[region][row_counts[region]++], line);
	}

	int region_count = region + (row_counts[region] > 0);

	printf("Regions: %d\n", region_count);

	int total = 0;
	long long ans = 1;

	for (int region = 0; region < region_count; region++)
	{

		int rows = row_counts[region];
		int cols = strlen(grids[region][0]);

		for (int r = 0; r < rows; r++)
		{
			for (int c = 0; c < cols; c++)
			{

				if (grids[region][r][c] == '@')
				{

					int distance = bfs(
							grids[region],
							rows,
							cols,
							r,
							c);

					printf("Robot at (%d, %d): distance %d\n",
								 r, c, distance);

					if (distance == -1)
					{
						printf("No reachable shelter!\n");
						return 1;
					}

					total += distance;
				}
			}
		}

		printf("Region %d total: %d\n", region + 1, total);
		ans *= total;
		total = 0;
	}

	printf("Final answer: %lld\n", ans);

	printf("Done!\n");
	fclose(file);
	return 0;
}
