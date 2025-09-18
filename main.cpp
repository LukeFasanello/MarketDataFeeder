#include <iostream>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cstdio>
#include <cstring>
#include <iostream>

int main()
{

    //Create an unbound socket, setting the family to AF_INET(IPv4), the type to stream, and the protocol to TCP
    int server_fd = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (server_fd < 0)
    {
        std::perror("Socket Creation Failure");
        return 0;
    }

    // Preventing "Socket Already In Use" message
    int yes = 1;
    ::setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

    // Fill the sockaddr_in struct with appropriate information
    sockaddr_in my_addr{};
    my_addr.sin_len = sizeof(my_addr);
    my_addr.sin_family = AF_INET;
    my_addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK); //s_addr is uint32_t, hence htonl
    my_addr.sin_port = htons(5555); // sin_port is uint16_t, hence htons

    //Bind the socket to a port and the loopback IP Address
    if (::bind(server_fd, reinterpret_cast<sockaddr*>(&my_addr), sizeof(my_addr)) < 0)
    {
        //If Binding fails because socket already in use, type lsof -i :5555
        // to see if there are any processes still listening on port 5555
        std::perror("Socket Bind Failure");
        ::close(server_fd); // Close the socket if the bind fails
        return 0;
    }

    if (::listen(server_fd, 1) < 0)
    {
        std::perror("Listening Failure");
        ::close(server_fd);
        return 0;
    }
    std::cout << "Listening..." << std::endl;

    int client_fd{};
    sockaddr_in client_addr{};
    socklen_t client_addr_size = sizeof(client_addr);
    client_fd = accept(server_fd, reinterpret_cast<sockaddr*>(&client_addr), &client_addr_size);
    if (client_fd < 0)
    {
        std::perror("Accept Connection Failure");
        ::close(server_fd);
        return 0;
    }

    const char* msg = "Feeder: Hello\n";
    ::send(client_fd, msg, std::strlen(msg), 0);

    ::close(client_fd);
    ::close(server_fd);
    return 0;
}
