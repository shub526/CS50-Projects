#include <cs50.h>
#include <stdio.h>

int main()
{
    int cash, change;
    do
    {
        cash = get_int("Cash: ");
    }
    while (cash <= 0);

    int coins = cash / 25;
    cash = cash % 25;

    coins = coins + cash / 10;
    cash = cash % 10;

    coins = coins + cash / 5;
    cash = cash % 5;

    coins = coins + cash;

    printf("Change is %d\n", coins);
}
