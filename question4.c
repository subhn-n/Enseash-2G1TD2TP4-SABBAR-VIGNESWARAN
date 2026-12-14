#include <stdio.h>
#include <sys/wait.h>
#include "question1.h"
#include "question4.h"

#define PROMPT_SIZE 64
#define EXIT_FORMAT "enseash [exit:%d|%ldms] %% "
#define SIGNAL_FORMAT "enseash [sign:%d|%ldms] %% "

void displayPromptStatus(int status, long executionTime)
{
    char prompt[PROMPT_SIZE];

    if (WIFEXITED(status))
    {
        snprintf(prompt, PROMPT_SIZE, EXIT_FORMAT, WEXITSTATUS(status), executionTime);
    }
    else if (WIFSIGNALED(status))
    {
        snprintf(prompt, PROMPT_SIZE, SIGNAL_FORMAT, WTERMSIG(status), executionTime);
    }
    else
    {
        displayPrompt();
        return;
    }

    writeMessage(prompt);
}
