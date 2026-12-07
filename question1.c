#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "question1.h"


#define WELCOME_USER "Welcome to ENSEA Tiny Shell.\n"
#define EXIT_MESSAGE "Type 'exit' to quit.\n"
#define PROMPT "enseash %"

void writeMessage(const char* message)
{
  if (write(STDOUT_FILENO, message, strlen(message)) == -1){ 
      //strlen au lieu de sizeof pour ne pas compter le \0 à la fin. 
      
      perror("write");
      exit(EXIT_FAILURE);
      }
}


void displayWelcome(void)
{
  writeMessage(WELCOME_USER);
  writeMessage(EXIT_MESSAGE);
}

void displayPrompt(void)
{
  writeMessage(PROMPT);
}

