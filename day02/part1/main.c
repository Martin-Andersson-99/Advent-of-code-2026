#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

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

int main(void)
{
    //FILE *file = fopen("testInput1.txt", "r");
    //FILE *file = fopen("testInput2.txt", "r");
    //FILE *file = fopen("testInput3.txt", "r");
    FILE *file = fopen("input.txt", "r");

    if(file == NULL)
    {
        printf("Error opening file\n");
        return 1;
    }
    char program[1028];
    program[0] = 'r';

    while(fgets(program+sizeof(char), sizeof(program) - sizeof(char), file) != NULL) { }
    fclose(file);

    printf("%s\n", program);

    int ans = 0;
    int steps = 0;
    int i = 0;
    do
    {
        steps = getTravelDistance(program[i], program[i+1]); 
        i++;
        ans += steps;
    }
    while( steps != 0);

    //for(int i = 0; i < 10; i++)
    //{
    //    int steps = getTravelDistance(program[i], program[i+1]); 
    //    ans += steps;
    //    if( steps == 0)
    //    {
    //        break;
    //    }
    //}
    printf("ans = %d\n", ans);
    printf("Done!\n");
}
