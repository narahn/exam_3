# include <unistd.h>
# include <string.h>
# include <stdlib.h>
# include <stdio.h>

void sort (char *str, int len)
{
    int i = 0;
    while (i < len - 1)
    {
        int j = 0;
        while (j < len)
        {
            if (str[i] > str[j])
            {
                char tmp = str[i];
                str[i] = str[j];
                str[j] = tmp;
            }
            j++;
        }
        i++;
    }
}

void permute(char *str, char *res, int *use, int len, int depth)
{
    if (len == depth)
    {
        puts(res);
        return;
    }
    int i = 0;
    while (i < len)
    {
        if (!use[i])
        {
            use[i] = 1;
            res[depth] = str[i];
            permute(str, res, use, len, depth + 1);
            use[i] = 0;
        }
        i++;
    }
}

int main (int argc, char **argv)
{
    if (argc != 2)
        return (1);
    int len = 0;
    while (argv[1][len])
        len++;
    int *use = calloc(len, sizeof(int));
    char *res = malloc(len + 1);
    if (!use || !res)
        return(1);
    sort (argv[1], len);
    permute(argv[1], res, use, len, 0);
}