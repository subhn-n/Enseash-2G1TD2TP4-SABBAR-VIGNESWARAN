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

For this question, we use the `clock_gettime()` function as suggested, which fills a `timespec` structure containing `tv_sec` and `tv_nsec` (the seconds and the remaining nanoseconds). We want to keep only the integer part of the duration in milliseconds.

However, there was an issue while computing the execution time. We realized that when the difference in nanoseconds became negative, the result could be off by 1 ms. The issue is that in C, integer division truncates the result towards zero. So we fixed this issue by subtracting one second from the seconds and adding its equivalent in nanoseconds to the nanoseconds.

To measure the execution time, in question2.c, in the execCommand function, we define the start just before `fork()` and the end right after `waitpid()` in the parent process. This gives us an approximation of the lifetime of the child process.

Then, we modified `question4.c` to slightly change the prompt by adding the execution time to the displayed information. Thus, we added a new parameter to the `displayPromptStatus()` function.

<img src="images/q5.png" width="472">

## Question 6 :

For this question, we created the `parseCommand()` function. The way this function works is quite simple. We go through the command entered in the shell, character by character. If there is a space or a tabulation, it means that we have reached the end of an argument. So we replace this character with `'\0'` to indicate the end of the previous argument, and we fill the `argv` array with the address of the next argument. We simply give it the address of the first character of each new argument. We also use the `newArgument` variable to avoid creating empty arguments when there are multiple consecutive spaces. At the end, we put a `NULL` pointer to indicate the end of the array.

Now, we go back to `question2.c`, in the `execCommand()` function, and we obviously check whether there are too many arguments or no arguments at all. But most importantly, we replace `execlp()` with `execvp()` since we now give it the `argv` array instead of listing all the arguments individually.

<img src="images/q6.png" width="472">


## Question 7 :

For this question, what we basically needed to do was to associate the standard output file descriptor with the targeted file, so that the program writes to this file instead of displaying its output in the terminal.

We did the same thing for the standard input.

To do so, we distinguish two cases depending on whether we have a `>` or a `<` in the command. In the first case, we want to write to a file instead of writing to the standard output (the terminal by default). In the second case, we want to read from a file instead of reading from the standard input (the keyboard by default).

In both cases, we close the corresponding standard file descriptor and open the targeted file. Since `open()` automatically returns the smallest available file descriptor, the file will take the file descriptor we just closed (1 for the standard output or 0 for the standard input).

The second goal of the `makeRedirections()` function is to keep only the useful arguments of the command, removing the redirection symbols (`>` and `<`) and their associated filenames, so that we can directly use the `argv` array in the `execvp()` function.

Furthermore, since the standard output may have been redirected to a file, we need to use the standard error (`stderr`) to make sure that error messages are not written to the targeted output file.

One question we asked ourselves was: since we changed the file descriptor associated with the standard output, how will we be able to display the next prompt? Will it be written to the targeted file instead of the terminal?

The answer is that the redirection is performed in the child process, not in the parent process. The child process inherits the file descriptors of the parent process, but modifying its own file descriptor table does not affect the parent's table. Therefore, our shell can still display the next prompt in the terminal.

<img src="images/q7.png" width="472">


