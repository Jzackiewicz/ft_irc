#include "CommandExecutor.hpp"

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
