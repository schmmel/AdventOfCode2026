#include <stdio.h>
#include <string.h>

#define GRIDSIZE 6

#define UP 1
#define DOWN 2
#define LEFT 4
#define RIGHT 8

int grid[GRIDSIZE + 2][GRIDSIZE + 2] = {0};

unsigned int possible[GRIDSIZE + 2][GRIDSIZE + 2];

int dir1[4] = {-1, 1, 0, 0};
int dir2[4] = {0, 0, -1, 1};

int direction[4] = {UP, DOWN, LEFT, RIGHT};
int opposite[4] = {DOWN, UP, RIGHT, LEFT};

int connections(int tile)
{
    switch (tile)
    {
        case 2:
            return UP | DOWN;
        case 3:
            return LEFT | RIGHT;
        case 4:
            return DOWN | RIGHT;
        case 5:
            return DOWN | LEFT;
        case 6:
            return UP | RIGHT;
        case 7:
            return UP | LEFT;
    }

    return 0;
}

int countPossibilities(unsigned int p)
{
    int count = 0;

    for (int t = 2; t <= 7; t++)
    {
        if (p & (1u << t))
        {
            count++;
        }
    }
    
    return count;
}

int getTile(unsigned int p)
{
    for (int t = 2; t <= 7; t++)
    {
        if (p & (1u << t))
        {
            return t;
        }
    }

    return 0;
}

int canConnect(int i, int j, int tile, int d)
{
    int ni = i + dir1[d];
    int nj = j + dir2[d];

    int connectsHere = (connections(tile) & direction[d]) != 0;

    if (grid[ni][nj] == 0)
    {
        return !connectsHere;
    }

    for (int t = 2; t <= 7; t++)
    {
        if (!(possible[ni][nj] & (1u << t)))
        {
            continue;
        }

        int connectsThere = (connections(t) & opposite[d]) != 0;

        if (connectsHere == connectsThere)
        {
            return 1;
        }
    }

    return 0;
}

int propagate()
{
    int changed = 1;

    while (changed)
    {
        changed = 0;

        for (int i = 1; i <= GRIDSIZE; i++)
        {
            for (int j = 1; j <= GRIDSIZE; j++)
            {
                if (grid[i][j] == 0)
                {
                    continue;
                }

                unsigned int old = possible[i][j];
                unsigned int updated = old;

                for (int t = 2; t <= 7; t++)
                {
                    if (!(old & (1u << t)))
                        continue;

                    for (int d = 0; d < 4; d++)
                    {
                        if (!canConnect(i, j, t, d))
                        {
                            updated &= ~(1u << t);
                            break;
                        }
                    }
                }

                if (updated == 0)
                    return 0;

                if (updated != old)
                {
                    possible[i][j] = updated;
                    changed = 1;
                }
            }
        }
    }

    return 1;
}

int isLoop()
{
    int visited[GRIDSIZE + 2][GRIDSIZE + 2] = {0};

    int queue[(GRIDSIZE + 2) * (GRIDSIZE + 2)];
    int head = 0;
    int tail = 0;

    int totalTiles = 0;

    int startI = -1;
    int startJ = -1;

    for (int i = 1; i <= GRIDSIZE; i++)
    {
        for (int j = 1; j <= GRIDSIZE; j++)
        {
            if (grid[i][j] != 0)
            {
                totalTiles++;

                if (startI == -1)
                {
                    startI = i;
                    startJ = j;
                }
            }
        }
    }

    if (startI == -1)
    {
        return 0;
    }

    queue[tail++] = startI * (GRIDSIZE + 2) + startJ;
    visited[startI][startJ] = 1;

    int reached = 0;

    while (head < tail)
    {
        int current = queue[head++];

        int i = current / (GRIDSIZE + 2);
        int j = current % (GRIDSIZE + 2);

        reached++;

        int tile = getTile(possible[i][j]);
        int mask = connections(tile);

        for (int d = 0; d < 4; d++)
        {
            if (!(mask & direction[d]))
                continue;

            int ni = i + dir1[d];
            int nj = j + dir2[d];

            if (visited[ni][nj])
            {
                continue;
            }

            int neighbour = getTile(possible[ni][nj]);

            if (!(connections(neighbour) & opposite[d]))
            {
                return 0;                
            }

            visited[ni][nj] = 1;
            queue[tail++] = ni * (GRIDSIZE + 2) + nj;
        }
    }

    return reached == totalTiles;
}

int solve()
{
    if (!propagate())
    {
        return 0;
    }

    int bestI = -1;
    int bestJ = -1;
    int bestCount = 7;

    for (int i = 1; i <= GRIDSIZE; i++)
    {
        for (int j = 1; j <= GRIDSIZE; j++)
        {
            if (grid[i][j] == 0)
            {
                continue;
            }

            int count = countPossibilities(possible[i][j]);

            if (count > 1 && count < bestCount)
            {
                bestCount = count;
                bestI = i;
                bestJ = j;
            }
        }
    }

    if (bestI == -1)
    {
        return isLoop();
    }

    unsigned int saved[GRIDSIZE + 2][GRIDSIZE + 2];
    memcpy(saved, possible, sizeof(possible));

    for (int t = 2; t <= 7; t++)
    {
        if (!(saved[bestI][bestJ] & (1u << t)))
        {
            continue;
        }

        memcpy(possible, saved, sizeof(possible));

        // Assume this tile has orientation t.
        possible[bestI][bestJ] = 1u << t;

        // Recursively solve.
        if (solve())
        {
            return 1;
        }
    }

    memcpy(possible, saved, sizeof(possible));

    return 0;
}

int main()
{
    FILE *fptr = fopen("input.txt", "r");

    char buffer[512];

    for (int i = 1; i <= GRIDSIZE; i++)
    {
        fgets(buffer, sizeof(buffer), fptr);
        for (int j = 1; j <= GRIDSIZE; j++)
        {
            switch (buffer[j-1])
            {
                case '#':
                    grid[i][j] = 0;
                    break;
                case '.':
                    grid[i][j] = 1;
                    break;
                case '|':
                    grid[i][j] = 2;
                    break;
                case '-':
                    grid[i][j] = 3;
                    break;
                case 'F':
                    grid[i][j] = 4;
                    break;
                case '7':
                    grid[i][j] = 5;
                    break;
                case 'L':
                    grid[i][j] = 6;
                    break;
                case 'J':
                    grid[i][j] = 7;
                    break;
            }
        }
    }

    // for (int i = 0; i <= GRIDSIZE + 1; i++)
    // {
    //     for (int j = 0; j <= GRIDSIZE + 1; j++)
    //     {
    //         printf("%c", "#.|-F7LJ"[grid[i][j]]);
    //     }
    //     printf("\n");
    // }
    // printf("\n");

    int changed = 1;

    while (changed)
    {
        changed = 0;

        // for (int i = 0; i <= GRIDSIZE + 1; i++)
        // {
        //     for (int j = 0; j <= GRIDSIZE + 1; j++)
        //     {
        //         printf("%c", "#.|-F7LJ"[grid[i][j]]);
        //     }
        //     printf("\n");
        // }
        // printf("\n");
        
        for (int i = 1; i <= GRIDSIZE; i++)
        {
            for (int j = 1; j <= GRIDSIZE; j++)
            {
                // if unknown
                if (grid[i][j] == 1)
                {
                    // conflicts?
                    int up = 0;
                    int down = 0;
                    int left = 0;
                    int right = 0;

                    // tile above
                    if (grid[i-1][j] == 0 ||
                        grid[i-1][j] == 3 ||
                        grid[i-1][j] == 6 ||
                        grid[i-1][j] == 7)
                    {
                        up = 1;
                    } else if (grid[i-1][j] == 1)
                    {
                        up = 2;
                    }

                    // tile below
                    if (grid[i+1][j] == 0 ||
                        grid[i+1][j] == 3 ||
                        grid[i+1][j] == 4 ||
                        grid[i+1][j] == 5)
                    {
                        down = 1;
                    } else if (grid[i+1][j] == 1)
                    {
                        down = 2;
                    }

                    // tile left
                    if (grid[i][j-1] == 0 ||
                        grid[i][j-1] == 2 ||
                        grid[i][j-1] == 5 ||
                        grid[i][j-1] == 7)
                    {
                        left = 1;
                    } else if (grid[i][j-1] == 1)
                    {
                        left = 2;
                    }

                    // tile right
                    if (grid[i][j+1] == 0 ||
                        grid[i][j+1] == 2 ||
                        grid[i][j+1] == 4 ||
                        grid[i][j+1] == 6)
                    {
                        right = 1;
                    } else if (grid[i][j+1] == 1)
                    {
                        right = 2;
                    }

                    // |
                    if ((up == 0 && down == 0) ||
                        (left == 1 && right == 1))
                    {
                        grid[i][j] = 2;
                        changed = 1;
                    }

                    // -
                    if ((left == 0 && right == 0) ||
                        (up == 1 && down == 1))
                    {
                        grid[i][j] = 3;
                        changed = 1;
                    }

                    // F
                    if ((up == 1 && left == 1) ||
                        (down == 0 && right == 0))
                    {
                        grid[i][j] = 4;
                        changed = 1;
                    }

                    // 7
                    if ((up == 1 && right == 1) ||
                        (down == 0 && left == 0))
                    {
                        grid[i][j] = 5;
                        changed = 1;
                    }

                    // L
                    if ((down == 1 && left == 1) ||
                        (up == 0 && right == 0))
                    {
                        grid[i][j] = 6;
                        changed = 1;
                    }

                    // J
                    if ((down == 1 && right == 1) ||
                        (up == 0 && left == 0))
                    {
                        grid[i][j] = 7;
                        changed = 1;
                    }
                }
            }
        }
    }

    long long microseconds = 0;

    for (int i = 0; i <= GRIDSIZE + 1; i++)
    {
        for (int j = 0; j <= GRIDSIZE + 1; j++)
        {
            int multiplier = 0;

            switch (grid[i][j])
            {
                case 2:
                    multiplier = 2;
                    break;
                case 3:
                    multiplier = 3;
                    break;
                case 4:
                    multiplier = 5;
                    break;
                case 5:
                    multiplier = 7;
                    break;
                case 6:
                    multiplier = 11;
                    break;
                case 7:
                    multiplier = 13;
                    break;
            }

            microseconds += multiplier * (i + (1000 * (j - 1)));

            // printf("%c", "#.|-F7LJ"[grid[i][j]]);
        }
        // printf("\n");
    }

    printf("part 1: %lld\n", microseconds);

    microseconds = 0;

    for (int i = 1; i <= GRIDSIZE; i++)
    {
        for (int j = 1; j <= GRIDSIZE; j++)
        {
            if (grid[i][j] == 0)
            {
                possible[i][j] = 0;
            } else if (grid[i][j] == 1)
            {
                possible[i][j] = 0;

                for (int t = 2; t <= 7; t++)
                {
                    possible[i][j] |= 1u << t;
                }
            } else
            {
                possible[i][j] = 1u << grid[i][j];
            }
        }
    }

    if (solve())
    {
        for (int i = 0; i <= GRIDSIZE + 1; i++)
        {
            for (int j = 0; j <= GRIDSIZE + 1; j++)
            {
                int tile = getTile(possible[i][j]);
                // printf("%c", "#.|-F7LJ"[tile]);

                int multiplier = 0;

                switch (tile)
                {
                    case 2:
                        multiplier = 2;
                        break;
                    case 3:
                        multiplier = 3;
                        break;
                    case 4:
                        multiplier = 5;
                        break;
                    case 5:
                        multiplier = 7;
                        break;
                    case 6:
                        multiplier = 11;
                        break;
                    case 7:
                        multiplier = 13;
                        break;
                }

                microseconds += multiplier * (i + (1000 * (j - 1)));
            }

            // printf("\n");
        }
    }

    printf("part 2: %d\n", microseconds);

    return 0;
}