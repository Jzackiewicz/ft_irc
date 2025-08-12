#include "Server.hpp"

Server::Server()
{
	// Constructor implementation
}

Server::~Server()
{
	// Destructor implementation
}

Server::Server(const Server& other)
{
	// Copy constructor implementation
}

Server& Server::operator=(const Server& other)
{
	if (this != &other) {
		// Assignment operator implementation
	}
	return (*this);
}

void Server::start()
{
	int	lfd;

	lfd = socket(AF_INET6, SOCK_STREAM, 0);
	if (lfd < 0)
		throw std::runtime_error("Failed to create socket");
}