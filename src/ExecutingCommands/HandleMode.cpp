#include "CommandExecutor.hpp"

static void badModeInput(Client *requester, std::string target)
{
	std::cout << "\033[97m" << requester->getNickname() << "\033[91m used MODE incorrectly\033[0m" << std::endl;
}

void _handleMode_o(t_parsed &_parsed, Client *requester, Channel *channel)
{
	Client *target = channel->getClientByName(_parsed.tokens[3]);

	if (!target)
	{ // TODO test this situation and check whether ERR_NOSUCHNICK is formatted correctly
		IrcUtil::sendNumeric(requester, "401", _parsed.tokens[3], ERR_NOSUCHNICK_401());
		return (badModeInput(requester, _parsed.tokens[1]));
	}
	if (channel->checkIfConnected(target) == false)
	{ // TODO test this situation
		IrcUtil::sendNumeric(target, "442", channel->getChannelName(), ERR_NOTONCHANNEL_442());
		return (badModeInput(requester, _parsed.tokens[1]));
	}
	if (_parsed.tokens[2][0] == '+')
		return channel->makeOperator(target, requester);
	if (_parsed.tokens[2][0] == '-')
		return channel->removeOperator(target, requester);
}

// TODO Should we really print "sets mode +t" if the t mode was already set as +t?
// 	for example if the topic is locked with +t, then if somebody uses /mode +t
//	(which would change nothing), should we really print "sets mode +t"?

void _handleMode_l(t_parsed &_parsed, Client *requester, Channel *channel)
{
	if (_parsed.tokens[2][0] == '+' && _parsed.tokens.size() == 4)
	{
		int	size = atoi(_parsed.tokens[3].c_str());
		if (size > 0)
		{
			channel->setUserLimit(size);
			channel->broadcastToAll(requester, ":" + requester->getHostname() + " " + _parsed.rawInput + "\r\n");
			std::cout << "\033[97m" << requester->getNickname() 
			<< "\033[92m set a new user limit of \033[97m"
			<< size <<"\033[0m" << std::endl;
			return ;
		}
		else
			return (badModeInput(requester, channel->getChannelName()));
	}
	else if (_parsed.tokens[2][0] == '-' && _parsed.tokens.size() == 3)
	{
		channel->setUserLimit(0);
		channel->broadcastToAll(requester, ":" + requester->getHostname() + " " + _parsed.rawInput + "\r\n");
		std::cout << "\033[97m" << requester->getNickname() 
			<< "\033[92m removed a user limit\033[0m" << std::endl;
		return ;
	}
	else
		return (badModeInput(requester, channel->getChannelName()));
}

void _handleMode_k(t_parsed &_parsed, Client *requester, Channel *channel)
{
	if (_parsed.tokens[2][0] == '+' && _parsed.tokens.size() == 4)
	{
		channel->setPassword(_parsed.tokens[3]);
		channel->broadcastToAll(requester, ":" + requester->getHostname() + " " + _parsed.rawInput + "\r\n");
		std::cout << "\033[97m" << requester->getNickname() 
		<< "\033[92m set a new channel password: \033[97m"
		<< _parsed.tokens[3] <<"\033[0m" << std::endl;
		return ;
	}
	else if (_parsed.tokens[2][0] == '-' && _parsed.tokens.size() == 3)
	{
		channel->setPassword("");
		channel->broadcastToAll(requester, ":" + requester->getHostname() + " " + _parsed.rawInput + "\r\n");
		std::cout << "\033[97m" << requester->getNickname() 
			<< "\033[92m removed password protection on a channel\033[0m" << std::endl;
		return ;
	}
	else
		return (badModeInput(requester, channel->getChannelName()));
}

void _handleMode_i(t_parsed &_parsed, Client *requester, Channel *channel)
{
	if (_parsed.tokens[2][0] == '+')
		channel->enableInviteOnly();
	else
		channel->disableInviteOnly();
	channel->broadcastToAll(requester, ":" + requester->getHostname() + " " + _parsed.rawInput + "\r\n");
	std::cout << "\033[97m" << requester->getNickname() 
	<< "\033[92m set a new channel mode: \033[97m"
	<< _parsed.tokens[2] <<"\033[0m" << std::endl;
}

void _handleMode_t(t_parsed &_parsed, Client *requester, Channel *channel)
{
	if (_parsed.tokens[2][0] == '+')
		channel->lockTopic();
	else
		channel->unlockTopic();
	channel->broadcastToAll(requester, ":" + requester->getHostname() + " " + _parsed.rawInput + "\r\n");
	std::cout << "\033[97m" << requester->getNickname() 
	<< "\033[92m set a new channel mode: \033[97m"
	<< _parsed.tokens[2] <<"\033[0m" << std::endl;
}

void _listModes(Client *requester, Channel *channel)
{
	std::string channelModes = channel->getModes();
	
	IrcUtil::sendNumeric(requester, "324", channel->getChannelName(),
		RPL_CHANNELMODEIS_324(channel->getChannelName(), channelModes, ""));
}

void CommandExecutor::_handleMode(Server &_server, t_parsed &_parsed)
{
	Client	*requester;
	Channel	*channel;
	char	newMode;

	requester = _server.getClientByFd(_parsed.client_fd);
	if (_parsed.tokens.size() < 2)
	{
		IrcUtil::sendNumeric(requester, "461", "MODE", ERR_NEEDMOREPARAMS_461("MODE"));
		return (badModeInput(requester, _parsed.tokens[0]));
	}
	channel = _server.getChannelByName(_parsed.tokens[1]);
	if (!channel)
	{
		IrcUtil::sendNumeric(requester, "403", _parsed.tokens[1], ERR_NOSUCHCHANNEL_403());
		return (badModeInput(requester, _parsed.tokens[1]));
	}
	if (channel->checkIfConnected(requester) == false)
	{
		IrcUtil::sendNumeric(requester, "442", channel->getChannelName(), ERR_NOTONCHANNEL_442());
		return (badModeInput(requester, _parsed.tokens[1]));
	}
	if (channel->checkIfOperator(requester) == false)
	{
		IrcUtil::sendNumeric(requester, "482", channel->getChannelName(), ERR_CHANOPRIVSNEEDED_482(channel->getChannelName()));
		std::cout << "\033[97m" << requester->getNickname()	<< "\033[91m tried to use mode for \033[97m"
			<< channel->getChannelName() << "\033[0m" << "\033[91m but didn't have permissions to do so\033[0m" << std::endl;
		return ;
	}
	if (_parsed.tokens.size() == 2)
	{
		_listModes(requester, channel);
		return ;
	}
	if (_parsed.tokens.size() == 4 && (_parsed.tokens[2] == "-o" || _parsed.tokens[2] == "+o"))
	{
		_handleMode_o(_parsed, requester, channel);
		newMode = 'o';
	}
	else if (_parsed.tokens.size() >= 3 && (_parsed.tokens[2] == "-l" || _parsed.tokens[2] == "+l"))
	{
		_handleMode_l(_parsed, requester, channel);
		newMode = 'l';
	}	
	else if (_parsed.tokens.size() >= 3 && (_parsed.tokens[2] == "-k" || _parsed.tokens[2] == "+k"))
	{
		_handleMode_k(_parsed, requester, channel);
		newMode = 'k';
	}	
	else if (_parsed.tokens.size() == 3 && (_parsed.tokens[2] == "-i" || _parsed.tokens[2] == "+i"))
	{
		_handleMode_i(_parsed, requester, channel);
		newMode = 'i';
	}	
	else if (_parsed.tokens.size() == 3 && (_parsed.tokens[2] == "-t" || _parsed.tokens[2] == "+t"))
	{
		_handleMode_t(_parsed, requester, channel);
		newMode = 't';
	}	
	else
		return (badModeInput(requester, channel->getChannelName()));
	channel->changeModes(newMode);
}
