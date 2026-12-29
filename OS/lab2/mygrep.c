#include <unistd.h>
#include <fcntl.h>

int present(char *line, char *word) //grepping
{
    int i, j;

    for (i = 0; line[i] != '\0'; i++)
    {
        j = 0;//start over again

        while (word[j] != '\0' && line[i + j] == word[j])
            j++;

        if (word[j] == '\0')
            return 1;
    }

    return 0;
}

int main(int argc, char *argv[])
{

    int fd = open(argv[1], O_RDONLY);

    if (fd < 0)
        return 1;

    char ch;
    char line[1024];
    int idx = 0;

    while (read(fd, &ch, 1) > 0)
    {
        if (ch != '\n')
        {
            line[idx++] = ch;
        }
        else
        {
            line[idx] = '\0';

            if (present(line, argv[2]))
            {
                write(1, line, idx);
                write(1, "\n", 1);
            }

            idx = 0;
        }
    }

    
    if (idx > 0)
    {
        line[idx] = '\0';

        if (present(line, argv[2]))
        {
            write(1, line, idx);
            write(1, "\n", 1);
        }
    }

    close(fd);
    return 0;
}
