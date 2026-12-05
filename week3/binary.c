#include <cs50.h>
#include <stdio.h>

void binary(int n, int nums[], int count)
{
    int left = 0;
    int right = count -1;

    while(left<=right)
    {
        int middle = (left + right) /2;

        if(n == nums[middle])
        {
            printf("Key found at %d\n", middle);
            return;
        }
        else if(n>nums[middle])
        {
            left = middle+1;
        }
        else
        {
            right = middle-1;
        }
    }
    printf("Key not found\n");
}

int main()
{
    int numbers[] = {1, 5, 10, 20, 50, 100, 500};
    int c = 7;
    int key=get_int("Enter key: ");
    binary(key, numbers, c);
    return 0;
}
