#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <stdio.h>
#include "question7.h"

#define INPUT_REDIRECTION "<"
#define OUTPUT_REDIRECTION ">"
#define FILE_PERMISSIONS S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH
#define SIZE_SYMBOL 2
#define MISSING_FILENAME "Missing filename.\n"

int makeRedirections(char *argv[])
{
  int fd;
  int targetFd;
  int flags;
  int j = 0;

    for (int i = 0; argv[i] != NULL; i++)
     {
      if (strncmp(argv[i], INPUT_REDIRECTION, SIZE_SYMBOL) == 0)
       {
        targetFd = STDIN_FILENO;
        flags = O_RDONLY;
        }
        else if (strncmp(argv[i], OUTPUT_REDIRECTION, SIZE_SYMBOL) == 0)
        {
          targetFd = STDOUT_FILENO;
          flags = O_WRONLY | O_CREAT | O_TRUNC;
        }
        else
        {
          argv[j] = argv[i];
          j++;
          continue;
        }

        if (argv[i + 1] == NULL ||
            strncmp(argv[i + 1], INPUT_REDIRECTION, SIZE_SYMBOL) == 0 ||
            strncmp(argv[i + 1], OUTPUT_REDIRECTION, SIZE_SYMBOL) == 0)
        {
            write(STDERR_FILENO, MISSING_FILENAME,
                  sizeof(MISSING_FILENAME) - 1);
            return -1;
        }

        if (close(targetFd) == -1)
        {
          perror("close");
          return -1;
        }

        fd = open(argv[i + 1], flags, FILE_PERMISSIONS);

        if (fd == -1)
        {
          perror("open");
          return -1;
        }

        if (fd != targetFd)
        {
          close(fd);
          return -1;
        }

        i++;
    }

    argv[j] = NULL;
    return 0;
}

