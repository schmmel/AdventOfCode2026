#include <stdio.h>
#include <string.h>

#include <z3.h>

#define MAXSIZE 10000

int labelCount = 0;
int labelCoordinatesKnownCount = 0;
char labels[MAXSIZE][8];
int labelCoordinates[MAXSIZE][2];
int labelCoordinatesKnown[MAXSIZE];
int labelRelatedInstructions[MAXSIZE][8];
int labelRelatedInstructionsCount[MAXSIZE] = {0};

int instructionCount = 0;
char instructionLabel[MAXSIZE][8];
int instructionType[MAXSIZE];
int instructionArgumentsCoordinates[MAXSIZE][2];
char instructionArgumentsLabels[MAXSIZE][2][8];

typedef struct {
    char label[8];
    Z3_ast x;
    Z3_ast y;
} Label;

Label z3labels[MAXSIZE];
int z3labelCount = 0;

Label *getLabel(Z3_context ctx, Z3_sort sort, const char *label)
{
    for (int i = 0; i < z3labelCount; i++) 
    {
        if (strcmp(z3labels[i].label, label) == 0) 
        {
            return &z3labels[i];
        }
    }

    int i = z3labelCount++;

    snprintf(z3labels[i].label, sizeof(z3labels[i].label), "%s", label);

    char buf[32];

    snprintf(buf, sizeof(buf), "x_%d", i);
    z3labels[i].x = Z3_mk_const(
        ctx,
        Z3_mk_string_symbol(ctx, buf),
        sort
    );

    snprintf(buf, sizeof(buf), "y_%d", i);
    z3labels[i].y = Z3_mk_const(
        ctx,
        Z3_mk_string_symbol(ctx, buf),
        sort
    );

    return &z3labels[i];
}

Z3_ast realValue(Z3_context ctx, Z3_sort sort, double value)
{
    char buffer[64];

    snprintf(buffer, sizeof(buffer), "%.17g", value);

    return Z3_mk_numeral(ctx, buffer, sort);
}

int findLabel(char label[8])
{
    for (int i = 0; i < labelCount; i++)
    {
        if (strcmp(label, labels[i]) == 0)
        {
            return i;
        }
    }

    return -1;
}

void removeInstruction(int labelIndex, int relatedInstructionIndex)
{
    int temp[8];
    memcpy(&temp, &labelRelatedInstructions[labelIndex], sizeof(labelRelatedInstructions[labelIndex]));

    for (int i = 0; i < labelRelatedInstructionsCount[labelIndex] - 1; i++)
    {
        if (i >= relatedInstructionIndex)
        {
            labelRelatedInstructions[labelIndex][i] = temp[i + 1];
        } else {
            labelRelatedInstructions[labelIndex][i] = temp[i];
        }
    }

    labelRelatedInstructionsCount[labelIndex]--;

    // printf("%d %d\n", labelIndex, relatedInstructionIndex);
}

int main()
{
    FILE *fptr = fopen("input.txt", "r");

    char inputBuffer[512];
    char dump[512];

    while (fgets(inputBuffer, sizeof(inputBuffer), fptr))
    {
        int instructionLabelCount;
        char instructionLabels[3][8];

        sscanf(inputBuffer, "%s ", &instructionLabels[0]);

        int labelIndex = labelCount;
        for (int i = 0; i < labelCount; i++)
        {
            if (strcmp(instructionLabels[0], labels[i]) == 0)
            {
                labelIndex = i;
                labelCount--;
                break;
            }
        }
        labelCount++;

        // printf("%s\n", instructionLabels[0]);

        switch (inputBuffer[strlen(instructionLabels[0]) + 4])
        {
            case 'a':
                sscanf(inputBuffer, "%s is at %d,%d", &labels[labelIndex], &labelCoordinates[labelIndex][0], &labelCoordinates[labelIndex][1]);
                labelCoordinatesKnown[labelIndex] = 1;
                labelCoordinatesKnownCount++;

                instructionLabelCount = 1;

                instructionType[instructionCount] = 0;

                sscanf(inputBuffer, "%s is at %d,%d", &instructionLabel[instructionCount], &instructionArgumentsCoordinates[instructionCount][0], &instructionArgumentsCoordinates[instructionCount][1]);

                instructionCount++;
                break;
            case 'b':
                sscanf(inputBuffer, "%s is between %s and %s", &labels[labelIndex], &instructionLabels[1], &instructionLabels[2]);
                
                instructionLabelCount = 3;

                labelRelatedInstructions[labelIndex][labelRelatedInstructionsCount[labelIndex]++] = instructionCount;
                
                instructionType[instructionCount] = 1;

                sscanf(inputBuffer, "%s is between %s and %s", &instructionLabel[instructionCount], &instructionArgumentsLabels[instructionCount][0], &instructionArgumentsLabels[instructionCount][1]);

                instructionCount++;
                break;
            default:
                sscanf(inputBuffer, "%s is %d,%d from %s", &labels[labelIndex], &dump, &dump, instructionLabels[1]);

                instructionLabelCount = 2;

                labelRelatedInstructions[labelIndex][labelRelatedInstructionsCount[labelIndex]++] = instructionCount;

                instructionType[instructionCount] = 2;

                sscanf(inputBuffer, "%s is %d,%d from %s", &instructionLabel[instructionCount], &instructionArgumentsCoordinates[instructionCount][0], &instructionArgumentsCoordinates[instructionCount][1], instructionArgumentsLabels[instructionCount][0]);
                
                instructionCount++;
                break;
        }

        for (int i = 1; i < instructionLabelCount; i++)
        {
            int isUnique = 1;
            for (int j = 0; j < labelCount; j++)
            {
                if (strcmp(instructionLabels[i], labels[j]) == 0)
                {
                    isUnique = 0;
                    break;
                }
            }

            if (isUnique)
            {
                strcpy(labels[labelCount], instructionLabels[i]);
                labelCount++;
            }
        }
    }

    // printf("%d\n", labelCount);

    while (labelCoordinatesKnownCount < labelCount)
    {
        // printf("%d\n", labelCoordinatesKnownCount);

        for (int i = 0; i < labelCount; i++)
        {
            // printf("%s %d %d\n", labels[i], labelCoordinatesKnown[i], labelRelatedInstructionsCount[i]);

            if (labelCoordinatesKnown[i] == 0)
            {
                if (labelRelatedInstructionsCount[i] == 0)
                {
                    labelCoordinatesKnown[i] = 2;
                    labelCoordinatesKnownCount++;
                }
            }
        }

        for (int i = 0; i < labelCount; i++)
        {
            if (labelCoordinatesKnown[i] == 0)
            {
                for (int j = 0; j < labelRelatedInstructionsCount[i]; j++)
                {
                    if (instructionType[labelRelatedInstructions[i][j]] == 1)
                    {
                        // printf("%s is between %s and %s\n", labels[i], instructionArgumentsLabels[labelRelatedInstructions[i][j]][0], instructionArgumentsLabels[labelRelatedInstructions[i][j]][1]);

                        int relatedInstructionArgumentsLabel1Index = findLabel(instructionArgumentsLabels[labelRelatedInstructions[i][j]][0]);
                        int relatedInstructionArgumentsLabel2Index = findLabel(instructionArgumentsLabels[labelRelatedInstructions[i][j]][1]);

                        if (labelCoordinatesKnown[relatedInstructionArgumentsLabel1Index] == 2 ||
                            labelCoordinatesKnown[relatedInstructionArgumentsLabel2Index] == 2)
                        {
                            removeInstruction(i, j);
                        } else if (labelCoordinatesKnown[relatedInstructionArgumentsLabel1Index] == 1 &&
                                   labelCoordinatesKnown[relatedInstructionArgumentsLabel2Index] == 1)
                        {
                            labelCoordinates[i][0] = labelCoordinates[relatedInstructionArgumentsLabel2Index][0] + ((labelCoordinates[relatedInstructionArgumentsLabel1Index][0] - labelCoordinates[relatedInstructionArgumentsLabel2Index][0]) / 2);
                            labelCoordinates[i][1] = labelCoordinates[relatedInstructionArgumentsLabel2Index][1] + ((labelCoordinates[relatedInstructionArgumentsLabel1Index][1] - labelCoordinates[relatedInstructionArgumentsLabel2Index][1]) / 2);

                            labelCoordinatesKnown[i] = 1;
                            labelCoordinatesKnownCount++;

                            removeInstruction(i, j);
                        }

                    } else if (instructionType[labelRelatedInstructions[i][j]] == 2)
                    {
                        int relatedInstructionArgumentsLabelIndex = findLabel(instructionArgumentsLabels[labelRelatedInstructions[i][j]][0]);

                        if (labelCoordinatesKnown[relatedInstructionArgumentsLabelIndex] == 2)
                        {
                            removeInstruction(i, j);

                        } else if (labelCoordinatesKnown[relatedInstructionArgumentsLabelIndex] == 1)
                        {
                            labelCoordinates[i][0] = labelCoordinates[relatedInstructionArgumentsLabelIndex][0] + instructionArgumentsCoordinates[labelRelatedInstructions[i][j]][0];
                            labelCoordinates[i][1] = labelCoordinates[relatedInstructionArgumentsLabelIndex][1] + instructionArgumentsCoordinates[labelRelatedInstructions[i][j]][1];

                            labelCoordinatesKnown[i] = 1;
                            labelCoordinatesKnownCount++;

                            removeInstruction(i, j);
                        }

                        // printf("%s is %d,%d from %s\n", labels[i], instructionArgumentsCoordinates[labelRelatedInstructions[i][j]][0], instructionArgumentsCoordinates[labelRelatedInstructions[i][j]][1], instructionArgumentsLabels[labelRelatedInstructions[i][j]][0]);
                    }
                }
            }
        }
    }

    // for (int i = 0; i < labelCount; i++)
    // {
    //     printf("%s %d,%d %d %d\n", labels[i], labelCoordinates[i][0], labelCoordinates[i][1], labelCoordinatesKnown[i], labelRelatedInstructionsCount[i]);
    // }

    char part1[8];
    sscanf("SHOVEL", "%s", &part1);
    int shovel = findLabel(part1);

    printf("part 1: %d, %d\n", labelCoordinates[shovel][0], labelCoordinates[shovel][1]);

    // part 2
    Z3_config config = Z3_mk_config();
    
    Z3_context ctx = Z3_mk_context(config);
    Z3_del_config(config);

    Z3_sort sort = Z3_mk_real_sort(ctx);

    Z3_solver solver = Z3_mk_solver(ctx);
    Z3_solver_inc_ref(ctx, solver);

    for (int i = 0; i < instructionCount; i++)
    {
        Label *a = getLabel(ctx, sort, instructionLabel[i]);

        int x = instructionArgumentsCoordinates[i][0];
        int y = instructionArgumentsCoordinates[i][1];

        switch (instructionType[i])
        {
            case 0:
            {
                Z3_solver_assert(ctx, solver, Z3_mk_eq(ctx, a->x, realValue(ctx, sort, x)));
                Z3_solver_assert(ctx, solver, Z3_mk_eq(ctx, a->y, realValue(ctx, sort, y)));
                break;
            }
            case 1:
            {
                Label *b = getLabel(ctx, sort, instructionArgumentsLabels[i][0]);
                Label *c = getLabel(ctx, sort, instructionArgumentsLabels[i][1]);

                Z3_ast two = realValue(ctx, sort, 2);

                Z3_ast ax[] = { a->x, two };
                Z3_ast ay[] = { a->y, two };

                Z3_ast bx_cx[] = { b->x, c->x };
                Z3_ast by_cy[] = { b->y, c->y };

                Z3_solver_assert(ctx, solver, Z3_mk_eq(ctx, Z3_mk_mul(ctx, 2, ax), Z3_mk_add(ctx, 2, bx_cx)));
                Z3_solver_assert(ctx, solver, Z3_mk_eq(ctx, Z3_mk_mul(ctx, 2, ay), Z3_mk_add(ctx, 2, by_cy)));
                break;
            }
            case 2:
            {
                Label *b = getLabel(ctx, sort, instructionArgumentsLabels[i][0]);

                Z3_ast bx[] = { b->x, realValue(ctx, sort, x) };
                Z3_ast by[] = { b->y, realValue(ctx, sort, y) };

                Z3_solver_assert(ctx, solver, Z3_mk_eq(ctx, a->x, Z3_mk_add(ctx, 2, bx)));
                Z3_solver_assert(ctx, solver, Z3_mk_eq(ctx, a->y, Z3_mk_add(ctx, 2, by)));
                break;
            }
        }
    }

    Z3_lbool result = Z3_solver_check(ctx, solver);

    Z3_model model = Z3_solver_get_model(ctx, solver);

    Z3_model_inc_ref(ctx, model);

    for (int i = 0; i < z3labelCount; i++)
    {
        if (z3labels[i].label[0] == 'X')
        {
            Z3_ast vx, vy;

            Z3_model_eval(ctx, model, z3labels[i].x, 1, &vx);
            Z3_model_eval(ctx, model, z3labels[i].y, 1, &vy);

            printf("part 2: ");

            printf("%s, ", Z3_ast_to_string(ctx, vx));
            printf("%s\n", Z3_ast_to_string(ctx, vy));
            break;
        }
    }

    // Z3_model_dec_ref(ctx, model);

    // printSolution(ctx, solver);

    return 0;
}