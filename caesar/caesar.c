#include <cs50.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

bool notin(string check)
{
    for (int i = 0; i < strlen(check); i++)
    {
       if(isdigit(check[i]) == 0)
       {
        return false;
       }
    }
    return true;
}

void cipher(string ct, int n)
{
    printf("ciphertext: ");
    for (int i = 0; i < strlen(ct); i++)
    {
        if (isupper(ct[i]))
        {
            printf("%c", ((ct[i] - 65 + n) % 26) + 65);
        }
        else if (islower(ct[i]))
        {
            printf("%c", ((ct[i] - 97 + n) % 26) + 97); // Use 97 for lowercase!
        }
        else
        {
            printf("%c", ct[i]);
        }
    }
    printf("\n");
}

int main(int argc, string argv[])
{
    if (argc !=2)
    {
        printf("Error, enter only one string\n");
        return 1;
    }
    else if(notin(argv[1]) == false)     // string argv[1] should be an integer only
    {
        printf("Usage: ./caesar key\n");
        return 1;
    }
    else
    {
        string pt = get_string("plaintext: ");
        cipher(pt, atoi(argv[1]));
    }

    return 0;
}
