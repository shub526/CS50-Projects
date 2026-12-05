#include <stdio.h>
#include <cs50.h>

int main()
{
    int x = get_int("Enter value of x: ");
    int y = get_int("Enter value of y: ");

    if( x < y )
    {
        printf("X is smaller than y\n");
    }

    else if ( x > y )
    {
        printf("X is greater than y \n");
    }

    else
    {
        printf("X is equal to y\n");
    }

    return 0;
}
