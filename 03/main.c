#include <stdio.h>

#define MAPSIZE 141

int main()
{
    FILE *fptr = fopen("input.txt", "r");

    int map[MAPSIZE][MAPSIZE] = {0};

    char mapBuffer[MAPSIZE + 2];

    for (int i = 0; i < MAPSIZE; i++)
    {
        fgets(mapBuffer, sizeof(mapBuffer), fptr);

        for (int j = 0; j < MAPSIZE; j++)
        {
            if (mapBuffer[j] == '#')
            {
                map[i][j] = 1;
            }
        }
    }

    // for (int i = 0; i < MAPSIZE; i++)
    // {
    //     for (int j = 0; j < MAPSIZE; j++)
    //     {
    //         printf("%d", map[i][j]);
    //     }

    //     printf("\n");
    // }

    int totalSquares = 0;    

    for (int i = 0; i < MAPSIZE - 1; i++)
    {
        for (int j = 0; j < MAPSIZE - 1; j++)
        {
            if (map[i][j])
            {
                for (int k = i + 1; k < MAPSIZE; k++)
                {
                    if (map[k][j])
                    {
                        int delta = k - i;

                        if (j + delta < MAPSIZE)
                        {
                            if (map[i][j + delta] && map[k][j + delta])
                            {
                                totalSquares++;
                            }
                        }
                    }
                }
            }
        }
    }

    printf("part 1: %d\n", totalSquares);

    int totalSquaresPart2 = 0;  

    for (int i = 0; i < MAPSIZE; i++)
    {
        for (int j = 0; j < MAPSIZE; j++)
        {
            if (map[i][j])
            {
                for (int k = i; k < MAPSIZE; k++)
                {
                    for (int l = j + 1; l < MAPSIZE; l++)
                    {
                        if (map[k][l])
                        {
                            int d1 = k - i;
                            int d2 = l - j;
                            
                            if (i + d2 < MAPSIZE &&
                                i + d2 >= 0 &&
                                j - d1 < MAPSIZE &&
                                j - d1 >= 0 &&
                                k + d2 < MAPSIZE &&
                                k + d2 >= 0 &&
                                l - d1 < MAPSIZE &&
                                l - d1 >= 0)
                            {
                                if (map[i + d2][j - d1] && map[k + d2][l - d1])
                                {
                                    totalSquaresPart2++;
                                }
                            }
                        }
                    }
                    // if (map[k][j])
                    // {
                    //     int delta = k - i;

                    //     if (j + delta < MAPSIZE)
                    //     {
                    //         if (map[i][j + delta] && map[k][j + delta])
                    //         {
                    //             totalSquaresPart2++;
                    //         }
                    //     }
                    // }
                }
            }
        }
    }

    printf("part 2: %d\n", totalSquaresPart2);

    return 0;
}