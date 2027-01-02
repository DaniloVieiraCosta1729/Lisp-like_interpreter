// This version uses two header files that are new for me.

#include <stdio.h>
#include <editline/readline.h>
#include <editline/history.h>
#include <stdlib.h>

int main(void)
{
    puts("\e[1;92mLispy Version 0.0.0.0.1\e[0m\n");

    for(;;)
    {
        char * input = readline("lispy> "); // prints our message and then allocates enough memory to hold the response and returns the pointer to the response.

        add_history(input); // I couldn't find these function in the man pages, so I'm not sure yet how it is saving the content of input. 

        printf("\nNo you're a %s\n", input);

        free(input);
    }
}
