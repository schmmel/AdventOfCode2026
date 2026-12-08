#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdint.h>

char seed[16];
int passwordStart;
int passwordLength;

char tree[4096];
int treeLength;

int main()
{
    FILE *fptr = fopen("input.txt", "r");

    fscanf(fptr, "Seed: %s\nPassword start: %d\nPassword length: %d\n", &seed, &passwordStart, &passwordLength);

    // printf("%s\n", seed);
    // printf("%d\n", passwordStart);
    // printf("%d\n", passwordLength);

    treeLength = strlen(seed);
    strcpy(tree, seed);

    // printf("%s\n", tree);

    int loop = 0;
    while (treeLength < passwordStart + passwordLength)
    {
        char tmp[loop+1];

        for (int i = 0; i < loop + 1; i++)
        {
            tmp[loop - i] = tree[loop + i];
            // printf("%s\n", tmp);
        }

        for (int i = 0; i < loop + 1; i++)
        {
            tree[treeLength++] = tmp[i];
        }

        loop++;

        // printf("%s\n", tree);
    }

    printf("part 1: ");
    for (int i = passwordStart - 1; i < passwordStart + passwordLength - 1; i++)
    {
        printf("%c", tree[i]);
    }
    printf("\n");

    long long part2PasswordStart = 100000000000000 + passwordStart;

    // for (int i = 0; i < passwordLength; i++)
    // {
    //     long long p = part2PasswordStart - 1 + i;
    //     long long root = (long long)sqrt(1 + 8 * p);
    //     long long k = (root - 1) / 2;

    //     long long remainder = p - k * (k + 1) / 2;

    //     printf("%lld ", root / 2);
    //     printf("%lld\n", remainder - );
    // }

    for (int i = 0; i < passwordLength; i++) 
    {
        long long p = part2PasswordStart - 1 + i;
    
        long long root = (long long)sqrt(1 + 8 * p) / 2;

        for (long long step = root + 1; step > 0; step--) 
        {
            long long previous_length = strlen(seed) + step * (step - 1) / 2;

            if (p >= previous_length)
            {
                p = 2 * step - 2 - (p - previous_length);
            }
        }

        printf("%c", seed[p]);
    }

    printf("\n");
    return 0;


    return 0;
}