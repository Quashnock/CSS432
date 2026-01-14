#include <iostream>
#include <sys/types.h>   // socket, bind
#include <sys/socket.h>  // socket, bind, listen, inet_ntoa
#include <netinet/in.h>  // htonl, htons, inet_ntoa
#include <arpa/inet.h>   // inet_ntoa
#include <netdb.h>       // gethostbyname
#include <unistd.h>      // read, write, close
#include <strings.h>     // bzero
#include <netinet/tcp.h> // SO_REUSEADDR
#include <sys/uio.h>     // writev
#include <errno.h>
#include <string.h>
using namespace std;

int main(int argc, char *argv[])
{
    const int server_port = 12345;
    char send_string[256];
    char server_name[] = "127.0.0.1";

    printf("What should I send?\n");
    scanf("%s", send_string);

    // Create socket
    int clientSd = socket(AF_INET, SOCK_STREAM, 0);

    // Set up server address
    struct hostent *host = gethostbyname(server_name);

    sockaddr_in sendSockAddr;

    bzero((char *)&sendSockAddr, sizeof(sendSockAddr));

    sendSockAddr.sin_family = AF_INET;
    sendSockAddr.sin_addr.s_addr = inet_addr(inet_ntoa(*(struct in_addr *)*host->h_addr_list));
    sendSockAddr.sin_port = htons(server_port);

    // Connect to server
    int connectStatus = connect(clientSd, (sockaddr *)&sendSockAddr, sizeof(sendSockAddr));
    if (connectStatus < 0)
    {
        cerr << "Failed to connect to the server" << endl;
    }

    // Send message
    write(clientSd, send_string, strlen(send_string));

    close(clientSd);
    return 0;


    
}
