#include <stdio.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <assert.h>
#include <string.h>
#include <unistd.h>

#define SOCKET_PATH "unixSocket"
#define BUFFER_SIZE 512

static char buffer[BUFFER_SIZE] = {0};
static char answer[BUFFER_SIZE] = {0};

void requestCommand(int socketFD, const char * command, char * response);
void runREPL();

int main(void)
{
    runREPL();
    return 0;
}

void runREPL()
{
    int we;
    assert((we = socket(AF_UNIX, SOCK_STREAM, 0)) >= 0);

    struct sockaddr_un our_addr = {0};
    our_addr.sun_family = AF_UNIX;
    strncpy(our_addr.sun_path, SOCKET_PATH, sizeof(our_addr.sun_path) - 1);
    socklen_t our_addr_len = sizeof(our_addr);

    assert(connect(we, (struct sockaddr *)&our_addr, our_addr_len) == 0);

    printf("Attempting connection...\n");

    for(;;)
    {
        printf("\e[1;34;10;10;245m>>\e[0m  ");
        if(!fgets(buffer, BUFFER_SIZE, stdin)) {break;}

        write(we, buffer, strlen(buffer));

        int bytes = read(we, answer, BUFFER_SIZE - 1);
        if(bytes <= 0) {break;}

        printf("\n\e[1;34;200;0;200m%s\e[0m\n", answer);

        memset(buffer, 0, BUFFER_SIZE);
        memset(answer, 0, BUFFER_SIZE);
    }

    close(we);
}
