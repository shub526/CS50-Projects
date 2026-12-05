#include <cs50.h>
#include <stdio.h>

int main()
{
    int Height, row, column, space;
    do
    {
        Height = get_int("Height: ");
    }
    while (Height < 1);

    for (row = 0; row < Height; row++)
    {
        for (space = Height - row - 1; space > 0; space--)
        {
            printf(" ");
        }
        for (column = 0; column <= row; column++)
        {
            printf("#");
        }
        printf("  ");

        for (column = 0; column < row + 1; column++)
        {
            printf("#");
        }
        printf("\n");
    }
}
