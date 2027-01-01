#include <sys/socket.h>
#include <sys/un.h>
#include <string.h>
#include <assert.h>
#include <unistd.h>
#include <stdio.h>

typedef struct {int finished, index, length; char condition;} Iterator; // finished {0 means NO, 1 means YES}
#define SET_ITERATOR_NULL(ptr) do {\
        memset(ptr, 0, sizeof(*ptr));\
    } while(0)

#define TEMPLATE_MSG "Command: "
#define SOCKET_PATH "unixSocket"
#define BUFFER_SIZE 512
static char buffer[BUFFER_SIZE] = {0};
static char answer[BUFFER_SIZE] = {0};
static Iterator iterator = {0};

void server(const char * socketPath);
void setNewLine(const char * b, Iterator * iterator);
void sendLine(int clientFD, Iterator * iterator);
int REPL(int clientFD);
int findQuit(const char * request);

int main(void)
{
    server(SOCKET_PATH);

    return 0;
}

void server(const char * socketPath)
{
    int server = socket(AF_UNIX, SOCK_STREAM, 0);
    assert(server >= 0);

    struct sockaddr_un addrServer = {0};
        addrServer.sun_family = AF_UNIX;
        strncpy(addrServer.sun_path, socketPath, sizeof(addrServer.sun_path) - 1);
    socklen_t sLen = sizeof(addrServer);

    assert(bind(server, (struct sockaddr *)&addrServer, sLen) == 0);
    assert(listen(server, 5) == 0);

    int client = 0;
    client = accept(server, NULL, NULL);
    assert(client > 3);

    int replOn = 1;
    while(replOn)
    {
        SET_ITERATOR_NULL(&iterator);
        replOn = REPL(client);
    }

    close(client);
    close(server);
    unlink(SOCKET_PATH);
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

void sendLine(int clientFD, Iterator * iterator)
{
    if(iterator->finished == 1) {return;}

    int start = iterator->index;
    sprintf(answer, "%s",TEMPLATE_MSG);
    for (size_t i = 0; i < iterator->length; i++)
    {
        answer[strlen(TEMPLATE_MSG) + i] = buffer[i + start]; // next time i'll check the bouderies.
    }    

    send(clientFD, answer, strlen(answer), 0);
    memset(answer, 0, BUFFER_SIZE);
}

int REPL(int clientFD)
{
    int result = 1;

    memset(buffer, 0, BUFFER_SIZE);
    read(clientFD, buffer, BUFFER_SIZE - 1);

    result = findQuit(buffer);
    
    while (!iterator.finished)
    {
        setNewLine(buffer, &iterator);
        if (iterator.finished)
        {
            return result;
        }
        
        sendLine(clientFD, &iterator);        
    }    

    return result;
}

int findQuit(const char * request)
{
    int rLen = strlen(request);
    int qLen = strlen(".quit");
    if(qLen > rLen) {return 1;}
    
    for (size_t i = 0; i <= rLen - qLen; i++)
    {
        if(!strncmp(request + i, ".quit", qLen)) {return 0;}
    }

    return 1;        
}
