#include "../inc/Server.hpp"
#include <iostream>
#include <sstream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

Server::Server(int argc, char **argv)
{
	if (argc != 3)
	{
		std::cerr << "Usage: " << argv[0] << " <port> <password>" << std::endl;
		throw std::invalid_argument("Invalid arguments");
	}
	int port = getPort(argv[1]);
	this->start(port);
}

Server::~Server()
{
	// Destructor implementation
}

Server::Server(const Server& other)
{
	(void)other; // Suppress unused parameter warning
	// Copy constructor implementation
}

Server& Server::operator=(const Server& other)
{
	if (this != &other) {
		// Assignment operator implementation
	}
	return (*this);
}

int			Server::getPort(char *s)
{
	int	port;

	if (!s)
		throw std::invalid_argument("Port string cannot be null");
	std::istringstream iss(s);

	iss >> port;
	if (!iss || !iss.eof() || port < 0 || port > 65535)
		throw std::invalid_argument("Invalid port number");
	return port;
}

int Server::setupListenSocket(int port)
{
	int	lfd;
	int opt = 1;
	sockaddr_in addr;

	lfd = socket(AF_INET, SOCK_STREAM, 0);
	if (lfd < 0)
		throw (std::runtime_error("Failed to create socket"));

	if (setsockopt(lfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
	{
		close(lfd);
		throw (std::runtime_error("setsockopt failed"));
	}

	addr = sockaddr_in();
	addr.sin_family = AF_INET;
	addr.sin_port = htons(port);
	addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

	if (bind(lfd, (sockaddr*)&addr, sizeof(addr)) < 0)
	{
		close(lfd);
		throw (std::runtime_error("Failed to bind socket"));
	}
	if (listen(lfd, SOMAXCONN) < 0)
	{
		close(lfd);
		throw (std::runtime_error("Failed to listen on socket"));
	}
	return lfd;
}

void Server::start(int port)
{
	int	lfd;

	lfd = setupListenSocket(port);
	std::cout << "Server is listening on port " << port << "...\n";

	sockaddr_in6 client_addr;
	socklen_t client_len = sizeof(client_addr);
	int cfd = accept(lfd, (sockaddr*)&client_addr, &client_len);
	if (cfd < 0)
		throw std::runtime_error("Failed to accept client connection");
	std::cout << "Client connected.\n";

	char buf[1024];
	ssize_t n = recv(cfd, buf, sizeof(buf)-1, 0); // odbiór
	if (n > 0)
	{
		buf[n] = '\0';
		std::cout << "Recieved: " << buf << "\n";
		send(cfd, buf, n, 0);
	}

	close(cfd);
	close(lfd);
}
