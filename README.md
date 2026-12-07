# Projet ENSEASH

## Question 1:

We wanted to have a code architecture like in STM32CubeIDE, so main.c doesn't get too long and messed up. We created question1.c and question1.h.

Furthermore, because we do not want to create a long command with gcc every time, mentioning all the files created, like "gcc -Wall -Wextra main.c question1.c -o enseash", we made a Makefile.

So we only have to write the commands "make" and "./enseash".

We can also use "make clean" to get rid of the .o files after compilation.

For the code, we made a function, writeMessage, so we can include the test for an error in it, and we don't have to write it every time we want to display something.

<img src="images/q1.png" width="472">


## Question 2:

In the readCommand function, there are two hidden issues. We need to manually add '\0' after reading the text.

Furthermore, when we validate the command by pressing Enter, a '\n' is added unintentionally, so we need to remove it and replace it with '\0'.

We also need to use the waitpid() function since we need to wait for the child process to finish the execution of the program before reading a new command.

In main.c, we use while(1) since we want to read and execute multiple commands.

We can ask ourselves why read() doesn't stop reading while we are writing (when we take a small break) and put a '\0' at the end. It is because read() is a blocking function and the terminal works in canonical mode by default. The terminal stores the characters we type and waits until we press Enter before making them available to read(). The read() function then puts the bytes into our buffer without adding a '\0'.


<img src="images/q2.png" width="457">


## Question 3 :

We compare the buffer with the string "exit". If they are the same, we leave the loop and display "Bye bye...". Since we want to display this message every time we leave the loop, we put the displayGoodbye() function outside the loop.


<img src="images/q3.png" width="472">




## Question 4 :

For this question, we modified the execCommand() function so it returns the status of the child process. To get this status, we replaced NULL with &status in the waitpid() function. Furthermore, we created a new function, displayPromptStatus(), to display the exit code or the signal number. We used snprintf() to build the string before displaying it with our writeMessage() function. In main.c, we initialized status to -1 since no command has been executed yet.

<img src="images/q4.png" width="472">


## Question 5: 
