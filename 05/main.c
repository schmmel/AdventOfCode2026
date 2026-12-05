#include <stdio.h>
#include <string.h>

#define BUTTONCOUNT 9

int replacer(int n, int a, int b)
{
    char str[512];

    sprintf(str, "%d", n);

    for (int i = 0; i < strlen(str); i++)
    {
        if (str[i] == a + '0')
        {
            str[i] = b + '0';
        }
    }

    int result;

    sscanf(str, "%d", &result);

    return result;
}

int octalize(int n)
{
    int result = 0;
    int multiplier = 1;

    while (n > 0) {
        result += (n % 8) * multiplier;
        n /= 8;
        multiplier *= 10;
    }

    return result;
}

int buttons[BUTTONCOUNT][3] = {0};
int reachableNumbers[10000] = {0};

void pressButtons(int n)
{
    int result;

    for (int i = 0; i < BUTTONCOUNT; i++)
    {
        switch (buttons[i][0])
        {
            case 0:
                result = n * 10 + buttons[i][1];
                break;
            case 1:
                result = n * buttons[i][1];
                break;
            case 2:
                result = n / buttons[i][1];
                break;
            case 3:
                result = replacer(n, buttons[i][1], buttons[i][2]);
                break;
            case 4:
                result = octalize(n);
                break;
            case 5:
                result = n / 10;
                break;
        }

        if (result < 10000)
        {
            if (reachableNumbers[result] != 1)
            {
                reachableNumbers[result] = 1;

                pressButtons(result);
            }
        }
    }
}

int main()
{
    FILE *fptr = fopen("input.txt", "r");

    char buffer[512];
    int bufferIndex = 1;
    fgets(buffer, sizeof(buffer), fptr);

    for (int i = 0; i < BUTTONCOUNT; i++)
    {
        switch (buffer[bufferIndex])
        {
            case '*':
                buttons[i][0] = 1;
                buttons[i][1] = buffer[bufferIndex + 1] - '0';
                bufferIndex += 5;
                break;
            case '/':
                buttons[i][0] = 2;
                buttons[i][1] = buffer[bufferIndex + 1] - '0';
                bufferIndex += 5;
                break;
            case 'o':
                buttons[i][0] = 4;
                bufferIndex += 6;
                break;
            case 'b':
                buttons[i][0] = 5;
                bufferIndex += 7;
                break;
            default:
                if (buffer[bufferIndex + 1] == '-')
                {
                    buttons[i][0] = 3;
                    buttons[i][1] = buffer[bufferIndex] - '0';
                    buttons[i][2] = buffer[bufferIndex + 3] - '0';
                    bufferIndex += 7;
                } else {
                    buttons[i][0] = 0;
                    buttons[i][1] = buffer[bufferIndex] - '0';
                    bufferIndex += 4;
                }
                break;
        }

        // printf("%d %d %d\n", buttons[i][0], buttons[i][1], buttons[i][2]);
    }

    // part 1
    for (int i = 0; i < BUTTONCOUNT + 1; i++)
    {
        int n1;

        if (i == BUTTONCOUNT)
        {
            reachableNumbers[0]++;
        } else
        {
            switch (buttons[i][0])
            {
                case 0:
                    n1 = 0 * 10 + buttons[i][1];
                    break;
                case 1:
                    n1 = 0 * buttons[i][1];
                    break;
                case 2:
                    n1 = 0 / buttons[i][1];
                    break;
                case 3:
                    n1 = replacer(0, buttons[i][1], buttons[i][2]);
                    break;
                case 4:
                    n1 = octalize(0);
                    break;
                case 5:
                    n1 = 0 / 10;
                    break;
            }

            for (int j = 0; j < BUTTONCOUNT + 1; j++)
            {
                int n2;

                if (j == BUTTONCOUNT)
                {
                    reachableNumbers[n1]++;
                } else
                {
                    switch (buttons[j][0])
                    {
                        case 0:
                            n2 = n1 * 10 + buttons[j][1];
                            break;
                        case 1:
                            n2 = n1 * buttons[j][1];
                            break;
                        case 2:
                            n2 = n1 / buttons[j][1];
                            break;
                        case 3:
                            n2 = replacer(n1, buttons[j][1], buttons[j][2]);
                            break;
                        case 4:
                            n2 = octalize(n1);
                            break;
                        case 5:
                            n2 = n1 / 10;
                            break;
                    }
                    
                    for (int k = 0; k < BUTTONCOUNT + 1; k++)
                    {
                        int n3;

                        if (k == BUTTONCOUNT)
                        {
                            reachableNumbers[n2]++;
                            // printf("%d\n", n2);
                        } else
                        {
                            switch (buttons[k][0])
                            {
                                case 0:
                                    n3 = n2 * 10 + buttons[k][1];
                                    break;
                                case 1:
                                    n3 = n2 * buttons[k][1];
                                    break;
                                case 2:
                                    n3 = n2 / buttons[k][1];
                                    break;
                                case 3:
                                    n3 = replacer(n2, buttons[k][1], buttons[k][2]);
                                    break;
                                case 4:
                                    n3 = octalize(n2);
                                    break;
                                case 5:
                                    n3 = n2 / 10;
                                    break;
                            }

                            reachableNumbers[n3]++;
                        }
                    }
                }
            }
        }
    }

    int reachableSum = 0;

    for (int i = 0; i < 1000; i++)
    {
        // printf("%d %d\n", i, reachableNumbers[i]);
        if (reachableNumbers[i])
        {
            reachableSum += i;
        }
    }

    printf("part 1: %d\n", reachableSum);

    // part 2
    memset(reachableNumbers, 0, sizeof(reachableNumbers));

    pressButtons(0);

    reachableSum = 0;

    for (int i = 0; i < 10000; i++)
    {
        // printf("%d %d\n", i, reachableNumbers[i]);
        if (reachableNumbers[i])
        {
            reachableSum += i;
        }
    }

    printf("part 2: %d\n", reachableSum);

    return 0;
}