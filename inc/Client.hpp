#pragma once

#include <string>

#define MAX_LINE_LENGTH 512

class Client
{
	private:
		int			_socket_fd;
		std::string	_inputBuffer;
		std::string	_nickname;
		std::string	_username;
		std::string	_realname;
		std::string _server_name;
		bool		_is_active;
		bool		_is_authenticated;

	public:
		Client(int socket_fd, std::string server_name);
		~Client();
		Client(const Client& other);
		Client& operator=(const Client& other);

		void setNickname(const std::string& nickname);
		void setUsername(const std::string& username);
		void setRealname(const std::string& realname);
		int getSocketFd() const;
		const std::string& getNickname() const;
		const std::string& getUsername() const;
		const std::string& getRealname() const;
		std::string getHostname() const;
		std::string getServerName() const;
		bool isAuthenticated() const;
		std::string getActivity() const;

		void authenticate();

		void makeActive();
		void makeInactive();
		
		void receiveData(void);

		void cleanup(void);
		bool hasCompleteLine() const;
		std::string popLine();
};

std::ostream &operator << (std::ostream &os, const Client &client);

