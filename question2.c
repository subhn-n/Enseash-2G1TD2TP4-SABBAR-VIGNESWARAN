#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include "question2.h"


ssize_t readCommand(char *buffer)
{
    ssize_t ret;
    ret = read(STDIN_FILENO, buffer, BUFFER_SIZE - 1); //add \0 manually at the end

    if (ret == -1)
    {
      perror("read");
      exit(EXIT_FAILURE);
    }

    buffer[ret] = '\0';


    if (ret > 0 && buffer[ret - 1] == '\n') //the enter to valid the command leaves \n so we replace it with /0
    
    {
        buffer[ret - 1] = '\0';
    }

    return ret;
}


void execCommand(char *command)
{
    pid_t pid;
    pid = fork();

    if (pid == -1)
    {
      perror("fork");
      return;
    }


    if (pid == 0)
    {
      execlp(command, command, (char *)NULL);
      perror("execlp");
      exit(EXIT_FAILURE);
    }
    else
    {
        if (waitpid(pid, NULL, 0) == -1)
        {
          perror("waitpid"); //wait for the last command to finish before reading a new one
          
          exit(EXIT_FAILURE);
        }
    }
}
