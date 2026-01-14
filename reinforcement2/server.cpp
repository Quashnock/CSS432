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
#include <cstring>
using namespace std;

const unsigned int BUF_SIZE = 65535;

int main()
{

    int server_port = 12345;

    // set up the data structure
    sockaddr_in acceptSockAddr;

    bzero((char *)&acceptSockAddr, sizeof(acceptSockAddr));

    acceptSockAddr.sin_family = AF_INET;
    acceptSockAddr.sin_addr.s_addr = htonl(INADDR_ANY);
    acceptSockAddr.sin_port = htons(server_port);

    // Create the socket
    int serverSd = socket(AF_INET, SOCK_STREAM, 0);

    // Enable socket reuse without waiting for the OS to recycle it
    const int on = 1;
    setsockopt(serverSd, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(int));

    // Bind the socket
    bind(serverSd, (sockaddr *)&acceptSockAddr, sizeof(acceptSockAddr));

    if (listen(serverSd, 5) < 0)
    {
        cerr << "Listen failed" << endl;
        return -1;
    }

    cout << "Server listening on port " << server_port << endl;

    // Listen on the client socket
    sockaddr_in newSockAddr;
    socklen_t newSockAddrSize = sizeof(newSockAddr);

    while (1)
    {

        // Accept a new connection on the client socket
        int newSd = accept(serverSd, (sockaddr *)&newSockAddr, &newSockAddrSize);
        cout << "Client connected" << endl;

        char buf[BUF_SIZE];

        // Read data from the client
        int bytesRead = read(newSd, buf, BUF_SIZE - 1);

        if (bytesRead > 0)
        {
            buf[bytesRead] = '\0';
            cout << "Received: " << buf << endl;
        }

        close(newSd);
        cout << "Client disconnected" << endl;
    }

    close(serverSd);
    return 0;
}
