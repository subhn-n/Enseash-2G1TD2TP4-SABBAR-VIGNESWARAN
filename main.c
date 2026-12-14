#include <stdlib.h>
#include <string.h>
#include "question1.h"
#include "question2.h"
#include "question3.h"
#include "question4.h"


#define EXIT_COMMAND "exit"
#define NO_STATUS -1

int main(void)
{
    displayWelcome();
    
    char buffer[BUFFER_SIZE];
    int status = NO_STATUS;
    long executionTime = 0;

    while (1)
    {
        
        if (status == NO_STATUS)
        {
          displayPrompt();
        }
        else{
          displayPromptStatus(status,  executionTime);
        }
         readCommand(buffer);
        
       if (strncmp(buffer, EXIT_COMMAND, BUFFER_SIZE) == 0)
        {
            break;  //leaves the loop if exit is given
        }
        
        if (buffer[0] == '\0')
        {
          continue; // for the issue of pressing only enter
        }

          status = execCommand(buffer,  &executionTime);
    }
    
    displayGoodbye();
    return EXIT_SUCCESS;

}



