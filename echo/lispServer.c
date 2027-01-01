#include <sys/socket.h>
#include <sys/un.h>
#include <string.h>
#include <assert.h>

typedef struct {int finished, index, length; char condition;} Iterator; // finished {0 means NO, 1 means YES}
#define SET_ITERATOR_NULL(ptr) do {\
        memset(ptr, 0, sizeof(*ptr));\
    } while(0)

#define BUFFER_SIZE 512
static char buffer[BUFFER_SIZE] = {0};

void server(const char * socketPath);
void setNewLine(const char * b, Iterator * iterator);
void sendLine(int clientFD, const char * source, Iterator * iterator);
void REPL(int clientFD, const char * b);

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

void setNewLine(const char * b, Iterator * iterator)
{
    if(iterator->finished == 1) {return;}

    if(iterator->length == 0) 
    {
        while(b[iterator->length + 1] != iterator->condition)
        {
            if(b[iterator->length] == 0) {iterator->finished = 1; return;}
            iterator->length++;
        }

        return;
    }

    int nextLine = iterator->index;
    int length = nextLine;
    while(b[nextLine + 1] != iterator->condition)
    {
        if(b[nextLine + 1] == 0){iterator->finished = 1; return;}

        nextLine++;
    }
    
    length = nextLine - length;

    iterator->length = length;

    if(b[nextLine + 2] == 0){iterator->finished = 1; return;}
    iterator->index = nextLine + 2;
}

void sendLine(int clientFD, const char * source, Iterator * iterator)
{
    if(iterator->finished == 1) {return;}

    send(clientFD, source + iterator->index, iterator->length, 0);
}

void REPL(int clientFD, const char * b)
{
    se
}
