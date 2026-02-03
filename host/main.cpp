#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>

const uint16_t RENODE_PORT = 3456;

int main()
{
	WSADATA wsaData;
	WSAStartup(MAKEWORD(2, 2), &wsaData);

	SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

	sockaddr_in serverAddr{};
	serverAddr.sin_family = AF_INET;
	serverAddr.sin_port = htons(RENODE_PORT);
	inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr);

	if (connect(sock, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR)
	{
		std::cerr << "Connection failed\n";
		return 1;
	}

	char buffer[256];

	while (true)
	{
		int bytesReceived = recv(sock, buffer, sizeof(buffer) - 1, 0);
		if (bytesReceived <= 0)
			break;

		buffer[bytesReceived] = '\0';
		std::cout << buffer;
	}

	closesocket(sock);
	WSACleanup();
	return 0;
}
