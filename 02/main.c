#include <stdio.h>

#define INSTRUCTIONCOUNT 1002

int main()
{
    FILE *fptr = fopen("input.txt", "r");

    int program[INSTRUCTIONCOUNT] = {0};

    char programBuffer[2000];
    fgets(programBuffer, sizeof(programBuffer), fptr);

    for (int i = 0; i < INSTRUCTIONCOUNT; i++)
    {
        switch (programBuffer[i])
        {
            case 'r':
                program[i] = 0;
                break;
            case 'o':
                program[i] = 1;
                break;
            case 'y':
                program[i] = 2;
                break;
            case 'g':
                program[i] = 3;
                break;
            case 'b':
                program[i] = 4;
                break;
            case 'v':
                program[i] = 5;
                break;
        }
        // printf("%d", program[i]);
    }

    int totalDistance = 0;
    int currentPos = 0;

    for (int i = 0; i < INSTRUCTIONCOUNT; i++)
    {
        int delta = program[i] - currentPos;
        currentPos = program[i];

        if (delta <= 0)
        {
            totalDistance += (6 + delta);
        } else if (delta > 0)
        {
            totalDistance += delta;
        }
    }

    printf("part 1: %d\n", totalDistance);

    int frequencies[6] = {0};
    for (int i = 0; i < INSTRUCTIONCOUNT; i++)
    {
        frequencies[program[i]]++;
    }

    int rearrangedDistance = 1;

    for (int i = 6; i > 0; i--)
    {
        int j = i;
        if (i == 6)
        {
            j = 0;
        }

        if (frequencies[j] > 0)
        {
            rearrangedDistance += frequencies[j] * 6 - 1;
        }

        if (frequencies[j-1] == 0 && i > 1) {
            rearrangedDistance -= 1;
        }

        printf("%d\n", frequencies[j]);

    }

    printf("part 2: %d\n", rearrangedDistance);

    return 0;
}