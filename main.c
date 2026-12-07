#include <stdlib.h>
#include <string.h>
#include "question1.h"
#include "question2.h"
#include "question3.h"

#define EXIT_COMMAND "exit"

int main(void)
{
    displayWelcome();
    
    char buffer[BUFFER_SIZE];

    while (1)
    {
        displayPrompt();
        readCommand(buffer);
        
        
       if (strncmp(buffer, EXIT_COMMAND, BUFFER_SIZE) == 0)
        {
            break;  //leaves the loop if exit is given
        }
        
        if (buffer[0] == '\0')
        {
          continue; // for the issue of pressing only enter
        }

        execCommand(buffer);
    }
    
    displayGoodbye();

    return EXIT_SUCCESS;

}



