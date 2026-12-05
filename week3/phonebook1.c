#include <stdio.h>
#include <cs50.h>
#include <string.h>

typedef struct
{
    string name;
    string number;
}person;

int main()
{
    person people[4];
    people[0].name = "shub";
    people[0].number = "676767";

    people[1].name = "abhi";
    people[1].number = "420420";

    people[2].name = "mayur";
    people[2].number = "696969";

    people[3].name = "yash";
    people[3].number = "6742069";

    string target = get_string("name: ");
    for(int i =0; i<4; i++)
    {
        if(strcmp(people[i].name, target) == 0)
        {
            printf("Found %s\n", people[i].number);
            return 0;
        }
    }
    printf("Not found\n");
    return 1;
}
