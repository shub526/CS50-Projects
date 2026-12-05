#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool key(string check)
{
    for (int i = 0; i < strlen(check); i++)
    {
        if (isalpha(check[i]) == 0)
        {
            return false;
        }
        for (int j = i + 1; j < strlen(check); j++)
        {
            if (toupper(check[i]) == toupper(check[j]))
            {
                return false;
            }
        }
    }
    return true;
}

void substitution(string key, string plain)
{
    printf("ciphertext: ");
    for (int k = 0; k < strlen(plain); k++)
    {
        for (int l = 0; l < strlen(key); l++)
        {
            if (isupper(key[l]) && isupper(plain[k]) && plain[k] - 65 == l)
            {
                printf("%c", key[l]);
            }
            else if(isupper(key[l]) && islower(plain[k]) && plain[k]-97 == l)
            {
                printf("%c", tolower(key[l]));
            }
            else if(islower(key[l]) && isupper(plain[k]) && plain[k] -65 == l)
            {
                printf("%c", toupper(key[l]));
            }
            else if(islower(key[l]) && islower(plain[k]) && plain[k] -97 == l)
            {
                printf("%c", key[l]);
            }
        }
        if (isalpha(plain[k]) == 0)
        {
            printf("%c", plain[k]);
        }
    }
    printf("\n");
}

int main(int argc, string argv[])
{
    if (argc != 2)
    {
        printf("Enter key only\n");
        return 1;
    }
    else if (strlen(argv[1]) != 26)
    {
        printf("Enter 26 alphabet key\n");
        return 1;
    }
    else if (key(argv[1]) == false)
    {
        printf("Enter every unique character in the key once\n");
        return 1;
    }
    else
    {
        string pt = get_string("plaintext: ");
        substitution(argv[1], pt);
    }

    return 0;
}
