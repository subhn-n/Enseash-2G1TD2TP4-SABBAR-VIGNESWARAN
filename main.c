#include <stdlib.h>
#include "question1.h"
#include "question2.h"

int main(void)
{
    displayWelcome();
    displayPrompt();
    
    char buffer[BUFFER_SIZE];

    while (1)
    {
        displayPrompt();
        
        if (readCommand(buffer) == 0)
        {
          break;
        }

        if (buffer[0] == '\0')
        {
          continue;
        }

        execCommand(buffer);
    }

    return EXIT_SUCCESS;

}
