#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

// Create array to store input
// Sort array
// remove duplicates?
// read top three elements

typedef struct 
{
    int ids[2000];
    int numIds;
}Ids_type;

typedef struct 
{
    int number;
    int Occurances;
}Occurance_type;

int comp(const void* a,const void* b) {
  	return *(int*)b - *(int*)a;
}

int compOccurances(const void* a,const void* b) {
    const Occurance_type* x = a;
    const Occurance_type* y = b;
  	return y->Occurances - x->Occurances;
}


void printIds(Ids_type* ids_ptr)
{
    printf("start\n");
    for (size_t i = 0; i < (size_t)ids_ptr->numIds; i++)
    {
        printf("%d\n", ids_ptr->ids[i]);
    }
    printf("end\n");
}

int getUniqueNums(Ids_type* ids_ptr)
{
    int currentNum = ids_ptr->ids[0];
    int ans = 1;
    
    for (size_t i = 0; i < (size_t)ids_ptr->numIds; i++)
    {
        if(ids_ptr->ids[i] != currentNum)
        {
            currentNum = ids_ptr->ids[i];
            ans++;
        }
    }
    printf("There are %d different numbers\n", ans);
    return ans;
}

int getOccurances(Ids_type* ids_ptr, Occurance_type* occurance_ptr)
{
    int occurances = 0;
    int index = -1;
    int oldValue = 0;

    for (int i = 0; i < ids_ptr->numIds; i++)
    {
        int newValue = ids_ptr->ids[i];

        if (newValue != oldValue)
        {
            index++;
            occurance_ptr[index].number = newValue;
            occurances = 0;
        }

        occurances++;
        occurance_ptr[index].Occurances = occurances;

        oldValue = newValue;
    }

    return index + 1;
}

void printOccurances(Occurance_type* occurance_ptr, int nums)
{
    for (int i = 0; i < nums; i++)
    {
        printf("%d \t %d\n", occurance_ptr[i].number, occurance_ptr[i].Occurances);
    }
    printf("=============\n");
}

int main(void)
{
    //FILE *file = fopen("testInput.txt", "r");
    FILE *file = fopen("Input.txt", "r");
    Ids_type train;
    train.numIds = 0;
    int numberOfUniqueNumbers;

    if(file == NULL)
    {
        printf("Error opening file\n");
        return 1;
    }
    char line[256];

    while(fgets(line, sizeof(line), file) != NULL)
    {
        if (sscanf(line, "%d", &train.ids[train.numIds++]) != 1)
        {
            printf("failed to convert to integer\n");
        }
    }
    fclose(file);
    // Sort train.ids[]
    qsort(train.ids, train.numIds, sizeof(int), comp);
    printIds(&train);
    
    numberOfUniqueNumbers = getUniqueNums(&train);
    Occurance_type *Occurances = malloc(sizeof(Occurance_type) * numberOfUniqueNumbers);
    if(Occurances == NULL) { printf("Malloc Error!\n"); }

    // Get occurances 
    getOccurances(&train, Occurances);
    // sort based on occurances
    printOccurances(Occurances, numberOfUniqueNumbers);
    qsort(Occurances, numberOfUniqueNumbers, sizeof(Occurance_type), compOccurances);

    printOccurances(Occurances, numberOfUniqueNumbers);

    printf("last = %d %d %d\n", Occurances[numberOfUniqueNumbers-1].number,
                          Occurances[numberOfUniqueNumbers-2].number,
                          Occurances[numberOfUniqueNumbers-3].number);

    printf("ans = %d\n", Occurances[numberOfUniqueNumbers - 1].number * 
                         Occurances[numberOfUniqueNumbers - 2].number * 
                         Occurances[numberOfUniqueNumbers - 3].number);

    free(Occurances);
    printf("Done!\n");
}
