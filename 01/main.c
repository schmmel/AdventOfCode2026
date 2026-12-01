#include <stdio.h>

int main()
{
    FILE *fptr = fopen("input.txt", "r");

    int idOccurences[999] = {0};

    int currentId;
    while (fscanf(fptr, "%d", &currentId) == 1)
    {
        idOccurences[currentId]++;
    }

    int firstHighest = 0;
    int secondHighest = 0;
    int thirdHighest = 0;

    for (int i = 0; i < 1000; i++)
    {
        if (idOccurences[i] >= idOccurences[firstHighest])
        {
            thirdHighest = secondHighest;
            secondHighest = firstHighest;
            firstHighest = i;
        } else if (idOccurences[i] >= idOccurences[secondHighest])
        {
            thirdHighest = secondHighest;
            secondHighest = i;
        } else if (idOccurences[i] >= idOccurences[thirdHighest])
        {
            thirdHighest = i;
        }
    }

    int firstLowest = 0;
    int secondLowest = 0;
    int thirdLowest = 0;

    idOccurences[0] = 9999;

    for (int i = 0; i < 1000; i++)
    {
        if (idOccurences[i] <= idOccurences[firstLowest] &&
            idOccurences[i] > 0)
        {
            thirdLowest = secondLowest;
            secondLowest = firstLowest;
            firstLowest = i;
        } else if (idOccurences[i] <= idOccurences[secondLowest] &&
            idOccurences[i] > 0)
        {
            thirdLowest = secondLowest;
            secondLowest = i;
        } else if (idOccurences[i] <= idOccurences[thirdLowest] &&
            idOccurences[i] > 0)
        {
            thirdLowest = i;
        }
    }

    printf("part 1: %d * %d * %d = %d\n", firstHighest, secondHighest, thirdHighest, firstHighest * secondHighest * thirdHighest);
    printf("part 2: %d * %d * %d = %d\n", firstLowest, secondLowest, thirdLowest, firstLowest * secondLowest * thirdLowest);


    return 0;
}