#include <stdio.h>

#define SIZE 2048

static char input[SIZE];

int main(void)
{
    puts("\e[1;34;10;10;240mLispy Version 0.0.0.0.1\e[0m\n");
    puts("Press Ctrl+c to Exit\n");

    for(;;)
    {
        fputs("\e[1;95mlispy>\e[0m ", stdout);
        fgets(input, SIZE, stdin);

        printf("\nNo you're a %s\n\n", input);
    }

    return 0;
}
