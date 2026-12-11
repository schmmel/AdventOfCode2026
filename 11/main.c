#include <stdio.h>

int main()
{
    FILE *fptr = fopen("input.txt", "r");

    long long accumulator = 2026;

    char buffer[512];

    while(fgets(buffer, sizeof(buffer), fptr))
    {
        int bufferI = 6;

        char operator = {0};
        long long numbers[2] = {0};

        if (buffer[6] == 'a')
        {
            sscanf(buffer, "acc = acc + %lld if acc %c %lld", &numbers[0], &operator, &numbers[1]);
            // printf("%d %c %d\n", numbers[0], operator, numbers[1]);

            if (operator == '<')
            {
                if (accumulator < numbers[1])
                {
                    accumulator += numbers[0];
                }
            } else if (operator == '>')
            {
                if (accumulator > numbers[1])
                {
                    accumulator += numbers[0];
                }
            } else
            {
                accumulator += numbers[0];
            }

            
        } else
        {
            sscanf(buffer, "acc = %lld - acc if acc %c %lld", &numbers[0], &operator, &numbers[1]);
            // printf("%d %c %d\n", numbers[0], operator, numbers[1]);

            if (operator == '<')
            {
                if (accumulator < numbers[1])
                {
                    accumulator = numbers[0] - accumulator;
                }
            } else if (operator == '>')
            {
                if (accumulator > numbers[1])
                {
                    accumulator = numbers[0] - accumulator;
                }
            } else
            {
                accumulator = numbers[0] - accumulator;
            }
        }

        // printf("%c\n", buffer[bufferI]);
    }

    printf("part 1: %lld\n", accumulator);

    return 0;
}