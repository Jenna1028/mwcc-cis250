#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>


#define PORT 9090

int main()
{

	int server_fd, new_socket;
	server_fd = socket(AF_INET, SOCK_STREAM, 0); 

	if (server_fd <0)
	{
		perror("socket creation failed.");
		exit(1);
	}


	struct sockaddr_in address; //Create address
	address.sin_family = AF_INET; //Set the type : IPv4
	address.sin_addr.s_addr = INADDR_ANY;  //Listen on all available network interfaces
	address.sin_port = htons(PORT);  //Set the port and reverse the byte order of the hexidecimal port number

	if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) //Bind the address to the file descriptor
	{
		perror("Bind Failed."); 
		exit(1);
	}



	if (listen(server_fd, 3) < 0)
	{
		perror("Listen failed."); 
		exit(1);
	}

	// ACCEPT CONNECTIONS
	while (1)
	{
    		socklen_t addrlen = sizeof(address);
    		new_socket = accept(server_fd, (struct sockaddr *)&address, &addrlen);

    		if (new_socket < 0)
    		{
        		perror("Accept failed.");
        		continue;
    		}

    		printf("Client connected.\n");

    		// Read Data
    		while (1)
    		{
        		char buffer[1024] = {0};

        		ssize_t bytes_received = recv(new_socket, buffer, sizeof(buffer) - 1, 0);

        		if (bytes_received < 0)
        		{
            			perror("Receive failed.");
            			break;
        		}

        		if (bytes_received == 0)
        		{
            			printf("Client disconnected.\n");
            			break;
        		}

        		printf("Received: %s\n", buffer);

        		// Echo Response
        		if (send(new_socket, buffer, bytes_received, 0) < 0)
        		{
            			perror("Send failed.");
            			break;
        		}
    		}

    		// Close client socket
    		if (close(new_socket) < 0)
    		{
        		perror("Close failed.");
    		}
	}

// Clean up
if (close(server_fd) < 0)
{
    perror("Close failed.");
}

return 0;
}
