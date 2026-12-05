#include <cs50.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

float letters(string let)
{
    int words =1, letts=0;
    float L;
    for(int i = 0, m = strlen(let); i<m; i++)
    {
        if(isspace(let[i]))
        {
            words++;
        }
        if(isalpha(let[i]))
        {
            letts++;
        }
    }
    L = (letts / (float) words) * 100;
    return L;
}

float sentence(string sen)
{
    int sent = 0, words = 1;
    for (int i=0, n=strlen(sen); i<n; i++)
    {
        if(sen[i] == '.' || sen[i] == '!' || sen[i] == '?')
        {
            sent++;
        }
        if (isspace(sen[i]))
        {
            words++;
        }
    }
    float S = (sent / (float) words)*100;
    return S;
}

int main()
{
    string text;
    bool valid;
    int index =0;
    do
    {
        text = get_string("Text: ");
        valid = true;
        for(int i = 0, n = strlen(text); i<n; i++)
        {
            if(!isalpha(text[i]) && !isblank(text[i]) && !ispunct(text[i]))
            {
                valid = false;
                break;
            }
        }
    }
    while(!valid);

    index = round((0.0588 * letters(text)) - (0.296 * sentence(text)) - 15.8);

    if( index <= 1 )
    {
        printf("Before Grade 1\n");
    }
    else if( index >=16)
    {
        printf("Grade 16+\n");
    }
    else
    {
        printf("Grade %d\n", index);
    }

    return 0;
}
