#include <stdio.h>

#define INPUTSIZE 4003

int barcodeLength[INPUTSIZE] = {0};
int barcodeOccurances[INPUTSIZE][6] = {0};
int barcodes[INPUTSIZE][16] = {0};
int longBarcode[INPUTSIZE * 8] = {0};
int longBarcodeLength = 0;

int checkSequence(int barcodeId, int sequence[8], int sequenceLength)
{
    for (int i = 0; i < barcodeLength[barcodeId]; i++)
    {
        if (barcodes[barcodeId][i] != 9 &&
            barcodes[barcodeId][i] != sequence[i % sequenceLength])
        {
            return 0;
        }
    }

    return 1;
}

int main()
{
    FILE *fptr = fopen("input.txt", "r");

    char lineBuffer[18];
    // fgets(lineBuffer, sizeof(lineBuffer), fptr);
    for (int i = 0; i < INPUTSIZE; i++)
    {
        fgets(lineBuffer, sizeof(lineBuffer), fptr);
        
        int reading = 1;

        while (reading)
        {
            switch (lineBuffer[barcodeLength[i]])
            {
                case '?':
                    barcodes[i][barcodeLength[i]++] = 9;
                    longBarcode[longBarcodeLength++] = 9;
                    break;
                case 'r':
                    barcodes[i][barcodeLength[i]++] = 0;
                    longBarcode[longBarcodeLength++] = 0;
                    barcodeOccurances[i][0] = 1;
                    break;
                case 'o':
                    barcodes[i][barcodeLength[i]++] = 1;
                    longBarcode[longBarcodeLength++] = 1;
                    barcodeOccurances[i][1] = 1;
                    break;
                case 'y':
                    barcodes[i][barcodeLength[i]++] = 2;
                    longBarcode[longBarcodeLength++] = 2;
                    barcodeOccurances[i][2] = 1;
                    break;
                case 'g':
                    barcodes[i][barcodeLength[i]++] = 3;
                    longBarcode[longBarcodeLength++] = 3;
                    barcodeOccurances[i][3] = 1;
                    break;
                case 'b':
                    barcodes[i][barcodeLength[i]++] = 4;
                    longBarcode[longBarcodeLength++] = 4;
                    barcodeOccurances[i][4] = 1;
                    break;
                case 'v':
                    barcodes[i][barcodeLength[i]++] = 5;
                    longBarcode[longBarcodeLength++] = 5;
                    barcodeOccurances[i][5] = 1;
                    break;
                case '\n':
                    reading = 0;
                    break;
            }
        }

        // trailing ?'s might as well not exist
        for (int j = barcodeLength[i] - 1; j >= 0; j--)
        {
            if (barcodes[i][j] == 9) {
                barcodeLength[i]--;
            } else {
                break;
            }
        }

        // for (int j = 0; j < barcodeLength[i]; j++)
        // {
        //     printf("%d", barcodes[i][j]);
        // }
        // printf(" %d\n", barcodeLength[i]);
    }

    int totalInstructions = 0;

    for (int i = 0; i < INPUTSIZE; i++)
    {
        int uniqueInstructions = 0;
        for (int j = 0; j < 6; j++)
        {
            if (barcodeOccurances[i][j])
            {
                uniqueInstructions++;
            }
        }
        // printf("%d\n", uniqueInstructions);

        if (uniqueInstructions == 0)
        {
            totalInstructions += 1;
        } else 
        {
            int shortestSequence = 8;
            int sequence[8];
            for (int j = 0; j < 6; j++)
            {
                if (barcodeOccurances[i][j] &&
                    shortestSequence > 1)
                {
                    sequence[0] = j;
                    // printf("%d\n", checkSequence(i, sequence, 1));
                    if (checkSequence(i, sequence, 1))
                    {
                        shortestSequence = 1;
                    } else
                    {
                        for (int k = 0; k < 6; k++)
                        {
                            if (barcodeOccurances[i][k] &&
                                shortestSequence > 2)
                            {
                                sequence[1] = k;
                                if (checkSequence(i, sequence, 2))
                                {
                                    shortestSequence = 2;
                                } else
                                {
                                    for (int l = 0; l < 6; l++)
                                    {
                                        if (barcodeOccurances[i][l] &&
                                            shortestSequence > 3)
                                        {
                                            sequence[2] = l;
                                            if (checkSequence(i, sequence, 3))
                                            {
                                                shortestSequence = 3;
                                            } else
                                            {
                                                for (int m = 0; m < 6; m++)
                                                {
                                                    if (barcodeOccurances[i][m] &&
                                                        shortestSequence > 4)
                                                    {
                                                        sequence[3] = m;
                                                        if (checkSequence(i, sequence, 4))
                                                        {
                                                            shortestSequence = 4;
                                                        } else
                                                        {
                                                            for (int n = 0; n < 6; n++)
                                                            {
                                                                if (barcodeOccurances[i][n] &&
                                                                    shortestSequence > 5)
                                                                {
                                                                    sequence[4] = n;
                                                                    if (checkSequence(i, sequence, 5))
                                                                    {
                                                                        shortestSequence = 5;
                                                                    } else
                                                                    {
                                                                        for (int o = 0; o < 6; o++)
                                                                        {
                                                                            if (barcodeOccurances[i][o] &&
                                                                                shortestSequence > 6)
                                                                            {
                                                                                sequence[5] = o;
                                                                                if (checkSequence(i, sequence, 6))
                                                                                {
                                                                                    shortestSequence = 6;
                                                                                } else
                                                                                {
                                                                                    for (int p = 0; p < 6; p++)
                                                                                    {
                                                                                        if (barcodeOccurances[i][p] &&
                                                                                            shortestSequence > 7)
                                                                                        {
                                                                                            sequence[6] = p;
                                                                                            if (checkSequence(i, sequence, 7))
                                                                                            {
                                                                                                shortestSequence = 7;
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }

            totalInstructions += shortestSequence;
        }
    }

    printf("part 1: %d\n", totalInstructions);

    

    return 0;
}