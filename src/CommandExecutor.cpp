#include "CommandExecutor.hpp"

void CommandExecutor::_handleCap(Server &_server, t_parsed &_parsed)
{ //TODO check if cheese.server is a valid server name (variable set in constructor)
	std::string message;
	std::string output;
	
	if (_parsed.tokens[1] == "LS")
	{
		message = ":" + _server.getServerName() + " CAP * LS :multi-prefix away-notify extended-join account-notify";
		output = message + "\r\n";
		std::cout << "\033[93mSending to fd " << "<\033[97m"
			<< _parsed.client_fd << "\033[93m>: " << message << "\n... \033[0m";
		send(_parsed.client_fd, output.c_str(), output.size(), 0);
		std::cout << "\033[92mSent!\033[0m" << std::endl;
	}
	else if (_parsed.tokens[1] == "REQ")
	{
		message = "CAP * ACK :multi-prefix away-notify extended-join account-notify";
		output = message + "\r\n";
		std::cout << "\033[93mSending to fd " << "<\033[97m"
			<< _parsed.client_fd << "\033[93m>: " << message << "\n... \033[0m";
		send(_parsed.client_fd, output.c_str(), output.size(), 0);
		std::cout << "\033[92mSent!\033[0m" << std::endl;
	}
	else if (_parsed.tokens[1] == "END")
	{
		message = ":cheese.server 001 " 
		+ _server.getClientByFd(_parsed.client_fd)->getNickname()
		+ " :Welcome to " + _server.getServerName() + "!";
		output = message + "\r\n";
		std::cout << "\033[93mSending to fd " << "<\033[97m" << _parsed.client_fd
			<< "\033[93m>: " << message << "\n... \033[0m";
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

	Channel *_channel;
	_channel = _server.getChannelByName(_parsed.tokens[1]);
	if (_channel)
	{
		_channel->joinChannel(currentClient, _server.getServerName());

		std::cout << "\033[97m" << currentClient->getNickname() 
		<< "\033[92m joined an existing channel named \033[97m"
		<< _channel->getChannelName() << "\033[0m" << std::endl;
	}
	else
	{
		try
		{
			Channel new_channel(_parsed.tokens[1], "No topic is set", 
				currentClient, _server.getServerName());
			_server.addChannel(&new_channel);
			new_channel.joinChannel(currentClient, _server.getServerName());

			std::cout << "\033[97m" << currentClient->getNickname() 
			<< "\033[92m created a new channel named \033[97m" 
			<< new_channel.getChannelName() << "\033[0m" << std::endl;
		}
		catch (std::exception &e)
		{
			std::cerr << "Exception: " << e.what() << std::endl;
			std::cout << "\033[97m" << currentClient->getNickname() 
			<< "\033[91m tried to create a new channel but couldn't\033[0m"
			<< std::endl;
		}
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

//TODO test halloy message "/PING 123 231 321", the server only reads /PING 123
void CommandExecutor::_handlePing(Server &_server, t_parsed &_parsed)
{
	std::string output;

	output = "PONG :" + _parsed.tokens[1] + "\r\n";
	IrcUtil::sendWithDebug(_server.getClientByFd(_parsed.client_fd), output);
}

void CommandExecutor::_handlePart(Server &_server, t_parsed &_parsed)
{

}

// WHO is requested after joining a channel, it is a request to list members.
void CommandExecutor::_handleWho(Server &_server, t_parsed &_parsed)
{
	std::string names_list;
	std::string	output;
	Client		*_requestor;
	Client		*listed_client;
	Channel		*channel;

	_requestor = _server.getClientByFd(_parsed.client_fd);
	channel = _server.getChannelByName(_parsed.tokens[1]);

	std::cout << "TEST START" << std::endl;
	for (size_t i = 0; i < channel->getUserCount(); ++i)
	{ //TODO URGENT FIND SEG FAULT AND BAD ALLOC IN THIS BLOCK
		listed_client = channel->getClientByIndex(i);
		std::cout << "TEST MID1" << std::endl;
		output = ":" + _server.getServerName() + " 352 "; //RPL_WHOREPLY
		std::cout << "TEST MID2" << std::endl;
		output = output	+ _requestor->getNickname() + " " + channel->getChannelName() + " ";
		std::cout << "TEST MID3" << std::endl;
		output = output		+ listed_client->getUsername() + " ";
		std::cout << "TEST MID4" << std::endl;
		output = output		+ "localhost ";
		std::cout << "TEST MID5" << std::endl;
		output = output		+ _server.getServerName() + " " + listed_client->getNickname() + " ";
		std::cout << "TEST MID6" << std::endl; // THIS LINE IS NEVER REACHED
		output = output		+ listed_client->getActivity() + " :0 " + listed_client->getRealname();
		std::cout << "TEST MID7" << std::endl;
		output = output		+ "\r\n";
		std::cout << "TEST MID8" << std::endl;
		IrcUtil::sendWithDebug(_requestor, output);
		std::cout << "TEST MID9" << std::endl;
	}
	std::cout << "TEST END" << std::endl;
	output = IrcUtil::formOutput(_server.getServerName(), _requestor, "315", // RPL_ENDOFWHO
		channel->getChannelName(), "End of /WHO list");
	IrcUtil::sendWithDebug(_requestor, output);
}

void CommandExecutor::_handleQuit(Server &_server, t_parsed &_parsed)
{ //TODO this is not called when a user QUITs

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
	case s_parsed::PING:
		return (_handlePing(_server, _parsed), true);
	case s_parsed::PART:
		return (_handlePart(_server, _parsed), true);
	case s_parsed::WHO:
		return (_handleWho(_server, _parsed), true);
	case s_parsed::QUIT:
		return (_handleQuit(_server, _parsed), true);
	default:
		return (_errorNonExistent(_server, _parsed), false);
	}
}
