#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

int numStates, numSymbols, startState, numAcceptStates;
int transition[MAX][MAX];
int acceptingStates[MAX];
char symbols[MAX];

// Function to input transition table
void inputTransitionTable()
{
    printf("Enter the transition table:\n");
    for (int i = 0; i < numStates; i++)
    {
        for (int j = 0; j < numSymbols; j++)
        {
            printf("Transition from q%d on %c: ", i, symbols[j]);
            scanf("%d", &transition[i][j]);
        }
    }
}

// Function to display DFA
void displayDFA()
{
    printf("\nDFA Description:\n");
    printf("States: ");
    for (int i = 0; i < numStates; i++)
    {
        printf("q%d ", i);
    }
    printf("\nSymbols: ");
    for (int i = 0; i < numSymbols; i++)
    {
        printf("%c ", symbols[i]);
    }
    printf("\nStart State: q%d\n", startState);
    printf("Accepting States: ");
    for (int i = 0; i < numAcceptStates; i++)
    {
        printf("q%d ", acceptingStates[i]);
    }
    printf("\nTransition Table:\n");
    printf("State\t");
    for (int i = 0; i < numSymbols; i++)
    {
        printf("%c\t", symbols[i]);
    }
    printf("\n");
    for (int i = 0; i < numStates; i++)
    {
        printf("q%d\t", i);
        for (int j = 0; j < numSymbols; j++)
        {
            printf("q%d\t", transition[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a state is accepting
int isAccepting(int state)
{
    for (int i = 0; i < numAcceptStates; i++)
    {
        if (acceptingStates[i] == state)
        {
            return 1;
        }
    }
    return 0;
}

// Function to get index of symbol
int getSymbolIndex(char c)
{
    for (int i = 0; i < numSymbols; i++)
    {
        if (symbols[i] == c)
        {
            return i;
        }
    }
    return -1; // Symbol not found
}

// Function to simulate DFA indefinitely
void simulateDFA()
{
    char inputStr[256];

    while (1)
    {
        printf("Enter the input string (or 'end' to quit): ");
        scanf("%s", inputStr);

        // Exit condition
        if (strcmp(inputStr, "end") == 0 || strcmp(inputStr, "END") == 0)
        {
            printf("Terminating simulation.\n");
            break;
        }

        int currentState = startState;

        for (int i = 0; i < strlen(inputStr); i++)
        {
            int symbolIndex = getSymbolIndex(inputStr[i]);
            if (symbolIndex == -1)
            {
                printf("Invalid symbol '%c' in input.\n", inputStr[i]);
                currentState = -1; // invalid symbol
                break;
            }
            currentState = transition[currentState][symbolIndex];
            printf("After reading '%c', current state: q%d\n", inputStr[i], currentState);
        }

        if (currentState == -1)
        {
            printf("Input rejected due to invalid symbol.\n");
        }
        else
        {
            printf("Final state: q%d\n", currentState);
            if (isAccepting(currentState))
            {
                printf("Input is accepted.\n");
            }
            else
            {
                printf("Input is not accepted.\n");
            }
        }
        printf("\n");
    }
}

int main()
{
    printf("Enter the number of states: ");
    scanf("%d", &numStates);

    printf("Enter the number of symbols: ");
    scanf("%d", &numSymbols);

    printf("Enter the symbols:\n");
    for (int i = 0; i < numSymbols; i++)
    {
        scanf(" %c", &symbols[i]);
    }

    printf("Enter the start state (0 to %d): ", numStates - 1);
    scanf("%d", &startState);

    printf("Enter the number of accepting states: ");
    scanf("%d", &numAcceptStates);
    printf("Enter the accepting states:\n");
    for (int i = 0; i < numAcceptStates; i++)
    {
        scanf("%d", &acceptingStates[i]);
    }

    inputTransitionTable();
    displayDFA();
    simulateDFA();

    return 0;
}
