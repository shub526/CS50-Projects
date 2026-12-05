#include <stdio.h>
#include <cs50.h>

void rec(int n)
{
    if(n<=0)
        return;
    rec(n-1);

    for(int i = 0; i<n; i++)
    {
        printf("#");
    }
    printf("\n");
}

int main()
{
    int height = 0;
    height = get_int("Height: ");

    rec(height);
}
 