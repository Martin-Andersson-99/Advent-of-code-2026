#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

typedef struct
{
    char color;
    int value;
} program_type;

char getCharValue(char c)
{
    switch (c)
    {
        case 'r':
        return 1;
        break;
        case 'o':
        return 2;
        break;
        case 'y':
        return 3;
        break;
        case 'g':
        return 4;
        break;
        case 'b':
        return 5;
        break;
        case 'v':
        return 6;
        break;
        default:
        return 0;
    }
}

// red (r), orange (o), yellow (y), green (g), blue (b), and violet (v)
int getTravelDistance(char startChar, char endChar)
{
    int startNum;
    int endNum;
    int ans;
    switch (startChar)
    {

        case 'r':
        startNum = 1;
        break;
        case 'o':
        startNum = 2;
        break;
        case 'y':
        startNum = 3;
        break;
        case 'g':
        startNum = 4;
        break;
        case 'b':
        startNum = 5;
        break;
        case 'v':
        startNum = 6;
        break;
        default:
        return 0;
    }

    switch (endChar)
    {    
        case 'r':
        endNum = 1;
        break;
        case 'o':
        endNum = 2;
        break;
        case 'y':
        endNum = 3;
        break;
        case 'g':
        endNum = 4;
        break;
        case 'b':
        endNum = 5;
        break;
        case 'v':
        endNum = 6;
        break;
        default:
        return 0;
    }
    
    
    // Two numbers
    if(endNum <= startNum)
    {
        ans = endNum - startNum + 6; 
    }
    else
    {
        ans = endNum -  startNum;
    }
    printf("The distance between %c and %c is %d\n", startChar, endChar, ans);
    return ans;
}

//int comp(const void* a,const void* b) {
//    const program_type* x = a;
//    const program_type* y = b;
//  	return x->value - y->value;
//}

int comp(const void* a, const void* b)
{
    const program_type* x = a;
    const program_type* y = b;

    if (x->color == 'r') return -1;
    if (y->color == 'r') return 1;

    return y->value - x->value;
}

void printProgramAry(program_type *progAry, int indices)
{
    for(int i = 0; i < indices; i++)
    {
        printf("%c : %d\n", progAry[i].color, progAry[i].value);
    }
}

int main(void)
{
    //FILE *file = fopen("testInput1.txt", "r"); // 33
    //FILE *file = fopen("testInput2.txt", "r"); // 55
    //FILE *file = fopen("testInput3.txt", "r"); // 103
    FILE *file = fopen("input.txt", "r");

    if(file == NULL)
    {
        printf("Error opening file\n");
        return 1;
    }
    program_type programAry[1028];
    char program[1028];
    program[0] = 'r';

    while(fgets(program+sizeof(char), sizeof(program) - sizeof(char), file) != NULL) { }
    fclose(file);


    printf("Original program:\n%s\n", program);
    
    // fill ary
    int fillIndex = 0;
    while(program[fillIndex] != ' ')
    {
        programAry[fillIndex].color = program[fillIndex];
        programAry[fillIndex].value = getCharValue(program[fillIndex]);
        printf("%c : %d\n", programAry[fillIndex].color, programAry[fillIndex].value);
        fillIndex++;
        if(getCharValue(program[fillIndex]) == 0) { break; }
    }
    printf("===============\n");
    //                1  2  3  4  5  6
    // Rearrange red (r)(o)(y)(g)(b)(v)
    // sort with q sort in descending order based on index in list

    qsort(programAry, fillIndex, sizeof(programAry[0]), comp);

    printProgramAry(programAry, fillIndex);

    int ans = 0;
    int steps = 0;
    int i = 0;
    do
    {
        steps = getTravelDistance(programAry[i].color, programAry[i+1].color); 
        i++;
        ans += steps;
    }
    while( steps != 0);
    //do
    //{
    //    steps = getTravelDistance(program[i], program[i+1]); 
    //    i++;
    //    ans += steps;
    //}
    //while( steps != 0);

    
    printf("ans = %d\n", ans);
    printf("Done!\n");
}
