#include "../inc/Server.hpp"
#include <iostream>
#include <sstream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <fcntl.h>

Server::Server(int argc, char **argv)
{
	if (argc != 3)
	{
		std::cerr << "Usage: " << argv[0] << " <port> <password>" << std::endl;
		throw (std::invalid_argument("Invalid arguments"));
	}
	loadPort(argv[1]);
	loadPassword(argv[2]);
	this->start();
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

int	Server::setNonBlocking(int fd)
{
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags == -1)
		return -1;
    return fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

void	Server::loadPort(char *s)
{
	int	port;

	if (!s)
		throw std::invalid_argument("Port string cannot be null");
	std::istringstream iss(s);

	iss >> port;
	if (!iss || !iss.eof() || port < 0 || port > 65535)
		throw std::invalid_argument("Invalid port number");
	this->_port = port;
}

void Server::loadPassword(char *s)
{
	if (!s || std::string(s).empty())
		throw std::invalid_argument("Password cannot be empty");
	this->_password = std::string(s);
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
	if (this->setNonBlocking(lfd) == -1)
	{
		close(lfd);
		throw (std::runtime_error("Failed to set socket to non-blocking"));
	}
	return (lfd);
}

void Server::start(void)
{
	int		lfd;
	fd_set	read_fds;

	lfd = setupListenSocket(this->_port);
	std::cout << "Server is listening on port " << this->_port << "...\n";

	while (true)
	{
		FD_ZERO(&read_fds);
		FD_SET(lfd, &read_fds);
		int max_fd = lfd;

		if (select(max_fd + 1, &read_fds, nullptr, nullptr, nullptr) < 0)
		{
			close(lfd);
			throw std::runtime_error("select failed");
		}

		if (FD_ISSET(lfd, &read_fds))
			break; // Exit loop when there is a connection request
	}
	sockaddr_in6 client_addr;
	socklen_t client_len = sizeof(client_addr);
	int cfd = accept(lfd, (sockaddr*)&client_addr, &client_len);
	if (cfd < 0)
		throw std::runtime_error("Failed to accept client connection");
	std::cout << "Client connected.\n";

	char buf[1024];
	ssize_t n = recv(cfd, buf, sizeof(buf)-1, 0);
	if (n > 0)
	{
		buf[n] = '\0';
		std::cout << "Recieved: " << buf << "\n";
		send(cfd, buf, n, 0);
	}
	close(cfd);
	close(lfd);
}
