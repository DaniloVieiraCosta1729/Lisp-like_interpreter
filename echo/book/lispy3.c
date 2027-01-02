#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32

    #include <string.h>

    #define BUFFER_SIZE 512
    static char buffer[BUFFER_SIZE] = {0};

    char * readline(const char * output)
    {
        memset(buffer, 0, BUFFER_SIZE);
        
        printf("\e[1;96m%s\e[0m\n", output);
        fgets(buffer, BUFFER_SIZE, stdin);

        char * line = malloc(BUFFER_SIZE * sizeof(char) + 1);
        if(line == NULL) {return NULL;}
        strncpy(line, buffer, BUFFER_SIZE);

        return line;
    }

    void add_history(char * unused){} // i'll try to implement this later as an extra exercise, using ascii escape code to control de cursor and a stack to show the history.
#else
    #include <editline/readline.h>
    #include <editline/history.h>
#endif

int main(void)
{
    fputs("\e[1;96mLispy Version 0.0.0.0.1\e[0m\n", stdout);
    
    for(;;)
    {
        char * input = readline("lispy> ");
        if(input == NULL){continue;}

        add_history(input);

        printf("\e[1;95mCommand:\e[0m %s\n\n", input);
        free(input);
    }
}
