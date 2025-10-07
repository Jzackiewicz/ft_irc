#include "../inc/Client.hpp"
#include <algorithm>
#include <errno.h>
#include <fcntl.h>
#include <iostream>
#include <stdexcept>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

Client::Client(int socket_fd, std::string server_name)
    : _socket_fd(socket_fd), _nickname(""), _username(""), _realname(""),
	_server_name(server_name), _is_active(true), _is_authenticated(false)
{
}

Client::~Client()
{
}

Client::Client(const Client &other)
    : _socket_fd(other._socket_fd), _nickname(other._nickname), _username(other._username),
	_realname(other._realname), _server_name(other._server_name), _is_active(other._is_active),
	_is_authenticated(other._is_authenticated)
{
}

Client &Client::operator=(const Client &other)
{
	if (this != &other)
	{
		this->cleanup();
		this->_socket_fd = other._socket_fd;
		this->_nickname = other._nickname;
		this->_username = other._username;
		this->_realname = other._realname;
		this->_server_name = other._server_name;
		this->_is_authenticated = other._is_authenticated;
		this->_is_active = other._is_active;
	}
	return (*this);
}

int Client::getSocketFd() const
{
	return (_socket_fd);
}

const std::string &Client::getNickname() const
{
	return (_nickname);
}

const std::string &Client::getUsername() const
{
	return (_username);
}

const std::string &Client::getRealname() const
{
	return (_realname);
}

std::string Client::getHostname() const
{
	std::string hostname;

	hostname = this->getNickname() + "!" + this->getUsername() + "@" + this->_server_name;
	return (hostname);
}

std::string Client::getServerName() const
{
	return (_server_name);
}

void Client::setNickname(const std::string &nickname)
{
	_nickname = nickname;
}

void Client::setUsername(const std::string &username)
{
	_username = username;
}

void Client::setRealname(const std::string &realname)
{
	_realname = realname;
}

bool Client::isAuthenticated() const
{
	return (_is_authenticated);
}

std::string Client::getActivity() const
{
	if (this->_is_active == true)
		return ("H");
	return ("G");
}

void Client::authenticate()
{
	_is_authenticated = true;
}

void Client::makeActive()
{
	this->_is_active = true;
}

void Client::makeInactive()
{
	this->_is_active = false;
}

void Client::receiveData(void)
{
	char buf[4096];
	ssize_t readBytes;

	readBytes = recv(_socket_fd, buf, sizeof(buf), 0);
	if (readBytes > 0)
	{
		if (std::find(buf, buf + readBytes, '\0') != buf + readBytes)
			throw std::runtime_error("Received null byte in data");
		this->_inputBuffer.append(buf, readBytes);
		return;
	}
	else if (readBytes == 0)
		throw std::runtime_error("Client disconnected");
	else // readBytes < 0
	{
		if (errno == EAGAIN || errno == EWOULDBLOCK)
			return; // No data to read
		throw std::runtime_error("recv error");
	}
}

bool Client::hasCompleteLine(void) const
{
	return !_inputBuffer.empty() && _inputBuffer.find("\r\n") != std::string::npos;
}

std::string Client::popLine(void)
{
	size_t endPos;
	std::string line;

	endPos = this->_inputBuffer.find("\r\n");
	if (endPos == std::string::npos)
		return ("");
	if (endPos + 2 > MAX_LINE_LENGTH)
		throw std::runtime_error("Message too long (>512)");
	line = this->_inputBuffer.substr(0, endPos);
	this->_inputBuffer.erase(0, endPos + 2);
	return (line);
}

void Client::cleanup(void)
{
	if (_socket_fd != -1)
	{
		close(_socket_fd);
		_socket_fd = -1;
	}
	_inputBuffer.clear();
	_nickname.clear();
	_username.clear();
	_realname.clear();
	_is_authenticated = false;
}

std::ostream &operator<<(std::ostream &os, const Client &client)
{
	return (os << "Client DEBUG\n"
	           << "Socket:		" << client.getSocketFd() << "\n"
	           << "Username:	" << client.getUsername() << "\n"
	           << "Nickname:	" << client.getNickname() << "\n"
	           << "Realname:	" << client.getRealname() << "\n"
	           << "Activity:	" << client.getActivity());
}
