#include <cs50.h>
#include <stdio.h>

void brand(long credit_copy)
{
    if (credit_copy / 10000000000000 == 34 || credit_copy / 10000000000000 == 37)
    {
        printf("AMEX\n");
    }
    else if (credit_copy / 100000000000000 == 51 || credit_copy / 100000000000000 == 52 ||
             credit_copy / 100000000000000 == 53 || credit_copy / 100000000000000 == 54 ||
             credit_copy / 100000000000000 == 55)
    {
        printf("MASTERCARD\n");
    }
    else if (credit_copy / 1000000000000 == 4 || credit_copy / 1000000000000000 == 4)
    {
        printf("VISA\n");
    }
    else
    {
        printf("INVALID\n");
    }
}

void checksum(long credit)
{
    long remain = 0, first = 0, alt = 0;
    long credit_copy = credit;
    while (credit != 0)
    {
        first = credit % 10;
        credit = credit / 10;
        alt = credit % 10;
        alt = alt * 2;
        alt = alt / 10 + alt % 10;
        remain = remain + first + alt;
        credit = credit / 10;
    }

    if (remain % 10 == 0)
    {
        brand(credit_copy);
    }
    else
    {
        printf("INVALID\n");
    }
}

int main()
{
    long credit = 0;
    do
    {
        credit = get_long("Number: ");
    }
    while (credit < 0);

    checksum(credit);

    return 0;
}
