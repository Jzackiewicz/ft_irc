#include "CommandExecutor.hpp"

void CommandExecutor::_handleTopic(Server &_server, t_parsed &_parsed)
{
}

void CommandExecutor::_handleInvite(Server &_server, t_parsed &_parsed)
{
}

void CommandExecutor::_handleKick(Server &_server, t_parsed &_parsed)
{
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
