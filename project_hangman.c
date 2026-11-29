#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_ATTEMPTS 6

// Function to display the hidden word
void displayWord(char word[], int guessed[]) {
    int i;

    printf("\nWord: ");
    for (i = 0; word[i] != '\0'; i++) {
        if (guessed[i])
            printf("%c ", word[i]);
        else
            printf("_ ");
    }
    printf("\n");
}

// Function to check whether the word is guessed
int isWordGuessed(char word[], int guessed[]) {
    int i;

    for (i = 0; word[i] != '\0'; i++) {
        if (!guessed[i])
            return 0;
    }
    return 1;
}

// Main game function
void playGame() {
    char *words[] = {
        "computer",
        "programming",
        "keyboard",
        "science",
        "pointer",
        "function",
        "developer",
        "internet"
    };

    int totalWords = sizeof(words) / sizeof(words[0]);

    // Select a random word
    char *secretWord = words[rand() % totalWords];

    int length = strlen(secretWord);
    int guessed[20] = {0};

    char guess;
    int incorrectAttempts = 0;

    printf("\n===== WORD GUESSING GAME =====\n");
    printf("Guess the secret word one character at a time.\n");
    printf("You have %d incorrect attempts available.\n", MAX_ATTEMPTS);

    while (incorrectAttempts < MAX_ATTEMPTS) {

        displayWord(secretWord, guessed);

        printf("\nIncorrect attempts: %d", incorrectAttempts);
        printf("\nRemaining chances: %d", MAX_ATTEMPTS - incorrectAttempts);

        printf("\nEnter a character: ");
        scanf(" %c", &guess);

        guess = tolower((unsigned char)guess);

        int found = 0;

        // Check whether the character exists
        for (int i = 0; i < length; i++) {
            if (secretWord[i] == guess) {
                if (!guessed[i]) {
                    guessed[i] = 1;
                    found = 1;
                }
            }
        }

        if (found) {
            printf("\nCorrect guess!\n");
        } else {
            printf("\nIncorrect guess!\n");
            incorrectAttempts++;
        }

        // Check winning condition
        if (isWordGuessed(secretWord, guessed)) {
            printf("\nCongratulations! You won!\n");
            printf("The correct word was: %s\n", secretWord);
            return;
        }
    }

    printf("\n===== GAME OVER =====\n");
    printf("You have used all your chances.\n");
    printf("The correct word was: %s\n", secretWord);
}

int main() {
    srand(time(NULL));

    int choice;

    do {
        printf("\n1. Start Game\n");
        printf("2. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                playGame();
                break;

            case 2:
                printf("\nThanks for playing!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 2);

    return 0;
}