#include "../inc/Server.hpp"
#include <iostream>
#include <sstream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <fcntl.h>
#include <cstdio>
#include <errno.h>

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
	this->stop();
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
	int     lfd;
	fd_set  read_fds;

	lfd = setupListenSocket(this->_port);
	std::cout << "Server is listening on port " << this->_port << "...\n";

	while (true)
	{
		FD_ZERO(&read_fds);
		FD_SET(lfd, &read_fds);
		int max_fd = lfd;

		for (size_t i = 0; i < this->_clients.size(); ++i)
		{
			FD_SET(this->_clients[i], &read_fds);
			if (this->_clients[i] > max_fd)
				max_fd = this->_clients[i];
		}
		if (select(max_fd + 1, &read_fds, NULL, NULL, NULL) < 0)
		{
			std::perror("select");
			break;
		}

		if (FD_ISSET(lfd, &read_fds))
		{
			for (;;)
			{
				sockaddr_in client_addr;
				socklen_t client_len = sizeof(client_addr);
				int cfd = accept(lfd, (sockaddr*)&client_addr, &client_len);
				if (cfd < 0)
				{
					std::perror("accept");
					break;
				}
				if (setNonBlocking(cfd) == -1)
				{
					std::perror("fcntl(O_NONBLOCK) on client");
					close(cfd);
					continue;
				}
				this->_clients.push_back(cfd);
				std::cout << "Client connected (fd=" << cfd << ")\n";
			}
		}

		for (size_t i = 0; i < this->_clients.size(); )
		{
			int fd = this->_clients[i];
			if (!FD_ISSET(fd, &read_fds))
			{
				++i;
				continue;
			}

			char buf[1024];
			while (true)
			{
				ssize_t n = recv(fd, buf, sizeof(buf), 0);
				if (n > 0)
				{
					ssize_t sent = 0;
					while (sent < n)
					{
						ssize_t m = send(fd, buf + sent, n - sent, 0);
						if (m < 0)
						{
							std::perror("send");
							close(fd);
							this->_clients.erase(this->_clients.begin() + i);
							break;
						}
						sent += m;
					}
				}
				else if (n == 0)
				{
					std::cout << "Client disconnected (fd=" << fd << ")\n";
					close(fd);
					this->_clients.erase(this->_clients.begin() + i);
					fd = -1;
				}
				else // n < 0
				{
					if (errno == EAGAIN || errno == EWOULDBLOCK)
						break;
					std::perror("recv");
					close(fd);
					this->_clients.erase(this->_clients.begin() + i);
					fd = -1;
				}

				if (fd == -1) break; // klient usunięty
				if (errno == EAGAIN || errno == EWOULDBLOCK) break;
				if (n < (ssize_t)sizeof(buf)) break;
			}
			if (fd != -1) ++i;
		}
	}
	close(lfd);
}

void Server::stop(void)
{
	for (size_t i = 0; i < this->_clients.size(); ++i)
		close(this->_clients[i]);
	this->_clients.clear();
	std::cout << "Server stopped.\n";
}