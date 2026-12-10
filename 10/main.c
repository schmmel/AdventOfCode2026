#include <stdio.h>
#include <string.h>
#include <stdint.h>

#define MAXREGIONS 5
#define MAXSTATES 1000000
#define MAXROBOTS 12

#define HASHSIZE (1 << 22)

uint64_t visited[HASHSIZE];
unsigned char occupied[HASHSIZE];

typedef struct {
    int positions[MAXROBOTS][2];

    int parent;
    int direction;
} State;

int regionCount = 0;
int regions[MAXREGIONS][100][100] = {0};
int regionSize[MAXREGIONS][2] = {0};

int gridSize[MAXREGIONS] = {0};

int robotCount[MAXREGIONS] = {0};
int robotPos[MAXREGIONS][MAXROBOTS][2] = {0};

int shelterCount[MAXREGIONS] = {0};
int shelterPos[MAXREGIONS][MAXROBOTS][2] = {0};

int shelterDistance[MAXREGIONS][100][100] = {0};

State states[MAXSTATES];

uint32_t hash(uint64_t x)
{
    x ^= x >> 30;
    x *= 0xbf58476d1ce4e5b9ULL;
    x ^= x >> 27;
    x *= 0x94d049bb133111ebULL;
    x ^= x >> 31;

    return x & (HASHSIZE - 1);
}

uint64_t encodeState(State *state, int region)
{
    uint64_t id = 0;
    for (int i = 0; i < robotCount[region]; i++)
    {
        int position = state->positions[i][0] * gridSize[region] + state->positions[i][1];

        id = id * (gridSize[region] * gridSize[region]) + position;
    }

    return id;
}

int addVisited(uint64_t id)
{
    uint32_t index = hash(id);

    while (occupied[index])
    {
        if (visited[index] == id)
            return 0;

        index = (index + 1) & (HASHSIZE - 1);
    }

    occupied[index] = 1;
    visited[index] = id;

    return 1;
}

int allInShelter(State *state, int region)
{
    for (int i = 0; i < robotCount[region]; i++)
    {
        int x = state->positions[i][0];
        int y = state->positions[i][1];

        if (regions[region][x][y] != 3)
        {
            return 0;
        }
    }

    return 1;
}

void moveRobots(State *next, State *current, int region, int direction)
{
    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};

    for (int i = 0; i < robotCount[region]; i++)
    {
        int x = current->positions[i][0];
        int y = current->positions[i][1];

        int nx = x + dx[direction];
        int ny = y + dy[direction];

        if (regions[region][nx][ny] != 1)
        {
            next->positions[i][0] = nx;
            next->positions[i][1] = ny;
        }
        else
        {
            next->positions[i][0] = x;
            next->positions[i][1] = y;
        }
    }
}

int uniqueState(State *a, State *b, int region)
{
    for (int i = 0; i < robotCount[region]; i++)
    {
        if (a->positions[i][0] != b->positions[i][0] ||
            a->positions[i][1] != b->positions[i][1])
        {
            return 1;
        }
    }

    return 0;
}

int bfs(int region)
{
    memset(occupied, 0, sizeof(occupied));

    int front = 0;
    int back = 0;

    State initial = {0};

    for (int i = 0; i < robotCount[region]; i++)
    {
        initial.positions[i][0] = robotPos[region][i][0];
        initial.positions[i][1] = robotPos[region][i][1];
    }

    initial.parent = -1;
    initial.direction = -1;

    states[back++] = initial;
    addVisited(encodeState(&initial, region));

    while (front < back)
    {
        int currentIndex = front++;
        State current = states[currentIndex];

        if (allInShelter(&current, region))
        {
            return currentIndex;
        }

        for (int direction = 0; direction < 4; direction++)
        {
            State next = {0};

            moveRobots(&next, &current, region, direction);

            next.parent = currentIndex;
            next.direction = direction;

            if (back >= MAXSTATES)
            {
                printf("STATE ARRAY OVERFLOW\n");
                return -1;
            }

            if (addVisited(encodeState(&next, region)))
            {
                states[back++] = next;
            }
        }
    }
}

void countDistance(int region, int x, int y)
{
    int currentDistance = shelterDistance[region][x][y];

    if (regions[region][x-1][y] != 1 &&
        shelterDistance[region][x-1][y] == 0)
    {
        shelterDistance[region][x-1][y] = currentDistance + 1;
        countDistance(region, x-1, y);
    }

    if (regions[region][x+1][y] != 1 &&
        shelterDistance[region][x+1][y] == 0)
    {
        shelterDistance[region][x+1][y] = currentDistance + 1;
        countDistance(region, x+1, y);
    }

    if (regions[region][x][y-1] != 1 &&
        shelterDistance[region][x][y-1] == 0)
    {
        shelterDistance[region][x][y-1] = currentDistance + 1;
        countDistance(region, x, y-1);
    }

    if (regions[region][x][y+1] != 1 &&
        shelterDistance[region][x][y+1] == 0)
    {
        shelterDistance[region][x][y+1] = currentDistance + 1;
        countDistance(region, x, y+1);
    }
}

int main()
{
    FILE *fptr = fopen("input.txt", "r");

    char buffer[512];

    int regionI = 0;
    while(fgets(buffer, sizeof(buffer), fptr))
    {
        if (buffer[0] == '\n')
        {
            regionCount++;
            regionI = 0;
        } else
        {
            regionSize[regionCount][0]++;
            regionSize[regionCount][1] = strlen(buffer) - 1;
            
            for (int i = 0; i < strlen(buffer); i++)
            {
                switch (buffer[i])
                {
                    case '.':
                        regions[regionCount][regionI][i] = 0;
                        break;
                    case '#':
                        regions[regionCount][regionI][i] = 1;
                        break;
                    case '@':
                        regions[regionCount][regionI][i] = 2;
                        robotPos[regionCount][robotCount[regionCount]][0] = regionI;
                        robotPos[regionCount][robotCount[regionCount]][1] = i;
                        robotCount[regionCount]++;
                        break;
                    case 'S':
                        regions[regionCount][regionI][i] = 3;
                        gridSize[regionCount] = regionI + 1;
                        shelterPos[regionCount][shelterCount[regionCount]][0] = regionI;
                        shelterPos[regionCount][shelterCount[regionCount]][1] = i;
                        shelterDistance[regionCount][regionI][i] = 1;
                        shelterCount[regionCount]++;
                        break;
                }
            }

            regionI++;
        }
    }
    regionCount++;

    for (int i = 0; i < regionCount; i++)
    {
        for (int j = 0; j < shelterCount[i]; j++)
        {
            countDistance(i, shelterPos[i][j][0], shelterPos[i][j][1]);
        }
    }

    long long totalScore = 1;
    for (int i = 0; i < regionCount; i++)
    {
        int regionScore = 0;
        for (int j = 0; j < robotCount[i]; j++)
        {
            regionScore += shelterDistance[i][robotPos[i][j][0]][robotPos[i][j][1]] - 1;
            // printf("%d\n", shelterDistance[i][robotPos[i][j][0]][robotPos[i][j][1]] - 1);
        }
        // printf("\n");

        totalScore *= regionScore;
    }

    printf("part 1: %lld\n", totalScore);

    for (int i = 0; i < regionCount; i++)
    {
        int solution = bfs(i);

        int directions[1000000];
        int count = 0;

        while (states[solution].parent != -1)
        {
            directions[count++] = states[solution].direction;
            solution = states[solution].parent;
        }

        printf("%d\n", count);
    }



    // for (int i = 0; i < regionCount; i++)
    // {
    //     for (int j = 0; j < regionSize[i][0]; j++)
    //     {
    //         for (int k = 0; k < regionSize[i][1]; k++)
    //         {
    //             printf("%c", ".#@S"[regions[i][j][k]]);
    //         }
    //         printf("\n");
    //     }
    //     printf("\n");
    //     for (int j = 0; j < regionSize[i][0]; j++)
    //     {
    //         for (int k = 0; k < regionSize[i][1]; k++)
    //         {
    //             if (regions[i][j][k] == 1)
    //             {
    //                 printf("%4c", '#');
    //             } else
    //             {
    //                 printf("%4d", shelterDistance[i][j][k]);
    //             }
    //         }
    //         printf("\n");
    //     }
    //     for (int j = 0; j < shelterCount[i]; j++)
    //     {
    //         printf("%d %d\n", shelterPos[i][j][0], shelterPos[i][j][1]);
    //     }
    
    //     printf("\n");
    // }

    return 0;
}