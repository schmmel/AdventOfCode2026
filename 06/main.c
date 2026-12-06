#include <stdio.h>
#include <math.h>

int main()
{
    FILE *fptr = fopen("input.txt", "r");

    char inputBuffer[512];

    int highestNumber = 0;
    int inputs[9999][5] = {0};

    while (fgets(inputBuffer, sizeof(inputBuffer), fptr))
    {        
        int commaCount = 0;
        int i = 0;
        while(inputBuffer[i] != '\n')
        {
            if (inputBuffer[i] == ',')
            {
                commaCount++;
            }

            i++;
        }

        int firstLight;
        sscanf(inputBuffer, "%d", &firstLight);
        if (firstLight > highestNumber)
        {
            highestNumber = firstLight;
        }

        switch (commaCount)
        {
            case 0:
                inputs[firstLight][0] = 1;
                sscanf(inputBuffer, "%d-%d", &firstLight, &inputs[firstLight][1]);
                break;
            case 1:
                inputs[firstLight][0] = 2;
                sscanf(inputBuffer, "%d-%d,%d", &firstLight, &inputs[firstLight][1], &inputs[firstLight][2]);
                break;
            case 2:
                inputs[firstLight][0] = 3;
                sscanf(inputBuffer, "%d-%d,%d,%d", &firstLight, &inputs[firstLight][1], &inputs[firstLight][2], &inputs[firstLight][3]);
                break;
            case 3:
                inputs[firstLight][0] = 4;
                sscanf(inputBuffer, "%d-%d,%d,%d,%d", &firstLight, &inputs[firstLight][1], &inputs[firstLight][2], &inputs[firstLight][3], &inputs[firstLight][4]);
                break;
        }

        // printf("%d %d %d %d %d %d\n", firstLight, inputs[firstLight][0], inputs[firstLight][1], inputs[firstLight][2], inputs[firstLight][3], inputs[firstLight][4]);
    }

    int connections[9999][5] = {0};

    for (int i = 1; i <= highestNumber; i++)
    {
        for (int j = 1; j <= inputs[i][0]; j++)
        {
            connections[i][0]++;
            connections[i][connections[i][0]] = inputs[i][j];

            connections[inputs[i][j]][0]++;
            connections[inputs[i][j]][connections[inputs[i][j]][0]] = i;
        }
    }

    int totalLights = 0;
    for (int i = 1; i <= highestNumber; i++)
    {
        if (connections[i][0] > 0)
        {
            totalLights++;

            // printf("%d %d %d %d %d %d\n", i, connections[i][0], connections[i][1], connections[i][2], connections[i][3], connections[i][4]);
        }
    }

    int grid[500][500] = {0};
    int placed[9999] = {0};

    int gridSize = (int)sqrt(totalLights);

    for (int i = 1; i <= highestNumber; i++)
    {
        if (connections[i][0] == 2)
        {
            grid[0][0] = i;
            placed[i] = 1;
            grid[0][1] = connections[i][1];
            placed[connections[i][1]] = 1;
            grid[1][0] = connections[i][2];
            placed[connections[i][2]] = 1;
            break;   
        }
    }

    for (int i = 1; i < gridSize * 2; i++)
    {
        for (int j = 1; j <= connections[grid[0][i]][0]; j++)
        {
            if (!placed[connections[grid[0][i]][j]])
            {
                int matches = 0;
                for (int k = 1; k <= connections[grid[1][i-1]][0]; k++)
                {
                    if (connections[grid[0][i]][j] == connections[grid[1][i-1]][k])
                    {
                        matches++;
                        break;
                    }
                }

                if (matches == 0)
                {
                    grid[0][i+1] = connections[grid[0][i]][j];
                    placed[connections[grid[0][i]][j]] = 1;
                }
            }
        }

        for (int j = 1; j <= connections[grid[i][0]][0]; j++)
        {
            if (!placed[connections[grid[i][0]][j]])
            {
                int matches = 0;
                for (int k = 1; k <= connections[grid[i-1][1]][0]; k++)
                {
                    if (connections[grid[i][0]][j] == connections[grid[i-1][1]][k])
                    {
                        matches++;
                        break;
                    }
                }

                if (matches == 0)
                {
                    grid[i+1][0] = connections[grid[i][0]][j];
                    placed[connections[grid[i][0]][j]] = 1;
                }
            }
        }

        for (int j = 0; j < i; j++)
        {
            // printf("%d\n", grid[j][i - j]);

            for (int k = 1; k <= connections[grid[j][i - j]][0]; k++)
            {
                // printf("%d %d\n", connections[grid[j][i - j]][k], placed[connections[grid[j][i - j]][k]]);

                if (!placed[connections[grid[j][i - j]][k]])
                {
                    // printf("%d\n", connections[grid[j][i - j]][k]);

                    grid[j+1][i - j] = connections[grid[j][i - j]][k];
                    placed[connections[grid[j][i - j]][k]] = 1;
                    break;
                }
            }
        }
    }

    int id1[2];
    int id2[2];
    int id3[2];
    int id2026[2];

    for (int i = 0; i < gridSize; i++)
    {
        for (int j = 0; j < gridSize; j++)
        {
            switch (grid[i][j])
            {
                case 1:
                    id1[0] = i + 20;
                    id1[1] = -j + gridSize + 25;
                    break;
                case 2:
                    id2[0] = i + 20;
                    id2[1] = -j + gridSize + 25;
                    break;
                case 3:
                    id3[0] = i + 20;
                    id3[1] = -j + gridSize + 25;
                    break;
                case 2026:
                    id2026[0] = i + 20;
                    id2026[1] = -j + gridSize + 25;
                    break;
            }

            // printf("%4d ", grid[i][j]);
        }
        // printf("\n");
    }

    // printf("%d %d\n", id1[0], id1[1]);
    // printf("%d %d\n", id2[0], id2[1]);
    // printf("%d %d\n", id3[0], id3[1]);
    // printf("%d %d\n", id2026[0], id2026[1]);

    printf("part 1: %d\n", grid[gridSize / 2][gridSize / 2]);
    printf("part 2: %d,%d\n", id2026[0], id2026[1]);

    return 0;
}