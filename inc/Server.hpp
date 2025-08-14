#include <string>
#include <stdexcept>
#include <vector>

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

	public:
		Server(int argc, char **argv);
		~Server(void);
		Server& operator=(const Server&);
		Server(const Server&);

		void start(void);
		void stop(void);
		bool isRunning(void) const;
};
