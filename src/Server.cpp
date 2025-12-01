#include "../inc/Server.hpp"
#include "../inc/CommandExecutor.hpp"
#include "../inc/CommandParser.hpp"
#include <algorithm>
#include <cstdio>
#include <errno.h>
#include <fcntl.h>
#include <iostream>
#include <netinet/in.h>
#include <sstream>
#include <unistd.h>

Server::Server(int argc, char **argv) : _name("Cheese.server")
{
	if (argc != 3)
	{
		std::cerr << "Usage: " << argv[0] << " <port> <password>" << std::endl;
		throw(std::invalid_argument("Invalid arguments"));
	}
	loadPort(argv[1]);
	loadPassword(argv[2]);
}

Server::~Server()
{
	this->stop();
}

std::string Server::getServerName()
{
	return (this->_name);
}

int Server::setNonBlocking(int fd)
{
	int flags = fcntl(fd, F_GETFL, 0);
	if (flags == -1)
		return -1;
	return fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

void Server::loadPort(char *s)
{
	int port;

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
	int lfd;
	int opt = 1;
	sockaddr_in addr;

	lfd = socket(AF_INET, SOCK_STREAM, 0);
	if (lfd < 0)
		throw(std::runtime_error("Failed to create socket"));

	if (setsockopt(lfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
	{
		close(lfd);
		throw(std::runtime_error("setsockopt failed"));
	}

	addr = sockaddr_in();
	addr.sin_family = AF_INET;
	addr.sin_port = htons(port);
	addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK); // 127.0.0.1

	if (bind(lfd, (sockaddr *)&addr, sizeof(addr)) < 0)
	{
		close(lfd);
		throw(std::runtime_error("Failed to bind socket"));
	}
	if (listen(lfd, SOMAXCONN) < 0)
	{
		close(lfd);
		throw(std::runtime_error("Failed to listen on socket"));
	}
	if (this->setNonBlocking(lfd) == -1)
	{
		close(lfd);
		throw(std::runtime_error("Failed to set socket to non-blocking"));
	}
	return (lfd);
}

void Server::loadClientsFds(int lfd, fd_set &read_fds, int &max_fd)
{
	FD_ZERO(&read_fds);
	FD_SET(lfd, &read_fds);
	max_fd = lfd;
	for (size_t i = 0; i < this->_clients.size(); i++)
	{
		FD_SET(this->_clients[i]->getSocketFd(), &read_fds);
		if (this->_clients[i]->getSocketFd() > max_fd)
			max_fd = this->_clients[i]->getSocketFd();
	}
}

void Server::acceptPendingConnections(int lfd)
{
	sockaddr_in client_addr;
	socklen_t client_len;
	Client *temp_client;
	int cfd;

	while (true)
	{
		client_len = sizeof(client_addr);
		cfd = accept(lfd, (sockaddr *)&client_addr, &client_len);
		if (cfd < 0)
		{
			if (errno == EAGAIN || errno == EWOULDBLOCK)
				break; // No more connections to accept
			std::perror("accept");
			break;
		}
		if (setNonBlocking(cfd) == -1)
		{
			std::perror("fcntl(O_NONBLOCK) on client");
			close(cfd);
			continue;
		}
		temp_client = new Client(cfd, this->_name);
		this->_clients.push_back(temp_client); // TODO: check
		std::cout << "Client connected (fd=" << cfd << ")\n";
	}
}

bool Server::handleClient(int clientIdx, fd_set &read_fds)
{
	Client *cl; //= this->_clients[clientIdx];
	int fd;// = cl->getSocketFd();

	if (clientIdx < 0 || static_cast<size_t>(clientIdx) >= this->_clients.size())
		return (false);
	cl = this->_clients[clientIdx];
	fd = cl->getSocketFd();
	if (!FD_ISSET(fd, &read_fds))
		return (false); // No data to read for this client
	try
	{
		cl->receiveData();
		while (cl->hasCompleteLine())
		{
			std::string message = cl->popLine();
			this->parseMessage(fd, message);
			if (std::find(this->_clients.begin(), this->_clients.end(), cl) == this->_clients.end())
				return (true); // Client removed during command execution
		}
		return (false);
	}
	catch (const std::runtime_error &e)
	{
		std::cerr << "Error handling client (fd=" << fd << "): " << e.what() << "\n";
		disconnectClient(cl);
		return (true);
	}
}

bool Server::disconnectClient(Client *client_to_disconnect)
{
	if (!client_to_disconnect)
		return (false);

	for (std::vector<Channel *>::iterator chan_it = this->_channels.begin(); chan_it != this->_channels.end(); ++chan_it)
	{
		Channel *channel = *chan_it;
		if (channel->checkIfConnected(client_to_disconnect))
			channel->leaveChannel(client_to_disconnect);
	}

	std::vector<Client *>::iterator it = std::find(this->_clients.begin(), this->_clients.end(), client_to_disconnect);
	if (it == this->_clients.end())
		return (false);

	int fd = client_to_disconnect->getSocketFd();
	std::cout << "Disconnecting client (fd=" << fd << ")\n";
	client_to_disconnect->cleanup();
	this->_clients.erase(it);
	delete client_to_disconnect;
	return (true);
}

void Server::parseMessage(int fd, const std::string &message)
{
	std::cout << "\033[96mRecieved from fd " << "<\033[97m" << fd << "\033[96m>:\033[93m" << message << "\033[0m"
	          << std::endl;
	t_parsed parsed_message = CommandParser::parseInput(fd, message);
	std::cout << "message parsed as: " << parsed_message.command << std::endl;
	for (unsigned long i = 0; i < parsed_message.tokens.size(); i++)
	{
		if (i == 0)
			std::cout << "tokens[" << i << "] \033[94m" << parsed_message.tokens[i] << "\033[0m" << std::endl;
		else
			std::cout << "tokens[" << i << "] " << parsed_message.tokens[i] << std::endl;
	}
	CommandExecutor::executeCommand(*this, parsed_message);
}

void Server::start(void)
{
	int lfd;
	fd_set read_fds;

	lfd = setupListenSocket(this->_port);
	std::cout << "Server is listening on port " << this->_port << "...\n";

	while (true)
	{
		int max_fd;
		loadClientsFds(lfd, read_fds, max_fd);
		if (select(max_fd + 1, &read_fds, NULL, NULL, NULL) < 0)
		{
			std::perror("select");
			break;
		}
		if (FD_ISSET(lfd, &read_fds))
			acceptPendingConnections(lfd);

		for (size_t i = 0; i < this->_clients.size();)
		{
			if (!handleClient(i, read_fds))
				++i;
		}
	}
	close(lfd);
}

void Server::stop(void)
{
	for (size_t i = 0; i < this->_clients.size(); i++)
	{
		this->_clients[i]->cleanup();
	}
	this->_clients.clear();
	std::cout << "Server stopped.\n";
}

Client *Server::getClientByFd(int fd)
{
	for (size_t i = 0; i < this->_clients.size(); i++)
	{
		if (this->_clients[i]->getSocketFd() == fd)
			return (this->_clients[i]);
	}
	return (NULL);
}

// NOTE: IRC client names are NOT case-sensitive; that means Bob and bob are the same nick.
Client *Server::getClientByNickname(const std::string &nickname)
{
	std::string nick_to_find = nickname;
	std::string	nick_to_check;

	std::transform(
		nick_to_find.begin(),
		nick_to_find.end(),
		nick_to_find.begin(),
		static_cast<int(*)(int)>(std::toupper));

	for (size_t i = 0; i < this->_clients.size(); i++)
	{
		nick_to_check = _clients[i]->getNickname();
		std::transform(
			nick_to_check.begin(),
			nick_to_check.end(),
			nick_to_check.begin(),
			static_cast<int(*)(int)>(std::toupper));
		if (nick_to_check == nick_to_find)
			return (this->_clients[i]);
	}
	return (NULL);
}

Channel *Server::getChannelByName(std::string name)
{
	if (this->_channels.empty())
		return (NULL);
	for (size_t i = 0; i < this->_channels.size(); i++)
	{
		if (this->_channels[i]->getChannelName() == name)
			return (this->_channels[i]);
	}
	return (NULL);
}

std::vector<std::string> Server::getClientsNicknames()
{
	std::vector<std::string> nicknames;
	for (size_t i = 0; i < _clients.size(); i++)
	{
		nicknames.push_back(_clients[i]->getNickname());
	}
	return nicknames;
}

std::string Server::getPassword() const
{
	return (this->_password);
}

void Server::addChannel(Channel *channel)
{
	this->_channels.push_back(channel);
}

void Server::removeChannel(Channel *channel)
{
	for (size_t i = 0; i < this->_channels.size(); i++)
	{
		if (this->_channels[i]->getChannelName() == channel->getChannelName())
		{
			this->_channels.erase(this->_channels.begin() + i);
			return;
		}
	}
}

std::string Server::findUnregisteredNick(void)
{
	int					unreg_user_count = 1;
	std::string			nick = "NoName";
	std::ostringstream	oss;

	for (size_t i = 0; i < this->_clients.size(); i++) // I know this is terribly inefficient, but this will only be ran if a new user joins without a nickname, so it wont happen alot
	{ // Here we look through every possible unregisteredUserj
		oss.str(""); // flush out oss to be empty again
		oss.clear(); // remove any errors that might've happened for whatever reason
		oss << unreg_user_count;
		for (size_t j = 0; j < this->_clients.size(); j++)
		{ // Here we look whether UnregisteredUserj exists
			if (this->_clients[j]->getNickname() == nick + oss.str())
				unreg_user_count++;
		}
	}
	return (nick + oss.str());
}

void Server::broadcastToAll(std::string raw)
{
	for (size_t i = 0; i < this->_clients.size(); i++)
		IrcUtil::sendRaw(_clients[i], raw);
}
