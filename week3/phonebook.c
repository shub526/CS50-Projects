#include <cs50.h>
#include <stdio.h>
#include <string.h>

int main()
{
    string name[] = {"shub", "abhi", "mayur", "yash"};
    string number[] = {"676767", "420420", "696969", "6742069"};

    string person = get_string("target: ");
    for(int i = 0; i<4; i++)
    {
        if(strcmp(name[i], person) == 0)
        {
            printf("Found %s\n", number[i]);
            return 0;
        }
    }
    printf("Person not found\n");
    return 1;
}
