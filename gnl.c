# include <unistd.h>
# include <string.h>
# include <stdio.h>
# include <stdlib.h>
#include <fcntl.h>

# define SIZE 10

char *ft_strdup(char *str)
{
    char *tmp = malloc(strlen(str) + 1);
    if (!tmp)
        return(NULL);
    int i = 0;
    while (str[i])
    {
        tmp[i] = str[i];
        i++;
    }
    tmp[i] = '\0';
    return(tmp);
}

char *get_next_line(int fd)
{
    static char buff[SIZE];
    char line[70000];
    static int bytesread = 0;
    static int buffpos = 0;
    int linepos = 0;

    while (1)
    {
        if (buffpos >= bytesread)
        {
            bytesread = read(fd, buff, SIZE);
            buffpos = 0;
            if (bytesread <= 0)
                break;
        }
        line[linepos++] = buff[buffpos++];
        if (buff[buffpos - 1] == '\n')
            break;
    }
    line[linepos] = '\0';
    if (linepos == 0)
        return(NULL);
    return (ft_strdup(line));
}

int main ()
{
	int fd;
	char *line;

	fd = open ("filte.c", O_RDONLY);

	while ((line = get_next_line(fd)) != NULL)
	{
		printf("%s", line);
		free(line);
	}
	close (fd);
	return (0);
}