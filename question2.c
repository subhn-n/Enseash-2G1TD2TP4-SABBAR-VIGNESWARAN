#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include "question2.h"
#include <time.h>
#include "question5.h"
#include "question1.h"
#include "question6.h"
#include "question7.h"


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

int execCommand(char *command, long *executionTime)
{
    pid_t pid;
    int status;
    struct timespec start;
    struct timespec end;

    char *argv[MAX_ARGS];
    int argc = parseCommand(command, argv);

    if (argc == -1)
    {
        writeMessage("Too many arguments.\n");
        return -1;
    }

    if (argc == 0)
    {
        return -1;
    }


    if (clock_gettime(CLOCK_MONOTONIC, &start) == -1)
    {
        perror("clock_gettime");
        return -1;
    }

    pid = fork();

    if (pid == -1)
    {
        perror("fork");
        return -1;
    }

    if (pid == 0)
    {
      if (makeRedirections(argv)==-1 )
	{
	exit(EXIT_FAILURE);
 	 }
	
	if (argv[0]==NULL)
	{
	exit(EXIT_SUCCESS); 				// for instance, > fichier.txt is a valid command 
	}
  	
        execvp(argv[0], argv);
        perror("execlp");
        exit(EXIT_FAILURE);
    }
    else
    {
        if (waitpid(pid, &status, 0) == -1)
        {
            perror("waitpid");
            return -1;
        }
    }

    if (clock_gettime(CLOCK_MONOTONIC, &end) == -1)
    {
        perror("clock_gettime");
        return -1;
    }

    *executionTime = calculateExecutionTime(start, end);
    return status;
}
