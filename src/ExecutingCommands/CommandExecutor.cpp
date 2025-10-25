#include "CommandExecutor.hpp"

// TODO: Do not allow users to have special characters like @ in thier
//	names, it makes it look like their channel operators

void CommandExecutor::_handleCap(Server &_server, t_parsed &_parsed)
{ // TODO: check if cheese.server is ok to have as the server name
	std::string message;
	std::string output;

	if (_parsed.tokens[1] == "LS")
	{
		message = ":" + _server.getServerName() + " CAP * LS :multi-prefix away-notify extended-join account-notify";
		output = message + "\r\n";
		IrcUtil::sendRaw(_server.getClientByFd(_parsed.client_fd), output);
	}
	else if (_parsed.tokens[1] == "REQ")
	{
		message = "CAP * ACK :multi-prefix away-notify extended-join account-notify";
		output = message + "\r\n";
		IrcUtil::sendRaw(_server.getClientByFd(_parsed.client_fd), output);
	}
	else if (_parsed.tokens[1] == "END")
	{
		message = ":" + _server.getServerName() + " 001 " + _server.getClientByFd(_parsed.client_fd)->getNickname() +
		          " :Welcome to " + _server.getServerName() + "!";
		output = message + "\r\n";
		IrcUtil::sendRaw(_server.getClientByFd(_parsed.client_fd), output);
	}
}

void CommandExecutor::_handlePass(Server &_server, t_parsed &_parsed)
{
	Client *client = _server.getClientByFd(_parsed.client_fd);
	if (true == client->isAuthenticated())
		IrcUtil::sendNumeric(client, "462", "", ERR_ALREADYREGISTERED_462());
	std::string pwd = _server.getPassword();
	if ("" == pwd)
		client->authenticate();
	else
	{
		if (_parsed.tokens.size() != 2)
		{
			IrcUtil::sendNumeric(client, "461", "", ERR_NEEDMOREPARAMS_461("PASS"));
			return;
		}
		if (pwd != _parsed.tokens[1])
		{
			std::cerr << _parsed.tokens[1] << std::endl;
			IrcUtil::sendNumeric(client, "464", "", ERR_PASSWDMISMATCH_464());
			return;
		}
		client->authenticate();
	}
}

// TODO: Should also handle repeating nicknames and nickname issues
void CommandExecutor::_handleNick(Server &_server, t_parsed &_parsed)
{
	Client *currentClient = _server.getClientByFd(_parsed.client_fd);

	currentClient->setNickname(_parsed.tokens[1]);

	std::cout << "\033[93mSet user nickname at fd "
	          << "<\033[97m" << _parsed.client_fd << "\033[93m> as \"\033[97m" << _parsed.tokens[1]
	          << "\033[93m\"\033[0m" << std::endl;
}

void CommandExecutor::_handleUser(Server &_server, t_parsed &_parsed)
{
	Client *currentClient = _server.getClientByFd(_parsed.client_fd);
	if ("" != currentClient->getUsername())
	{
		IrcUtil::sendNumeric(currentClient, "462", "", ERR_ALREADYREGISTERED_462());
		return;
	}

	currentClient->setUsername(_parsed.tokens[1]);

	std::cout << "\033[93mSet user username at fd "
	          << "<\033[97m" << _parsed.client_fd << "\033[93m> as \"\033[97m" << _parsed.tokens[1]
	          << "\033[93m\"\033[0m" << std::endl;

	currentClient->setRealname(_parsed.tokens[4]);

	std::cout << "\033[93mSet "
	          << "\033[97m" << currentClient->getUsername() << "\033[93m's real name as \"\033[97m" << _parsed.tokens[4]
	          << "\033[93m\"\033[0m" << std::endl;
}

void CommandExecutor::_handleJoin(Server &_server, t_parsed &_parsed)
{
	Client *currentClient = _server.getClientByFd(_parsed.client_fd);

	std::cout << "\033[93mUser "
	          << "\033[97m" << currentClient->getUsername() << "\033[93m used JOIN\033[0m" << std::endl;

	Channel *_channel;
	_channel = _server.getChannelByName(_parsed.tokens[1]);
	if (_channel)
	{
		try
		{
			_channel->joinChannel(currentClient);
			std::cout << "\033[97m" << currentClient->getNickname()
			          << "\033[92m joined an existing channel named \033[97m" << _channel->getChannelName() << "\033[0m"
			          << std::endl;
		}
		catch (std::exception &e)
		{
			std::cerr << "Exception: " << e.what() << std::endl;
			std::cout << "\033[97m" << currentClient->getNickname()
			          << "\033[91m tried to join a new channel but couldn't\033[0m" << std::endl;
		}
	}
	else
	{
		try
		{
			Channel *new_channel = new Channel(_parsed.tokens[1], "No topic is set", currentClient);
			_server.addChannel(new_channel);
			new_channel->joinChannel(currentClient);
			std::cout << "\033[97m" << currentClient->getNickname() << "\033[92m created a new channel named \033[97m"
			          << new_channel->getChannelName() << "\033[0m" << std::endl;
			new_channel->makeOperator(currentClient, NULL);
		}
		catch (std::exception &e)
		{
			std::cerr << "Exception: " << e.what() << std::endl;
			std::cout << "\033[97m" << currentClient->getNickname()
			          << "\033[91m tried to create a new channel but couldn't\033[0m" << std::endl;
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

static void badModeInput(Client *requester, std::string target)
{
	IrcUtil::sendNumeric(requester, "696", target, "Invalid Mode");	
	std::cout << "\033[97m" << requester->getNickname() << "\033[91m used MODE incorrectly\033[0m" << std::endl;
}

void _handleMode_o(t_parsed &_parsed, Client *requester, Channel *channel)
{
	Client *target = channel->getClientByName(_parsed.tokens[3]);

	if (_parsed.tokens[2][0] == '+')
		return channel->makeOperator(target, requester);
	if (_parsed.tokens[2][0] == '-')
		return channel->removeOperator(target, requester);
}

void _handleMode_l(t_parsed &_parsed, Client *requester, Channel *channel)
{
	if (channel->checkIfOperator(requester) == false)
	{
		IrcUtil::sendNumeric(requester, "482", channel->getChannelName(), ERR_CHANOPRIVSNEEDED_482(channel->getChannelName()));
		std::cout << "\033[97m" << requester->getNickname() 
			<< "\033[91m tried change the user limit but didn't have "
			<< "the operator rights to do so\033[0m" << std::endl;
		return ;
	}
	if (_parsed.tokens[2][0] == '+' && _parsed.tokens.size() == 4)
	{
		int	size = atoi(_parsed.tokens[3].c_str());
		if (size > 0)
		{
			channel->setUserLimit(size);
			channel->broadcastToAll(requester, ":" + requester->getServerName() + " " + _parsed.rawInput + "\r\n");
			std::cout << "\033[97m" << requester->getNickname() 
			<< "\033[92m set a new user limit of \033[97m"
			<< size <<"\033[0m" << std::endl;
			return ;
		}
		else
			return badModeInput(requester, channel->getChannelName());
	}
	else if (_parsed.tokens[2][0] == '-' && _parsed.tokens.size() == 3)
	{
		channel->setUserLimit(0);
		channel->broadcastToAll(requester, ":" + requester->getServerName() + " " + _parsed.rawInput + "\r\n");
		std::cout << "\033[97m" << requester->getNickname() 
			<< "\033[92m removed a user limit\033[0m" << std::endl;
		return ;
	}
	else
		return badModeInput(requester, channel->getChannelName());
}
// MODE requires the inclusion of i (channel), t, k, o, l
// NOTE: Think if we want to handle each mode in separate function,
// example -> move the o code to _handleMode_o and so on and just call them in
// each case in vector
void CommandExecutor::_handleMode(Server &_server, t_parsed &_parsed)
{ // TODO: add i, t, k, and l functionality
	Client *requester;
	Channel *channel;

	if (_parsed.tokens.size() < 2)
		return badModeInput(requester, requester->getServerName());
	requester = _server.getClientByFd(_parsed.client_fd);
	channel = _server.getChannelByName(_parsed.tokens[1]);
	if (!channel)
		return badModeInput(requester, _parsed.tokens[1]);
	if (_parsed.tokens.size() == 4 && (_parsed.tokens[2] == "-o" || _parsed.tokens[2] == "+o"))
		_handleMode_o(_parsed, requester, channel);
	else if (_parsed.tokens.size() >= 3 && (_parsed.tokens[2] == "-l" || _parsed.tokens[2] == "+l"))
		_handleMode_l(_parsed, requester, channel);
	else
		return badModeInput(requester, channel->getChannelName());
}

void CommandExecutor::_handlePing(Server &_server, t_parsed &_parsed)
{
	std::string output;

	if (_parsed.tokens[1].empty())
	{
		IrcUtil::sendNumeric(_server.getClientByFd(_parsed.client_fd), "461", "", ERR_NEEDMOREPARAMS_461("PING"));
		return;
	}
	output = "PONG :" + _parsed.tokens[1] + "\r\n";
	IrcUtil::sendRaw(_server.getClientByFd(_parsed.client_fd), output);
}

void CommandExecutor::_handlePart(Server &_server, t_parsed &_parsed)
{
	Client *parting_client;
	Channel *channel_to_leave;
	std::string parting_message;

	parting_client = _server.getClientByFd(_parsed.client_fd);
	channel_to_leave = _server.getChannelByName(_parsed.tokens[1]);
	if (!channel_to_leave)
	{
		std::cout << "\033[97m" << parting_client->getNickname()
		          << "\033[91m tried to leave a channel that doesn't exist\033[0m" << std::endl;
		return;
	}
	for (size_t i = 2; i < _parsed.tokens.size(); i++)
	{
		parting_message += _parsed.tokens[i];
		if (i != _parsed.tokens.size() - 1)
			parting_message += " ";
	}
	channel_to_leave->broadcastToAll(parting_client, ":" + parting_client->getHostname() + " PART " +
	                                                     channel_to_leave->getChannelName() + " " + parting_message +
	                                                     "\r\n");
	channel_to_leave->leaveChannel(parting_client);
}

// WHO is requested after joining a channel, it is a request to list members.
void CommandExecutor::_handleWho(Server &_server, t_parsed &_parsed)
{
	std::string output;
	Client *_requester;
	Client *listed_client;
	Channel *channel;

	_requester = _server.getClientByFd(_parsed.client_fd);
	channel = _server.getChannelByName(_parsed.tokens[1]);

	if (!channel)
	{
		std::cout << "\033[97m" << _requester->getNickname()
		          << "\033[91m requested WHO for a channel that doesn't exist\033[0m" << std::endl;
		return;
	}
	for (size_t i = 0; i < channel->getUserCount(); i++)
	{
		listed_client = channel->getClientByIndex(i);
		output = ":" + _server.getServerName() + " 352 " // RPL_WHOREPLY
		         + _requester->getNickname() + " " + channel->getChannelName() + " " + listed_client->getUsername() +
		         " " + "localhost " + _server.getServerName() + " " + listed_client->getNickname() + " " +
		         listed_client->getActivity();
		if (channel->checkIfOperator(listed_client) == true)
			output = output + "@";
		output = output + " :0 " + listed_client->getRealname() + "\r\n";
		IrcUtil::sendRaw(_requester, output);
	}
	IrcUtil::sendNumeric(_requester, "315", channel->getChannelName(), RPL_ENDOFWHO_315());
}

void CommandExecutor::_handleQuit(Server &_server, t_parsed &_parsed)
{ // TODO: this is not called when a user QUITs. Check if this is even needed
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
	Client *currentClient = _server.getClientByFd(_parsed.client_fd);
	if (false == currentClient->isAuthenticated() &&
	    (_parsed.command != s_parsed::CAP && _parsed.command != s_parsed::PASS))
	{
		IrcUtil::sendNumeric(currentClient, "464", "", ERR_PASSWDMISMATCH_464());
		return (true);
	}
	else if (true == currentClient->isAuthenticated() &&
	         (currentClient->getNickname() == "" || currentClient->getUsername() == "") &&
	         (_parsed.command != s_parsed::NICK && _parsed.command != s_parsed::USER))
	{
		IrcUtil::sendNumeric(currentClient, "431", "", ERR_NONICKNAMEGIVEN_431());
		return (true);
	}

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
