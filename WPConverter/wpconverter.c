#include <stdio.h>

FILE *fin, *fout;
char c;

int main(int argc, char **args)
{

    if (argc >= 2)
        fin = fopen(args[1], "r");
    else
        fin = fopen("LedMatrix.html", "r");

    fout = fopen("string.txt", "w");

    if (fin == NULL)
        printf("Errore nell'apertura del file");

    c = fgetc(fin);
    while (c != EOF)
    {

        if (c == '\n')
            fprintf(fout, "%s", "\\n");
        else if (c == '"')
            fprintf(fout, "%s", "\\\"");
        else
            fprintf(fout, "%c", c);

        c = fgetc(fin);
    }

    fclose(fin);
    fclose(fout);
    return 0;
}