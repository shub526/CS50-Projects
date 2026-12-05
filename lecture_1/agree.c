#include <cs50.h>
#include <stdio.h>

int main()
{
    char c = get_char("Do you agree? \n");

    if( c == 'y' || c == 'Y')
    {
        printf("true \n");
    }
    else
    {
        printf("false \n");
    }

    return 0;
}
