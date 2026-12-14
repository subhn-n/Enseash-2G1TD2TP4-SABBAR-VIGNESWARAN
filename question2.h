#ifndef QUESTION2_H
#define QUESTION2_H

#include <sys/types.h>

#define BUFFER_SIZE 1024
ssize_t readCommand(char *buffer);
int execCommand(char *command, long *executionTime);
#endif
