#include <cs50.h>
#include <stdio.h>

int main()
{
    int numbers[] = {1, 5, 10, 50, 100, 500, 1000};
    int key = get_int("Enter key: ");

    for (int i = 0; i < 7; i++)
    {
        if (numbers[i] == key)
        {
            printf("Key found at %d\n", numbers[i]);
            return 0;
        }
    }

    printf("Key not found\n");
    return 1;
}
