# include <unistd.h>
# include <stdlib.h>
# include <string.h>
# include <stdio.h>

int ft_strlen(char *str)
{
    int i = 0;
    while (str[i])
        i++;
    return(i);
}

int min_to_remove(char *str)
{
    int close = 0;
    int open = 0;
    int i = 0;

    while (str[i])
    {
        if (str[i] == '(')
            open++;
        else if (str[i] == ')')
        {
            if (open > 0)
                open--;
            else
                close++;
        }
        i++;
    }
    return(open + close);
}

void solve(int i, int to_remove, int removed, char *str)
{
    if (i == ft_strlen(str))
    {
        if (to_remove == removed && !min_to_remove(str))
            puts(str);
        return;
    }
    if (to_remove < removed)
        return;
    if (str[i] == '(' || str[i] == ')')
    {
        char tmp = str[i];
        str[i] = ' ';
        solve(i + 1, to_remove, removed + 1, str);
        str[i] = tmp;
        solve(i + 1, to_remove, removed, str);
    }
    else
        solve(i + 1, to_remove, removed, str);
}

int main (int argc, char **argv)
{
    if (argc != 2)
    {
        write(1, "\n", 1);
        return(0);
    }
    char *str = argv[1];
    if (!min_to_remove(str))
    {
        puts(str);
        return(0);
    }
    solve(0, min_to_remove(str), 0, str);
    return(0);
}