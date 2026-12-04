#include <stdio.h>

#define INPUTSIZE 4003

int barcode[INPUTSIZE][16] = {0};
int barcodeLength[INPUTSIZE] = {0};

int longBarcode[INPUTSIZE * 8] = {0};
int longBarcodeLength = 0;

int checkSequence(int barcodeId, int sequence[4096], int sequenceLength)
{
    for (int i = 0; i < barcodeLength[barcodeId]; i++)
    {
        if (barcode[barcodeId][i] == 9)
        {
            continue;
        }

        if (sequence[i % sequenceLength] == 9)
        {
            sequence[i % sequenceLength] = barcode[barcodeId][i];
        } else if (sequence[i % sequenceLength] != barcode[barcodeId][i])
        {
            return 0;
        }
    }

    return 1;
}

int checkLongSequence(int sequence[4096], int sequenceLength)
{
    for (int i = 0; i < longBarcodeLength; i++)
    {
        if (longBarcode[i] == 9)
        {
            continue;
        }

        if (sequence[i % sequenceLength] == 9)
        {
            sequence[i % sequenceLength] = longBarcode[i];
        } else if (sequence[i % sequenceLength] != longBarcode[i])
        {
            return 0;
        }
    }

    return 1;
}

// int checkSequence(int barcodeId, int sequence[4096], int sequenceLength)
// {
//     for (int i = 0; i < barcodeLength[barcodeId]; i++)
//     {
//         if (barcode[barcodeId][i] != 9 &&
//             barcode[barcodeId][i] != sequence[i % sequenceLength])
//         {
//             return 0;
//         }
//     }

//     return 1;
// }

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
                    barcode[i][barcodeLength[i]++] = 9;
                    longBarcode[longBarcodeLength++] = 9;
                    break;
                case 'r':
                    barcode[i][barcodeLength[i]++] = 0;
                    longBarcode[longBarcodeLength++] = 0;
                    break;
                case 'o':
                    barcode[i][barcodeLength[i]++] = 1;
                    longBarcode[longBarcodeLength++] = 1;
                    break;
                case 'y':
                    barcode[i][barcodeLength[i]++] = 2;
                    longBarcode[longBarcodeLength++] = 2;
                    break;
                case 'g':
                    barcode[i][barcodeLength[i]++] = 3;
                    longBarcode[longBarcodeLength++] = 3;
                    break;
                case 'b':
                    barcode[i][barcodeLength[i]++] = 4;
                    longBarcode[longBarcodeLength++] = 4;
                    break;
                case 'v':
                    barcode[i][barcodeLength[i]++] = 5;
                    longBarcode[longBarcodeLength++] = 5;
                    break;
                case '\n':
                    reading = 0;
                    break;
            }
        }

        // for (int j = 0; j < barcodeLength[i]; j++)
        // {
        //     printf("%d", barcode[i][j]);
        // }
        // printf(" %d\n", barcodeLength[i]);
    }

    int totalInstructions = 0;
    int sequence[4096];

    for (int i = 0; i < INPUTSIZE; i++)
    {
        // sequence cant be longer than barcode
        for (int length = 1; length <= barcodeLength[i]; length++)
        {
            for (int j = 0; j < length; j++)
            {
                sequence[j] = 9;
            }

            if (checkSequence(i, sequence, length))
            {
                totalInstructions += length;
                break;
            }
        }
    }

    printf("part 1: %d\n", totalInstructions);

    int longInstruction = 0;

    for (int length = 1; length <= longBarcodeLength; length++)
    {
        for (int j = 0; j < length; j++)
        {
            sequence[j] = 9;
        }

        if (checkLongSequence(sequence, length))
        {
            longInstruction = length;
            break;
        }
    }

    printf("part 2: %d\n", longInstruction);

    return 0;
}