class Server
{
	public:
		Server();
		~Server();
		Server& operator=(const Server&);
		Server(const Server&);

		void start();
		void stop();
		bool isRunning() const;
};