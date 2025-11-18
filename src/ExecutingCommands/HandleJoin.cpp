#include "CommandExecutor.hpp"

void CommandExecutor::_handleJoin(Server &_server, t_parsed &_parsed)
{
	Client 		*client = _server.getClientByFd(_parsed.client_fd);
	Channel		*channel = _server.getChannelByName(_parsed.tokens[1]);
	std::string	channel_password = "";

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
			if (channel->getInviteOnly() == true && channel->checkIfInvited(client) == false)
			{
					IrcUtil::sendNumeric(client, "473", channel->getChannelName(), ERR_INVITEONLYCHAN_473());
					throw (Channel::InviteOnly());
			}
			channel->joinChannel(client, channel_password);
			std::cout << "\033[97m" << client->getNickname()
			          << "\033[92m joined an existing channel named \033[97m" << channel->getChannelName() << "\033[0m"
			          << std::endl;
			if (channel->checkIfOperator(client) == true)
				channel->broadcastToAll(client, ":" + _server.getServerName() + " MODE "
							+ channel->getChannelName() + " +o " + client->getNickname() + "\r\n");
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
}
