#include<stdio.h>
int main()
{
    FILE *f1,*f2;
    char fname1[15],fname2[15],ch;
    printf("enter input file name: ");
    scanf("%s",fname1);
    printf("\nenter output file name: ");
    scanf("%s",fname2);
    f1 = fopen(fname1, "r");
    if(f1 == NULL)
    {
        printf("\nfile not found!!");
    }
    else
    {
        f2 = fopen(fname2, "w");
        if (f2 == NULL)
        {
            printf("\nnot able to create file...");
        }
        else
        {
            ch = fgetc(f1);
            while(ch!= EOF)
            {
                fputc(ch,f2);
                ch = fgetc(f1);
            }
            printf("contents are copied");
            fclose(f1);
            fclose(f2);
            return 0;
        }
    }
}