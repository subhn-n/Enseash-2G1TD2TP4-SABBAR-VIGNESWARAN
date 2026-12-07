#include <stdio.h>
#include <sys/wait.h>
#include "question1.h"
#include "question4.h"

#define PROMPT_SIZE 64
#define EXIT_FORMAT "enseash [exit:%d] %% "
#define SIGNAL_FORMAT "enseash [sign:%d] %% "

void displayPromptStatus(int status)
{
    char prompt[PROMPT_SIZE];

    if (WIFEXITED(status))
    {
        snprintf(prompt, PROMPT_SIZE, EXIT_FORMAT, WEXITSTATUS(status));
    }
    else if (WIFSIGNALED(status))
    {
        snprintf(prompt, PROMPT_SIZE, SIGNAL_FORMAT, WTERMSIG(status));
    }
    else
    {
        displayPrompt();
        return;
    }

    writeMessage(prompt);
}
