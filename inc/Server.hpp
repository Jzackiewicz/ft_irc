#pragma once

#include <string>
#include <stdexcept>
#include <vector>
#include <sys/socket.h>

class Server
{
	private:
		std::string			_password;
		int					_port;
		std::vector<int>	_clients;

		void		loadPort(char *s);
		void		loadPassword(char *s);
		static int	setNonBlocking(int fd);
		int			setupListenSocket(int port);
		void		loadClientsFds(int lfd, fd_set &read_fds, int &max_fd);
		void		acceptPendingConnections(int lfd);
		bool		handleClient(int clientIdx, fd_set &read_fds);

	public:
		Server(int argc, char **argv);
		~Server(void);
		Server& operator=(const Server&);
		Server(const Server&);

		void start(void);
		void stop(void);
		bool isRunning(void) const;
};
