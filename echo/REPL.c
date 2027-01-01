#include <stdio.h>
#include <string.h>

typedef enum {QUIT, MSG} Token;
typedef struct {Token token; char * msg;} Instruction;

#define BUFFER_SIZE 524
static char buffer[BUFFER_SIZE] = {0};

void runRepl(Instruction * i);

int main(void)
{
    printf("\e[1m \e[1;34;10;10;245mEcho REPL\e[0m\n");

    Instruction msg = {MSG, buffer};

    while(msg.token)
    {
        runRepl(&msg);
    }

    return 0;
}

void runRepl(Instruction * inst)
{
    if(inst->token == QUIT) {return;};

    memset(buffer, 0, BUFFER_SIZE);
    fgets(buffer, BUFFER_SIZE, stdin);

    printf("Command:\e[1;34;200;200;10m %s\e[0m\n", inst->msg);
    for(int i = 0; i < BUFFER_SIZE - 5; i++)
    {
        if(!strncmp(".quit", buffer + i, 5))
        {
            inst->token = QUIT;
        }
    }
}
