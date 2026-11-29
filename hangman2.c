

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WRONG 6

/* Word list */
const char *wordList[] = {
    "program", "pointer", "variable", "function", "array",
    "string", "compiler", "syntax", "integer", "loop",
    "structure", "recursion", "algorithm", "debugging"
};

/* Hint list */
const char *hints[] = {
    "A set of instructions written for a computer",
    "A variable that stores a memory address",
    "A named storage location in programming",
    "A block of code that performs a specific task",
    "A collection of elements of the same type",
    "A sequence of characters",
    "A program that translates source code",
    "Rules for writing a programming language",
    "A whole number data type",
    "A structure used to repeat statements",
    "A user-defined data type in C",
    "A function that calls itself",
    "A step-by-step method to solve a problem",
    "Finding and fixing errors in code"
};

#define WORD_COUNT (sizeof(wordList) / sizeof(wordList[0]))

/* Function prototypes */
const char *pickRandomWord(void);
int isVowel(char c);
void revealVowels(const char *word, char *guessed, int *count);
void displayWord(const char *word, const char *guessed);
int letterInWord(char letter, const char *word);
void drawHangman(int wrong);
int isWordGuessed(const char *word, const char *guessed);
void printGuessed(const char *guessed, int count);

/* Main function */
int main(void)
{
    char playAgain;

    srand((unsigned)time(NULL));

    do
    {
        int idx = rand() % WORD_COUNT;
        const char *secret = wordList[idx];
        int len = (int)strlen(secret);

        char guessed[26];
        char letter, hintChoice;

        int guessedCount = 0;
        int wrong = 0;
        int hintUsed = 0;

        guessed[0] = '\0';

        /* Reveal vowels automatically */
        revealVowels(secret, guessed, &guessedCount);

        printf("\n==========================================\n");
        printf("          HANGMAN\n      THE WORD GUESSING GAME \n.");

        printf("==========================================\n");

        printf("Word length: %d letters\n", len);
        printf("Maximum wrong guesses: %d\n", MAX_WRONG);

        /* Main game loop */
        while (wrong < MAX_WRONG && !isWordGuessed(secret, guessed))
        {
            drawHangman(wrong);

            printf("\nWord: ");
            displayWord(secret, guessed);

            printf("Guessed letters: ");
            printGuessed(guessed, guessedCount);

            printf("Wrong guesses left: %d\n", MAX_WRONG - wrong);

            /* One-time hint feature */
            if (hintUsed == 0)
            {
                printf("\nDo you want a hint? (y/n): ");

                if (scanf(" %c", &hintChoice) != 1)
                    break;

                hintChoice = (char)tolower((unsigned char)hintChoice);

                if (hintChoice == 'y')
                {
                    printf("\nHINT: %s\n", hints[idx]);

                    hintUsed = 1;
                    wrong++;

                    printf("Your only hint has been used!\n");
                    continue;
                }
                else if (hintChoice != 'n')
                {
                    printf("Please enter y or n.\n");
                    continue;
                }
            }

            /* Accept consonant */
            printf("\nEnter a consonant: ");

            if (scanf(" %c", &letter) != 1)
                break;

            letter = (char)tolower((unsigned char)letter);

            if (!isalpha((unsigned char)letter))
            {
                printf("Please enter a valid letter (a-z).\n");
                continue;
            }

            if (isVowel(letter))
            {
                printf("Vowels are already revealed! Guess a consonant.\n");
                continue;
            }

            if (strchr(guessed, letter) != NULL)
            {
                printf("You already guessed '%c'.\n", letter);
                continue;
            }

            /* Store guessed letter */
            guessed[guessedCount++] = letter;
            guessed[guessedCount] = '\0';

            /* Check the guess */
            if (letterInWord(letter, secret))
            {
                printf("\nGood guess! '%c' is in the word.\n", letter);
            }
            else
            {
                wrong++;
                printf("\nWrong! '%c' is not in the word.\n", letter);
            }
        }

        /* End of game */
        drawHangman(wrong);

        printf("\nWord: ");
        displayWord(secret, guessed);

        if (isWordGuessed(secret, guessed))
        {
            printf("\nCONGRATULATIONS! You guessed the word: %s\n", secret);
        }
        else
        {
            printf("\nGAME OVER! The correct word was: %s\n", secret);
        }

        printf("\nPlay again? (y/n): ");
        scanf(" %c", &playAgain);

        playAgain = (char)tolower((unsigned char)playAgain);

    } while (playAgain == 'y');

    printf("\nThanks for playing Hangman! Goodbye.\n");

    return 0;
}

/* Function definitions */

/* Select a random word */
const char *pickRandomWord(void)
{
    int idx = rand() % WORD_COUNT;
    return wordList[idx];
}

/* Check whether a character is a vowel */
int isVowel(char c)
{
    c = (char)tolower((unsigned char)c);

    return (c == 'a' || c == 'e' || c == 'i' ||
            c == 'o' || c == 'u');
}

/* Reveal all vowels */
void revealVowels(const char *word, char *guessed, int *count)
{
    int i;

    for (i = 0; word[i] != '\0'; i++)
    {
        char c = (char)tolower((unsigned char)word[i]);

        if (isVowel(c) && strchr(guessed, c) == NULL)
        {
            guessed[(*count)++] = c;
        }
    }

    guessed[*count] = '\0';
}

/* Display the word */
void displayWord(const char *word, const char *guessed)
{
    int i;

    for (i = 0; word[i] != '\0'; i++)
    {
        char c = (char)tolower((unsigned char)word[i]);

        if (strchr(guessed, c) != NULL)
            printf("%c ", word[i]);
        else
            printf("_ ");
    }

    printf("\n");
}

/* Check whether guessed letter exists in word */
int letterInWord(char letter, const char *word)
{
    return strchr(word, letter) != NULL;
}

/* Check whether the complete word is guessed */
int isWordGuessed(const char *word, const char *guessed)
{
    int i;

    for (i = 0; word[i] != '\0'; i++)
    {
        char c = (char)tolower((unsigned char)word[i]);

        if (strchr(guessed, c) == NULL)
            return 0;
    }

    return 1;
}

/* Display guessed letters */
void printGuessed(const char *guessed, int count)
{
    int i;

    if (count == 0)
    {
        printf("(none)\n");
        return;
    }

    for (i = 0; i < count; i++)
        printf("%c ", guessed[i]);

    printf("\n");
}

/* Draw Hangman according to wrong attempts */
void drawHangman(int wrong)
{
    printf("\n  +---+\n");
    printf("  |   |\n");
    printf("  %c   |\n", (wrong >= 1) ? 'O' : ' ');

    if (wrong >= 4)
        printf(" /|\\  |\n");
    else if (wrong == 3)
        printf(" /|   |\n");
    else if (wrong == 2)
        printf("  |   |\n");
    else
        printf("      |\n");

    if (wrong >= 6)
        printf(" / \\  |\n");
    else if (wrong == 5)
        printf(" /    |\n");
    else
        printf("      |\n");

    printf("      |\n");
    printf("=========\n");
}
