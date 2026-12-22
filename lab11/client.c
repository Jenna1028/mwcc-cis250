#include <arpa/inet.h>  //htons
#include <stdio.h>      //print f, perror
#include <stdlib.h>    //exit
#include <string.h>    //strlen
#include <sys/socket.h> //socket
#include <unistd.h>   //close
#include <netinet/in.h>

#define IP_ADDR "127.0.0.1"
#define PORT 9090

int main()
{
	//Create socket
	int sock = 0; 
	sock = socket(AF_INET, SOCK_STREAM, 0);
	if (sock < 0)
	{
		perror("Socket creation failed.");
		exit(1);
	}

	//Connect to the server
	struct sockaddr_in server_addr;
	server_addr.sin_family = AF_INET;
	server_addr.sin_port = htons(PORT);

	if (inet_pton(AF_INET, IP_ADDR, &server_addr.sin_addr) <= 0)
	{
		perror("Invalid Address.");
		exit(1);
	}

	if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr))<0)
	{
		perror("Connection failure.");
		exit(1);
	}

	//Input loop
	while (1)
	{
		char message [1024] = {0};

		printf("Enter message: ");

		if (fgets(message, sizeof(message), stdin) == NULL)
		{
			break;
		}

		//Allow user to quit
		if (strcmp(message, "exit\n") == 0)
		{
			break;
		}

		//Send message
		if (send(sock, message, strlen(message), 0) < 0)
		{
			perror("Send failed.");
			break;
		}

		//Receive server response.
		char buffer[1024] = {0};

		ssize_t bytes_received = recv(sock, buffer, sizeof(buffer) - 1, 0);
		if (bytes_received < 0)
		{
			perror("Received failed.");
			break;
		}

		if (bytes_received == 0)
		{
			printf("Server disconnected. \n");
			break;
		}

		printf("Received: %s", buffer);
	}

	//Clean up
	if (close(sock) < 0)
	{
		perror("Close failed.");
		return 1;
	}


	return 0;
}
