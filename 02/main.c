#include <stdio.h>

#define MAXLENGTH 2000

int main()
{
    FILE *fptr = fopen("input.txt", "r");

    int program[MAXLENGTH] = {0};

    char programBuffer[MAXLENGTH];
    fgets(programBuffer, sizeof(programBuffer), fptr);

    int instructionCount = -1;
    int reading = 1;

    while (reading)
    {
        instructionCount++;
        switch (programBuffer[instructionCount])
        {
            case 'r':
                program[instructionCount] = 0;
                break;
            case 'o':
                program[instructionCount] = 1;
                break;
            case 'y':
                program[instructionCount] = 2;
                break;
            case 'g':
                program[instructionCount] = 3;
                break;
            case 'b':
                program[instructionCount] = 4;
                break;
            case 'v':
                program[instructionCount] = 5;
                break;
            case '\n':
                reading = 0;
                break;
        }
    }

    int totalDistance = 0;
    int currentPos = 0;

    for (int i = 0; i < instructionCount; i++)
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
    for (int i = 0; i < instructionCount; i++)
    {
        frequencies[program[i]]++;
    }

    int rearrangedDistance = 1;

    for (int i = 0; i < 6; i++)
    {
        rearrangedDistance += frequencies[i] * 6 - 1;

        printf("%d\n", frequencies[i]);

    }

    printf("part 2: %d\n", rearrangedDistance);

    return 0;
}