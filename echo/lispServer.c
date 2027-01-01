#include <sys/socket.h>
#include <sys/un.h>
#include <string.h>
#include <assert.h>

#define BUFFER_SIZE 512
static char buffer[BUFFER_SIZE] = {0};

void server(const char * socketPath);

int main(void)
{
    server("temp");
}

void server(const char * socketPath)
{
    int server = socket(AF_UNIX, SOCK_SEQPACKET | SOCK_CLOEXEC, 0);
    assert(server > 3);

    struct sockaddr_un addrServer = {0};
        addrServer.sun_family = AF_UNIX;
        strncpy(addrServer.sun_family, "temp.sock", sizeof(addrServer.sun_path) - 1);
    socklen_t sLen = sizeof(addrServer);

    assert(bind(server, (struct sockaddr *)&addrServer, sLen) == 0);
    assert(listen(server, 5) == 0);

    int client = 0;
    client = accept(server, NULL, NULL);
    assert(client > 3);

    for(;;)
    {
        memset(buffer, 0, BUFFER_SIZE);
        read(client, buffer, BUFFER_SIZE - 1);

        REPL(client, buffer);
    }
}


