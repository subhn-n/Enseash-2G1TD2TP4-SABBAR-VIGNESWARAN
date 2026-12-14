#include <stddef.h>
#include "question6.h"

int parseCommand(char *command, char *argv[])
{
    int argc = 0;
    int newArgument = 1;

    for (int i = 0; command[i] != '\0'; i++)
    {
      if (command[i] == ' ' || command[i] == '\t')
        {
          command[i] = '\0';
          newArgument = 1;
        }
      else if (newArgument == 1){
            if (argc >= MAX_ARGS - 1)
            {
              return -1;
            }
            argv[argc] = &command[i];
            argc++;
            newArgument = 0;
        }
    }

    argv[argc] = NULL;
    return argc;
}
