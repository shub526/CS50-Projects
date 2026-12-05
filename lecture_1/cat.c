#include <cs50.h>
#include <stdio.h>

int main()
{
    int n;
    while ( true )
    {
        n = get_int("What's n?\n");

        if (n<0)
        {
            continue;
        }
        else
        {
            break;
        }
    }
    //do
    //{
    //    n = get_int("What's n? ");
    //}
    //while(n<0);

    for (int i=0; i<n; i++)
    {
        printf("meow\n");
    }

    return 0;
}
