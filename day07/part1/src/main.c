#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define INPUT_PATH "input/"
#define DEFAULT_FILE "testInput1"

#define MAX_INSTRUCTIONS 1024
#define MAX_LOCATIONS (MAX_INSTRUCTIONS * 3)

int numberOfLocations = 0;


typedef struct {
    char name[16];
    double x, y;
    int known;
} Location;

Location locations[MAX_LOCATIONS] = {0};

typedef enum {
    ABSOLUTE,
    RELATIVE,
    BETWEEN
} InstructionType;

typedef struct {
    InstructionType type;

    char target[16];
    char dep1[16];
    char dep2[16];

    double x, y;
	double dx, dy;
} Instruction;

FILE *openFile(char *fileName)
{
	char filePath[128];

	snprintf(filePath, sizeof(filePath), "%s%s", INPUT_PATH, fileName);
	return fopen(filePath, "r");
}

int getOrCreateLocation(char* name)
{
    // Check whether it already exists
    for (int i = 0; i < numberOfLocations; i++)
    {
        if (strcmp(locations[i].name, name) == 0)
            return i;
    }

    // Otherwise create it
    int index = numberOfLocations++;

    strcpy(locations[index].name, name);
    locations[index].x = 0;
    locations[index].y = 0;
    locations[index].known = 0;

    return index;
}


Instruction parseInstruction(char* line)
{
    Instruction instruction = {0};

    if (strstr(line, "between") != NULL)
    {
        instruction.type = BETWEEN;

        sscanf(line, "%15s is between %15s and %15s",
               instruction.target,
               instruction.dep1,
               instruction.dep2);
    }
    else if (strstr(line, "from") != NULL)
    {
        instruction.type = RELATIVE;

		sscanf(line, "%15s is %lf,%lf from %15s",
			instruction.target,
			&instruction.dx,
			&instruction.dy,
			instruction.dep1);
    }
    else if (strstr(line, "at") != NULL)
    {
        instruction.type = ABSOLUTE;

        sscanf(line, "%15s is at %lf,%lf",
               instruction.target,
               &instruction.x,
               &instruction.y);
    }

    return instruction;
}

void registerLocations(Instruction instruction)
{
    getOrCreateLocation(instruction.target);

    if (instruction.type == RELATIVE ||
        instruction.type == BETWEEN)
    {
        getOrCreateLocation(instruction.dep1);
    }

    if (instruction.type == BETWEEN)
    {
        getOrCreateLocation(instruction.dep2);
    }
}


int solveInstruction(Instruction instruction)
{
    int t = findLocation(instruction.target);
    int a = findLocation(instruction.dep1);
    int b = findLocation(instruction.dep2);

    if (t == -1)
        return 0;

    Location *target = &locations[t];

    if (instruction.type == ABSOLUTE)
    {
        if (target->known)
            return 0;

        target->x = instruction.x;
        target->y = instruction.y;
        target->known = 1;
        return 1;
    }

    if (instruction.type == RELATIVE)
    {
        if (a == -1)
            return 0;

        Location *dep = &locations[a];

        // Forward: target = dep + offset
        if (!target->known && dep->known)
        {
            target->x = dep->x + instruction.dx;
            target->y = dep->y + instruction.dy;
            target->known = 1;
            return 1;
        }

        // Backward: dep = target - offset
        if (target->known && !dep->known)
        {
            dep->x = target->x - instruction.dx;
            dep->y = target->y - instruction.dy;
            dep->known = 1;
            return 1;
        }
    }

    if (instruction.type == BETWEEN)
    {
        if (a == -1 || b == -1)
            return 0;

        Location *dep1 = &locations[a];
        Location *dep2 = &locations[b];

        // Forward: target = midpoint
        if (!target->known && dep1->known && dep2->known)
        {
            target->x = (dep1->x + dep2->x) / 2.0;
            target->y = (dep1->y + dep2->y) / 2.0;
            target->known = 1;
            return 1;
        }

        // Backward: dep1 = 2 * target - dep2
        if (target->known && !dep1->known && dep2->known)
        {
            dep1->x = 2 * target->x - dep2->x;
            dep1->y = 2 * target->y - dep2->y;
            dep1->known = 1;
            return 1;
        }

        // Backward: dep2 = 2 * target - dep1
        if (target->known && dep1->known && !dep2->known)
        {
            dep2->x = 2 * target->x - dep1->x;
            dep2->y = 2 * target->y - dep1->y;
            dep2->known = 1;
            return 1;
        }
    }

    return 0;
}


int findLocation(char* name)
{
    for (int i = 0; i < numberOfLocations; i++)
    {
        if (strcmp(locations[i].name, name) == 0)
            return i;
    }

    return -1;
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
	//////////////////////////////////////////////////////
	// Figure out which locations are needed

	char** instructions = malloc(MAX_INSTRUCTIONS * sizeof(char*));
	char temp[128];
	int numberOfInstructions = 0;
	Instruction parsed[MAX_INSTRUCTIONS];
	
	while(fgets(temp, sizeof(temp), file) != NULL)
	{
		instructions[numberOfInstructions] = malloc(sizeof(temp) + 1);
		strcpy(instructions[numberOfInstructions], temp);
		printf("%s", instructions[numberOfInstructions]);
		
		parsed[numberOfInstructions] = parseInstruction(temp);
		registerLocations(parsed[numberOfInstructions]);
    	numberOfInstructions++;
	}
	printf("\n");

	int progress;

	do
	{
		progress = 0;

		for (int i = 0; i < numberOfInstructions; i++)
		{
			if (solveInstruction(parsed[i]))
				progress++;
		}

		printf("Solved %d new locations\n", progress);

	} while (progress > 0);

	//JHH is between X and WQG
	int xIndex = findLocation("WQG");

	if (xIndex == -1)
	{
		printf("X doesn't exist in locations array\n");
	}
	else
	{
		printf("X known: %d\n", locations[xIndex].known);
		printf("X at %.0f, %.0f\n",
			locations[xIndex].x,
			locations[xIndex].y);
	}

	for (int i = 0; i < numberOfInstructions; i++)
	{
		if (strcmp(parsed[i].target, "X") == 0 ||
			strcmp(parsed[i].dep1, "X") == 0 ||
			strcmp(parsed[i].dep2, "X") == 0)
		{
			printf("Instruction %d: %s %s %s\n",
				i,
				parsed[i].target,
				parsed[i].dep1,
				parsed[i].dep2);
		}
	}

	printf("Done!\n");
	fclose(file);
	return 0;
}
