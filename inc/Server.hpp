#include <string>
#include <stdexcept>

class Server
{
	private:
		static int	getPort(char *s);
		std::string	getPassword(char *s);
		int			setupListenSocket(int port);

	public:
		Server(int argc, char **argv);
		~Server(void);
		Server& operator=(const Server&);
		Server(const Server&);

		void start(int port);
		void stop(void);
		bool isRunning(void) const;
};