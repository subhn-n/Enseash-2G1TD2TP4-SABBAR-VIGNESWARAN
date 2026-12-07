# Projet ENSEASH

## Question 1:

We wanted to have a code architecture like in STM32CubeIDE, so main.c doesn't get too long and messed up. We created question1.c and question1.h.

Furthermore, because we do not want to create a long command with gcc every time, mentioning all the files created, like "gcc -Wall -Wextra main.c question1.c -o enseash", we made a Makefile.

So we only have to write the commands "make" and "./enseash".

We can also use "make clean" to get rid of the .o files after compilation.

For the code, we made a function, writeMessage, so we can include the test for an error in it, and we don't have to write it every time we want to display something.
