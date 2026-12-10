#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define INPUT_PATH "input/"
#define DEFAULT_FILE "testInput1"

typedef struct
{
	int row;
	int col;
} Coord;

typedef struct
{
	char *neighbours[4];
	char trace;
	int validNeighbours;
	Coord coordinates;
} Point;

typedef struct
{
	Point *points;
	int sideLength;
	int nPoints;
	int nObstructions;
} Grid;

FILE *openFile(char *fileName)
{
	char filePath[128];

	snprintf(filePath, sizeof(filePath), "%s%s", INPUT_PATH, fileName);
	return fopen(filePath, "r");
}

Point *getPoint(Grid *grid, int row, int col)
{
	for (int i = 0; i < grid->nPoints; i++)
	{
		if (grid->points[i].coordinates.row == row && grid->points[i].coordinates.col == col)
		{
			return &(grid->points[i]);
		}
	}
	printf("Failed to find point!\n");
	return NULL;
}

char *getTracePtr(Grid *grid, int row, int col)
{
	for (int i = 0; i < grid->nPoints; i++)
	{
		if (grid->points[i].coordinates.row == row && grid->points[i].coordinates.col == col)
		{
			return &(grid->points[i].trace);
		}
	}
	return NULL;
}

char getTrace(Grid *grid, int row, int col)
{
	int index = row * grid->sideLength + col;

	if (row < 0 || row >= grid->sideLength ||
			col < 0 || col >= grid->sideLength)
	{
			return ' ';
	}

	return grid->points[index].trace;
}

void setTrace(Grid *grid, int row, int col, char trace)
{
	char *tracePtr = getTracePtr(grid, row, col);

	if (tracePtr == NULL)
	{
		printf("Failed to set trace!\n");
		return;
	}

	*tracePtr = trace;
}

int getGridWidth(FILE *file)
{
	int ans = 0;
	while (fgetc(file) != '\n')
	{
		ans++;
	}
	return ans;
}

void fillGrid(Grid *grid, FILE *file)
{
	rewind(file);
	int i = 0;
	int addedChars = 0;
	char ch;
	while ((ch = fgetc(file)) != EOF)
	{
		// printf("%c ", ch);
		if (i > grid->nPoints)
		{
			return;
		}
		if (ch != '\n')
		{
			// From i get row and col
			int row = i / grid->sideLength;
			int col = i % grid->sideLength;
			grid->points[addedChars].trace = ch;
			grid->points[addedChars].coordinates.row = row;
			grid->points[addedChars].coordinates.col = col;
			grid->points[addedChars].neighbours[0] = NULL;
			grid->points[addedChars].neighbours[1] = NULL;
			grid->points[addedChars].neighbours[2] = NULL;
			grid->points[addedChars].neighbours[3] = NULL;
			if(ch == '#') { grid->nObstructions++; }
			addedChars++;
			i++;
		}
	}
}

void populateNeighbours(Grid *grid)
{
	int row;
	int col;
	char trace;
	for (int i = 0; i < grid->nPoints; i++)
	{
		row = grid->points[i].coordinates.row;
		col = grid->points[i].coordinates.col;
		// [ ] [0] [ ]
		// [3] [X] [1]
		// [ ] [2] [ ]
		trace = getTrace(grid, row - 1, col); // above
		if (trace != ' ')
		{
			grid->points[i].neighbours[0] = getTracePtr(grid, row - 1, col);
		}
		trace = getTrace(grid, row, col + 1); // right
		if (trace != ' ')
		{
			grid->points[i].neighbours[1] = getTracePtr(grid, row, col + 1);
		}
		trace = getTrace(grid, row + 1, col); // below
		if (trace != ' ')
		{
			grid->points[i].neighbours[2] = getTracePtr(grid, row + 1, col);
		}
		trace = getTrace(grid, row, col - 1); // left
		if (trace != ' ')
		{
			grid->points[i].neighbours[3] = getTracePtr(grid, row, col - 1);
		}
	}
}

void printGrid(Grid *grid)
{
	for (int row = 0; row < grid->sideLength; row++)
	{
		for (int col = 0; col < grid->sideLength; col++)
		{
			printf("%c", getTrace(grid, row, col));
		}
		printf("\n");
	}

	return;
}

bool solveLocation(Grid *grid, int row, int col)
{
	// make sure we are a "."
	char trace = getTrace(grid, row, col);
	if (trace != '.')
	{
		return false;
	} // we cannot solve if we are not empty/broken

	char traceAbove = getTrace(grid, row - 1, col);
	char traceRight = getTrace(grid, row, col + 1);
	char traceBelow = getTrace(grid, row + 1, col);
	char traceLeft = getTrace(grid, row, col - 1);

	// How to handle the '.'
	bool mustConnectUp =    (traceAbove == '|' || traceAbove == '7' || traceAbove == 'F'); // traceAbove == '.' || 
	bool mustConnectRight = (traceRight == '-' || traceRight == '7' || traceRight == 'J'); // traceRight == '.' || 
	bool mustConnectDown =  (traceBelow == '|' || traceBelow == 'L' || traceBelow == 'J'); // traceBelow == '.' || 
	bool mustConnectLeft =  (traceLeft  == '-' || traceLeft  == 'L' || traceLeft  == 'F'); // traceLeft  == '.' || 

	bool canConnectUp =    (traceAbove == '.');
	bool canConnectRight = (traceRight == '.');
	bool canConnectDown =  (traceBelow == '.');
	bool canConnectLeft =  (traceLeft  == '.');

	int mustCount =
			mustConnectUp +
			mustConnectRight +
			mustConnectDown +
			mustConnectLeft;

	int availableCount =
			mustCount +
			canConnectUp +
			canConnectRight +
			canConnectDown +
			canConnectLeft;

	if (mustCount > 2 || availableCount < 2)
			return false;

	if (mustCount != 2 && availableCount != 2)
			return false;

	bool connectUp = mustConnectUp;
	bool connectRight = mustConnectRight;
	bool connectDown = mustConnectDown;
	bool connectLeft = mustConnectLeft;

	// If exactly two directions are available,
	// both must be used.
	if (availableCount == 2)
	{
			connectUp |= canConnectUp;
			connectRight |= canConnectRight;
			connectDown |= canConnectDown;
			connectLeft |= canConnectLeft;
	}

	// Determine shape
	if      (connectUp && connectRight)   { setTrace(grid, row, col, 'L'); }
	else if (connectUp && connectDown)    { setTrace(grid, row, col, '|'); }
	else if (connectUp && connectLeft)    { setTrace(grid, row, col, 'J'); }
	else if (connectRight && connectDown) { setTrace(grid, row, col, 'F'); }
	else if (connectRight && connectLeft) { setTrace(grid, row, col, '-'); }
	else if (connectDown && connectLeft)  { setTrace(grid, row, col, '7'); }
	else                                  { return false; }

	return true;
}

int solveGridOnce(Grid *grid)
{
	// Loop over each point get how many uniqe traces that can be placed in that location
	int solved = 0;
	for (int row = 0; row < grid->sideLength; row++)
	{
		for (int col = 0; col < grid->sideLength; col++)
		{
			solved += solveLocation(grid, row, col);
		}
	}
	return solved;
}

void solveGrid(Grid *grid)
{
	// Loop over each point get how many uniqe traces that can be placed in that location
	int solved = 0;
	while((solved = solveGridOnce(grid)) != 0)
	{
		printf("solved %d\n", solved);
	}
	return;
}

void computePrintCost(Grid* grid)
{
	long long ans = 0;
	// | takes 2 microseconds to print.
	// - takes 3 microseconds to print.
	// F takes 5 microseconds to print.
	// 7 takes 7 microseconds to print.
	// L takes 11 microseconds to print.
	// J takes 13 microseconds to print.
	// positionFactor = 1 + (row * 1) + (col * 1000)
	int speedFactor = 0;
	int printTime = 0;
	for (int row = 0; row < grid->sideLength; row++)
	{
		for (int col = 0; col < grid->sideLength; col++)
		{
			speedFactor = 1 + (row) + (col*1000);
			switch (getTrace(grid, row, col))
			{
			case '|':
				printTime = 2;
				break;
			case '-':
				printTime = 3;
				break;
			case 'F':
				printTime = 5;
				break;
			case '7':
				printTime = 7;
				break;
			case 'L':
				printTime = 11;
				break;
			case 'J':
				printTime = 13;
				break;
			default:
				printTime = 0;
				break;
			}
			ans += printTime * speedFactor;
		}
	}
	printf("The board would take %lld microseconds to print\n", ans);
}

// check if row, col is on a local loop
int getLoopLength(Grid* grid, int row, int col)
{
	// direction 0 is for first runs
	// [ ] [1] [ ]
	// [4] [ ] [2]
	// [ ] [3] [ ]
	int direction = 0;
	switch (getTrace(grid, row, col))
	{
	case '|':	// move up
		direction = 1;
		break;
	case '-':	// move right
		direction = 2;
		break;
	case '7': // move left
		direction = 4;
		break;
	case 'F': // move right
		direction = 2;
		break;
	case 'J': // move left
		direction = 4;
		break;
	case 'L': // move right
		direction = 2;
		break;
	default:
		return 0;
		break;
	}

	int nextRow = row;
	int nextCol = col;
	int ans = 0;
	while (true)
	{
		
		// get next point
		switch (getTrace(grid, nextRow, nextCol))
		{
		case '|':
			ans ++;
			if(direction == 1) { nextRow--; } // keep moving up
			else 			   { nextRow++; }
			break;
		case '-':
			ans ++;
			if(direction == 2) { nextCol++; } // keep moving right
			else 			   { nextCol--; }
			break;
		case '7':
			ans ++;
			if(direction == 1) { nextCol--; direction = 4;} // turn left
			else 			   { nextRow++; direction = 3;} // turn down
			break;
		case 'F':
			ans ++;
			if(direction == 1) { nextCol++; direction = 2;} // turn right
			else 			   { nextRow++; direction = 3;} // turn down
			break;
		case 'J':
			ans ++;
			if(direction == 3) { nextCol--; direction = 4;} // turn left
			else 			   { nextRow--; direction = 1;} // turn up
			break;
		case 'L':
			ans ++;
			if(direction == 3) { nextCol++; direction = 2;} // turn right
			else 			   { nextRow--; direction = 1;} // turn up
			break;
		default:
			return 0;
			break;
		}
		if(nextRow == row && nextCol == col) { break; }
	}
	return ans;
}

// validate grid
// check that there are no loops that is not the entire file
bool isGridInvalid(Grid* grid)
{
	int loopLength = 0;
	for (int row = 0; row < grid->sideLength; row++)
	{
		for (int col = 0; col < grid->sideLength; col++)
		{
			loopLength = getLoopLength(grid, row, col);
			if(loopLength != 0 && loopLength != (grid->nPoints - grid->nObstructions))
			{
				// We found a loop which is not the entire loop :(
				return true;
			}
		}
	}
	return false;
}

void finalizeGrid(Grid* grid)
{
	// while getLoopLength(grid, 0, 0) != grid.nPoints - grid.nobstuctions
	// hitta första okända punkt '.'
	// lista ut alla möjliga traces 2 eller 3 st
	// utför alla på en kopia av grid 
	// propagera dem m.h.a. part 1 lösninen och om BARA en lösning ger en valid grid välj den propagera 
	// och gör om 
	// annars ta nästa punkt
}

int main(int argc, char *argv[])
{
	printf("Day 09\nPart 1!\n");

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

	// create grid
	Grid grid = {0};

	// Get gridsize
	grid.sideLength = getGridWidth(file);
	grid.nPoints = grid.sideLength * grid.sideLength;

	// allocate points array with nPoints places
	grid.points = malloc(sizeof(Point) * grid.nPoints);

	// fill grid
	fillGrid(&grid, file);

	// Fill neighbours
	populateNeighbours(&grid);

	// Print grid
	printGrid(&grid);

	// Loop over each coordinate and solve all solvable traces
	// and return the number of traces solved
	// solveGridOnce(&grid);
	solveGrid(&grid);

	printf("===================\n");
	printGrid(&grid);
	printf("===================\n");

	// Good start
	// 
	bool ans = isGridInvalid(&grid);

	computePrintCost(&grid);

	printf("Done!\n");
	fclose(file);
	return 0;
}
