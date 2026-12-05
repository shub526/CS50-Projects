#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int points(string Word)
{
    int sum = 0;
    int points[] = {1, 3, 3, 2, 1, 4, 2, 4, 1, 8, 5, 1, 3, 1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10};

    for (int i = 0, n = strlen(Word); i < n; i++)
    {
        if (isalpha(Word[i]))
        {
            char upper = toupper(Word[i]);
            sum = sum + points[upper - 'A'];  //gives index of each letter in the points array starting from index 0
        }
    }
    return sum;
}

int main()
{
    string Word1, Word2;
    bool valid;
    do
    {
        Word1 = get_string("Player 1: ");
        valid = true;
        for (int i = 0, n = strlen(Word1); i < n; i++)
        {
            if (!isalpha(Word1[i]) && !ispunct(Word1[i]))
            {
                valid = false;
                break;
            }

        }
    }
    while (!valid);

    do
    {
        Word2 = get_string("Player 2: ");
        valid = true;
        for (int i = 0, n = strlen(Word2); i < n; i++)
        {
            if (!isalpha(Word2[i]) && !ispunct(Word2[i]))
            {
                valid = false;
                break;
            }
        }
    }
    while (!valid);

    if (points(Word1) > points(Word2))
    {
        printf("Player 1 Wins\n");
    }
    else if (points(Word1) == points(Word2))
    {
        printf("Tie\n");
    }
    else
    {
        printf("Player 2 wins\n");
    }

    return 0;
}
