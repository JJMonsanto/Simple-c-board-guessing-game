#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GUESSES 5

void printMenu(void);
int getGuessCount(void);
void collectGuesses(int numGuesses, int balance, char guessType[], int chosenNum[], int riskAmount[]);
int calculatePayoff(char type, int number, int risk, int secretNum);
int evaluateTurn(int numGuesses, int secretNum, char guessType[], int chosenNum[], int riskAmount[], int wonLoss[]);
void printTurnSummary(int previousBalance, int newBalance, int turnNet, int numGuesses, char guessType[], int chosenNum[], int riskAmount[], int wonLoss[]);

int main(void) {
    char guessType[MAX_GUESSES];
    int chosenNum[MAX_GUESSES], riskAmount[MAX_GUESSES], wonLoss[MAX_GUESSES];
    int balance, previousBalance, numGuesses, secretNum, turnNet;
    char playAgain;

    srand(time(NULL));

    printf("How many points would you like? ");
    scanf("%d", &balance);

    playAgain = 'Y';
    while ((playAgain == 'Y' || playAgain == 'y') && balance > 0) {
        previousBalance = balance;

        printMenu();
        numGuesses = getGuessCount();

        collectGuesses(numGuesses, balance, guessType, chosenNum, riskAmount);

        secretNum = (rand() % 36) + 1;
        printf("\nMy number is: %d\n", secretNum);

        turnNet = evaluateTurn(numGuesses, secretNum, guessType, chosenNum, riskAmount, wonLoss);
        balance = previousBalance + turnNet;

        printTurnSummary(previousBalance, balance, turnNet, numGuesses, guessType, chosenNum, riskAmount, wonLoss);

        if (balance > 0) {
            printf("Do you want to play again (Y or N)? ");
            scanf(" %c", &playAgain);
        } else {
            printf("You are out of points. Game over!\n");
        }
    }

    return 0;
}

void printMenu(void) {
    printf("\nGuesses Choices\n");
    printf("O   Odd\n");
    printf("E   Even\n");
    printf("L   Low\n");
    printf("M   Med\n");
    printf("H   High\n");
    printf("F   Left\n");
    printf("C   Center\n");
    printf("R   Right\n");
    printf("N   Number\n\n");
}

int getGuessCount(void) {
    int count;

    printf("How many guesses would you like? ");
    scanf("%d", &count);

    while (count < 1 || count > MAX_GUESSES) {
        printf("Please enter a number of guesses between 1 and %d: ", MAX_GUESSES);
        scanf("%d", &count);
    }

    return count;
}

void collectGuesses(int numGuesses, int balance, char guessType[], int chosenNum[], int riskAmount[]) {
    int i, remainingBalance, risk, number;
    char choice;

    remainingBalance = balance;

    for (i = 0; i < numGuesses; i++) {
        printf("\nGuess %d :\n", i + 1);
        printf("Enter your choice? ");
        scanf(" %c", &choice);

        if (choice >= 'a' && choice <= 'z') {
            choice = choice - 32;
        }

        while (choice != 'O' && choice != 'E' && choice != 'L' &&
               choice != 'M' && choice != 'H' && choice != 'F' &&
               choice != 'C' && choice != 'R' && choice != 'N') {
            printf("Invalid choice. Enter O, E, L, M, H, F, C, R, or N: ");
            scanf(" %c", &choice);
            if (choice >= 'a' && choice <= 'z') {
                choice = choice - 32;
            }
        }

        guessType[i] = choice;

        if (choice == 'N') {
            printf("Enter your number: ");
            scanf("%d", &number);
            while (number < 0 || number > 36) {
                printf("Please enter a number between 0 and 36: ");
                scanf("%d", &number);
            }
            chosenNum[i] = number;
        } else {
            chosenNum[i] = 0;
        }

        printf("Points at risk? ");
        scanf("%d", &risk);

        while (risk < 0 || risk > remainingBalance) {
            printf("Invalid risk. Enter between 0 and %d points: ", remainingBalance);
            scanf("%d", &risk);
        }

        riskAmount[i] = risk;
        remainingBalance = remainingBalance - risk;
    }
}

int calculatePayoff(char type, int number, int risk, int secretNum) {
    int isWinner, multiplier;

    isWinner = 0;
    multiplier = 0;

    if (type == 'O') {
        multiplier = 1;
        if (secretNum % 2 != 0) {
            isWinner = 1;
        }
    } else if (type == 'E') {
        multiplier = 1;
        if (secretNum % 2 == 0) {
            isWinner = 1;
        }
    } else if (type == 'L') {
        multiplier = 2;
        if (secretNum >= 1 && secretNum <= 12) {
            isWinner = 1;
        }
    } else if (type == 'M') {
        multiplier = 2;
        if (secretNum >= 13 && secretNum <= 24) {
            isWinner = 1;
        }
    } else if (type == 'H') {
        multiplier = 2;
        if (secretNum >= 25 && secretNum <= 36) {
            isWinner = 1;
        }
    } else if (type == 'F') {
        multiplier = 2;
        if (secretNum % 3 == 1) {
            isWinner = 1;
        }
    } else if (type == 'C') {
        multiplier = 2;
        if (secretNum % 3 == 2) {
            isWinner = 1;
        }
    } else if (type == 'R') {
        multiplier = 2;
        if (secretNum % 3 == 0) {
            isWinner = 1;
        }
    } else if (type == 'N') {
        multiplier = 36;
        if (secretNum == number) {
            isWinner = 1;
        }
    }

    if (isWinner == 1) {
        return risk * multiplier;
    } else {
        return -risk;
    }
}

int evaluateTurn(int numGuesses, int secretNum, char guessType[], int chosenNum[], int riskAmount[], int wonLoss[]) {
    int i, turnNet;

    turnNet = 0;
    for (i = 0; i < numGuesses; i++) {
        wonLoss[i] = calculatePayoff(guessType[i], chosenNum[i], riskAmount[i], secretNum);
        turnNet = turnNet + wonLoss[i];
    }

    return turnNet;
}

void printTurnSummary(int previousBalance, int newBalance, int turnNet, int numGuesses, char guessType[], int chosenNum[], int riskAmount[], int wonLoss[]) {
    int i;

    printf("\nPrevious Points: %d\n", previousBalance);
    printf("Guess   Type    Number   Amount   Won/Loss\n");

    for (i = 0; i < numGuesses; i++) {
        if (guessType[i] == 'N') {
            printf("%3d      %c      %4d     %5d     %+5d\n",
                   i + 1, guessType[i], chosenNum[i], riskAmount[i], wonLoss[i]);
        } else {
            printf("%3d      %c               %5d     %+5d\n",
                   i + 1, guessType[i], riskAmount[i], wonLoss[i]);
        }
    }

    if (turnNet >= 0) {
        printf("\nYou won %d points in this turn.\n", turnNet);
    } else {
        printf("\nYou lost %d points in this turn.\n", -turnNet);
    }

    printf("Your new balance is : %d points\n", newBalance);
}
