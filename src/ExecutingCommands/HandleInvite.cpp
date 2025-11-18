#include "CommandExecutor.hpp"

void badInvite(Client *client)
{
	
}

void CommandExecutor::_handleInvite(Server &_server, t_parsed &_parsed)
{
	Client 		*_requester = _server.getClientByFd(_parsed.client_fd);

	std::cout << "\033[93mUser " << "\033[97m" << _requester->getUsername()
		<< "\033[93m used INVITE\033[0m" << std::endl;
	if (_parsed.tokens.size() != 3)
		return (IrcUtil::sendNumeric(_requester, "461", _requester->getNickname(), ERR_NEEDMOREPARAMS_461("INVITE")));
	Channel		*channel = _server.getChannelByName(_parsed.tokens[1]);
	if (!channel)
		return (IrcUtil::sendNumeric(_requester, "403", _parsed.tokens[1], ERR_NOSUCHCHANNEL_403()));
	Client		*_target = _server.getClientByNickname(_parsed.tokens[2]);
	if (!_target)
		return (IrcUtil::sendNumeric(_requester, "401", _parsed.tokens[1], ERR_NOSUCHNICK_401(_parsed.tokens[2])));
	channel->inviteToChannel(_target, _requester);
}
/* 
void CommandExecutor::_handleJoin(Server &_server, t_parsed &_parsed)
{
	std::cout << "\033[93mUser " << "\033[97m" << client->getUsername()
		<< "\033[93m used JOIN\033[0m" << std::endl;
	if (_parsed.tokens.size() < 2)
	{
		IrcUtil::sendRaw(client, ":" + client->getServerName() + " 461 " + client->getNickname() 
		+ " JOIN :Not enough parameters");
		return ;
	}
	if (_parsed.tokens.size() == 3)
		channel_password = _parsed.tokens[2];
	if (channel)
	{
		try
		{
			if (channel->getInviteOnly() == true)
			{
				IrcUtil::sendNumeric(client, "473", channel->getChannelName(), ERR_INVITEONLYCHAN_473());
				throw (Channel::InviteOnly());
			}
			channel->joinChannel(client, channel_password);
			std::cout << "\033[97m" << client->getNickname()
			          << "\033[92m joined an existing channel named \033[97m" << channel->getChannelName() << "\033[0m"
			          << std::endl;
		}
		catch (std::exception &e)
		{
			std::cerr << "Exception: " << e.what() << std::endl;
			std::cout << "\033[97m" << client->getNickname()
			          << "\033[91m tried to join a new channel but couldn't\033[0m" << std::endl;
		}
	}
	else
	{
		try
		{
			channel = new Channel(_parsed.tokens[1], "No topic is set", client, channel_password);
			_server.addChannel(channel);
			channel->joinChannel(client, channel_password);
			std::cout << "\033[97m" << client->getNickname() << "\033[92m created a new channel named \033[97m"
			          << channel->getChannelName() << "\033[0m" << std::endl;
			channel->makeOperator(client, NULL);
		}
		catch (std::exception &e)
		{
			std::cerr << "Exception: " << e.what() << std::endl;
			std::cout << "\033[97m" << client->getNickname()
			          << "\033[91m tried to create a new channel but couldn't\033[0m" << std::endl;
		}
	}
} */