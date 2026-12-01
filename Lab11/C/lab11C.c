#include <stdio.h>

int ProcessTXT(const char *fname)
{
    FILE *fin = fopen(fname, "r");
    if (fin == NULL)
        return -1;
    

    int ch;
    int consecutive = 0;
    int count = 0;

    while (( ch = fgetc (fin)) != EOF)
    {
        if (ch == '*')
        {
            consecutive++;
            if (consecutive >= 3)
            {
                count++;
            }
        }
        else
        {
            consecutive = 0;
        }
    }
    
    fclose (fin);
    return count;
}

int main(void)
{
    int result = ProcessTXT("input.txt");

    if (result == -1)
        printf("Не вдалося відкрити файл.\n");
    else if (result == 0)
        printf("Не знайдено входжень '***' у файлі.\n");
    else
        printf("Кількість входжень '***' у файлі: %d\n", result);

    return 0;
}