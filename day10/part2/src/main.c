#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <stdint.h>

#define INPUT_PATH "input/"
#define DEFAULT_FILE "testInput1"

#define MAX_REGIONS 10
#define MAX_ROWS 200
#define MAX_COLS 400
#define MAX_ROBOTS 20
#define MAX_STATES 1000000
#define HASH_SIZE (MAX_STATES * 2)

typedef struct
{
	uint16_t pos[MAX_ROBOTS];
} State;

typedef struct
{
    State state;
    int g;
    int f;
} QueueNode;

typedef uint32_t VisitedEntry;

void sortState(State *state, int robot_count)
{
	for (int i = 1; i < robot_count; i++)
	{

		uint16_t value = state->pos[i];
		int j = i - 1;

		while (j >= 0 && state->pos[j] > value)
		{
			state->pos[j + 1] = state->pos[j];
			j--;
		}

		state->pos[j + 1] = value;
	}
}

uint64_t hashState(State *state, int robot_count)
{
	uint64_t hash = 14695981039346656037ULL;

	for (int i = 0; i < robot_count; i++)
	{
		hash ^= (uint32_t)state->pos[i];
		hash *= 1099511628211ULL;
	}

	return hash;
}

bool sameState(State *a, State *b, int robot_count)
{
	for (int i = 0; i < robot_count; i++)
	{
		if (a->pos[i] != b->pos[i])
		{
			return false;
		}
	}

	return true;
}

bool addVisited(
		VisitedEntry *visited,
		QueueNode *queue,
		int state_index,
		State *state,
		int robot_count)
{
	uint64_t hash = hashState(state, robot_count);
	int slot = hash % HASH_SIZE;

	while (visited[slot] != 0)
	{

		int index = visited[slot] - 1;

		if (sameState(
						&queue[index].state,
						state,
						robot_count))
		{
			return false;
		}

		slot = (slot + 1) % HASH_SIZE;
	}

	// Store index + 1 because zero means empty
	visited[slot] = state_index + 1;

	return true;
}

bool allInShelters(
		char grid[MAX_ROWS][MAX_COLS],
		State *state,
		int robot_count,
		int cols)
{
	for (int i = 0; i < robot_count; i++)
	{

		int r = state->pos[i] / cols;
		int c = state->pos[i] % cols;

		if (grid[r][c] != 'S')
		{
			return false;
		}
	}

	return true;
}

char grids[MAX_REGIONS][MAX_ROWS][MAX_COLS];
int row_counts[MAX_REGIONS] = {0};

FILE *openFile(char *fileName)
{
	char filePath[128];

	snprintf(filePath, sizeof(filePath), "%s%s", INPUT_PATH, fileName);
	return fopen(filePath, "r");
}

int bfs(
		char grid[MAX_ROWS][MAX_COLS],
		int rows,
		int cols,
		State start,
		int robot_count)
{
	QueueNode *queue = malloc(
			MAX_STATES * sizeof(QueueNode));

	VisitedEntry *visited = calloc(
			HASH_SIZE,
			sizeof(VisitedEntry));

	if (!queue || !visited)
	{
		free(queue);
		free(visited);
		return -1;
	}

	int front = 0;
	int back = 0;

	int dr[] = {-1, 1, 0, 0};
	int dc[] = {0, 0, -1, 1};

	sortState(&start, robot_count);

	queue[back] = (QueueNode){start, 0};

	addVisited(
			visited,
			queue,
			back,
			&start,
			robot_count);

	back++;

	while (front < back)
	{

		QueueNode current = queue[front++];
		if (front % 100000 == 0)
		{
			printf(
					"Processed: %d | Queue: %d | Progress: %.2f%%\n",
					front,
					back - front,
					100.0 * front / back);

			fflush(stdout);
		}

		// Check goal
		bool finished = true;

		for (int i = 0; i < robot_count; i++)
		{
			int r = current.state.pos[i] / cols;
			int c = current.state.pos[i] % cols;

			if (grid[r][c] != 'S')
			{
				finished = false;
				break;
			}
		}

		if (finished)
		{
			int result = current.distance;

			free(queue);
			free(visited);

			return result;
		}

		// Try each broadcast direction
		for (int d = 0; d < 4; d++)
		{

			State next = current.state;

			// Calculate proposed positions
			for (int i = 0; i < robot_count; i++)
			{

				int r = current.state.pos[i] / cols;
				int c = current.state.pos[i] % cols;

				int nr = r + dr[d];
				int nc = c + dc[d];

				if (
						nr >= 0 && nr < rows &&
						nc >= 0 && nc < cols &&
						grid[nr][nc] != '#')
				{
					next.pos[i] = nr * cols + nc;
				}
			}

			// Check collisions
			bool collision = false;

			for (int i = 0; i < robot_count; i++)
			{
				for (int j = i + 1; j < robot_count; j++)
				{

					// Cannot occupy the same destination
					if (next.pos[i] == next.pos[j])
					{
						collision = true;
						break;
					}

					// Cannot swap positions
					if (
							next.pos[i] == current.state.pos[j] &&
							next.pos[j] == current.state.pos[i])
					{
						collision = true;
						break;
					}
				}

				if (collision)
				{
					break;
				}
			}

			if (collision)
			{
				continue;
			}

			sortState(&next, robot_count);

			if (back >= MAX_STATES)
			{
				free(queue);
				free(visited);
				printf("MAX_STATES reached!\n");
				printf("Processed: %d\n", front);
				printf("Discovered: %d\n", back);
				printf("Current distance: %d\n", current.distance);
				return -2;
			}

			if (back >= MAX_STATES)
			{
				free(queue);
				free(visited);
				return -2;
			}

			queue[back] = (QueueNode){
					next,
					current.distance + 1};

			if (!addVisited(
							visited,
							queue,
							back,
							&next,
							robot_count))
			{
				continue;
			}

			back++;
		}

		// free(queue);
		// free(visited);

		// return -1;
	}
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

	for (int region = 0; region < region_count; region++)
	{

		int rows = row_counts[region];
		int cols = strlen(grids[region][0]);

		State start;
		int robot_count = 0;

		// Find all robots
		for (int r = 0; r < rows; r++)
		{
			for (int c = 0; c < cols; c++)
			{

				if (grids[region][r][c] == '@')
				{

					if (robot_count >= MAX_ROBOTS)
					{
						printf("Too many robots!\n");
						fclose(file);
						return 1;
					}

					start.pos[robot_count] = r * cols + c;

					robot_count++;
				}
			}
		}

		printf(
				"\nRegion %d: Found %d robots\n",
				region + 1,
				robot_count);

		int distance = bfs(
				grids[region],
				rows,
				cols,
				start,
				robot_count);

		printf(
				"Region %d: all robots reach shelters in %d moves\n",
				region + 1,
				distance);
	}
	printf("Done!\n");
	fclose(file);
	return 0;
}
