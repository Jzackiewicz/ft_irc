#pragma once

#include "Channel.hpp"
#include "Client.hpp"
#include <map>
#include <stdexcept>
#include <string>
#include <sys/socket.h>
#include <vector>
#include <algorithm>

class Server
{
  private:
	std::string _name;
	std::string _password;
	int _port;
	std::vector<Client *> _clients;
	std::vector<Channel *> _channels;

	void loadPort(char *s);
	void loadPassword(char *s);
	static int setNonBlocking(int fd);
	int setupListenSocket(int port);
	void loadClientsFds(int lfd, fd_set &read_fds, int &max_fd);
	void acceptPendingConnections(int lfd);
	bool handleClient(int clientIdx, fd_set &read_fds);
	bool disconnectClient(int clientIdx, const char *reason);
	void parseMessage(int fd, const std::string &message);

  public:
	Server(int argc, char **argv);
	~Server(void);
	std::string getServerName();
	Client *getClientByFd(int fd);
	Client *getClientByNickname(const std::string &nickname);
	Channel *getChannelByName(std::string name);
	std::vector<std::string> getClientsNicknames();
	std::string getPassword() const;
	void addChannel(Channel *channel);
	void removeChannel(Channel *channel);
	std::string findUnregisteredNick(void);
	void broadcastToAll(std::string raw);

	void start(void);
	void stop(void);
	bool isRunning(void) const;
};
