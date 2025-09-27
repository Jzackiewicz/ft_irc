#include "CommandExecutor.hpp"

void CommandExecutor::_handleCap(Server &_server, t_parsed &_parsed)
{ //TODO check if cheese.server is a valid server name (variable set in constructor)
	if (_parsed.tokens[1] == "LS")
	{
		std::string message = ":" + _server.getServerName() + " CAP * LS :";
		std::string output = message + "\r\n";
		std::cout << "\033[93mSending to fd " << "<\033[97m" << _parsed.client_fd << "\033[93m>: " << message << "\n... \033[0m";
		send(_parsed.client_fd, output.c_str(), output.size(), 0);
		std::cout << "\033[92mSent!\033[0m" << std::endl;
	}
	else if (_parsed.tokens[1] == "END")
	{
		std::string	message = ":cheese.server 001 " 
		+ _server.getClientByFd(_parsed.client_fd)->getNickname()
		+ " :Welcome to " + _server.getServerName() + "!";
		std::string	output = message + "\r\n";
		std::cout << "\033[93mSending to fd " << "<\033[97m" << _parsed.client_fd << "\033[93m>: " << message << "\n... \033[0m";
		send(_parsed.client_fd, output.c_str(), output.size(), 0);
		std::cout << "\033[92mSent! CAP Handshake Complete!\033[0m" << std::endl;
	}
}

void CommandExecutor::_handlePass(Server &_server, t_parsed &_parsed)
{

}

void CommandExecutor::_handleNick(Server &_server, t_parsed &_parsed)
{
	Client *currentClient = _server.getClientByFd(_parsed.client_fd);
	
	currentClient->setNickname(_parsed.tokens[1]);
	std::cout << "\033[93mSet user nickname at fd "
	<< "<\033[97m" << _parsed.client_fd
	<< "\033[93m> as \"\033[97m" << _parsed.tokens[1]
	<< "\033[93m\"\033[0m" << std::endl;
}

void CommandExecutor::_handleUser(Server &_server, t_parsed &_parsed)
{
	Client *currentClient = _server.getClientByFd(_parsed.client_fd);
	
	currentClient->setUsername(_parsed.tokens[1]);
	std::cout << "\033[93mSet user username at fd "
	<< "<\033[97m" << _parsed.client_fd
	<< "\033[93m> as \"\033[97m" << _parsed.tokens[1]
	<< "\033[93m\"\033[0m" << std::endl;
	
	currentClient->setRealname(_parsed.tokens[4]);
	std::cout << "\033[93mSet "
	<< "\033[97m" << currentClient->getUsername()
	<< "\033[93m's real name as \"\033[97m" << _parsed.tokens[4]
	<< "\033[93m\"\033[0m" << std::endl;
}

void CommandExecutor::_handleJoin(Server &_server, t_parsed &_parsed)
{
	Client *currentClient = _server.getClientByFd(_parsed.client_fd);
	
	std::cout << "\033[93mUser "
	<< "\033[97m" << currentClient->getUsername()
	<< "\033[93m used JOIN\033[0m" << std::endl;

	// std::cout << "Here we have to see whether the channel the user is "
	// << "joining already exists, if so we see if we can try join it, if not then "
	// << "we make a new channel and make the user an operator of that channel."
	// << std::endl;

	// check if channel already exists
	// if yes then join it
	// if no then make it
	Channel *_channel;

	_channel = _server.getChannelByName(_parsed.tokens[1]);
	if (_channel)
	{
		_channel->joinChannel(currentClient, _server.getServerName());
		std::cout << "joined existing channel" << std::endl;
	}
	else
	{
		Channel new_channel(_parsed.tokens[1], "No topic is set", currentClient);
		_server.addChannel(&new_channel);
		std::cout << "made new channel" << std::endl;
		new_channel.joinChannel(currentClient, _server.getServerName());
	}
}

void CommandExecutor::_handleTopic(Server &_server, t_parsed &_parsed)
{
	
}

void CommandExecutor::_handleInvite(Server &_server, t_parsed &_parsed)
{
	
}

void CommandExecutor::_handleKick(Server &_server, t_parsed &_parsed)
{

}

void CommandExecutor::_handleMode(Server &_server, t_parsed &_parsed)
{

}

void CommandExecutor::_handlePrivmsg(Server &_server, t_parsed &_parsed)
{

}

// NOTE: That case should NEVER be called
void CommandExecutor::_errorNonExistent(Server &_server, t_parsed &_parsed)
{
	std::cerr << "that s_parsed enum value shouldn't exist, fix your code dummy" << std::endl;
	std::cerr << "Failing case: " << _parsed.rawInput << std::endl;
	std::cerr << "Enum: " << _parsed.command << std::endl;
	std::cerr << "First element of vector: " << _parsed.tokens[0] << std::endl;
	_server.stop();
	exit(-1);
}

bool CommandExecutor::executeCommand(Server &_server, t_parsed &_parsed)
{
	switch (_parsed.command)
	{
	case s_parsed::NONE:
		return (false);
	case s_parsed::CAP:
		return (_handleCap(_server, _parsed), true);
	case s_parsed::PASS:
		return (_handlePass(_server, _parsed), true);
	case s_parsed::NICK:
		return (_handleNick(_server, _parsed), true);
	case s_parsed::USER:
		return (_handleUser(_server, _parsed), true);
	case s_parsed::JOIN:
		return (_handleJoin(_server, _parsed), true);
	case s_parsed::TOPIC:
		return (_handleTopic(_server, _parsed), true);
	case s_parsed::INVITE:
		return (_handleInvite(_server, _parsed), true);
	case s_parsed::KICK:
		return (_handleKick(_server, _parsed), true);
	case s_parsed::MODE:
		return (_handleMode(_server, _parsed), true);
	case s_parsed::PRIVMSG:
		return (_handlePrivmsg(_server, _parsed), true);
	default:
		return (_errorNonExistent(_server, _parsed), false);
	}
}
