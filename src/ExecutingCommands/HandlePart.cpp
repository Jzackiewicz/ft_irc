#include "CommandExecutor.hpp"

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
	    channel_to_leave->getChannelName() + " " + parting_message + "\r\n");
	channel_to_leave->leaveChannel(parting_client);
	std::cout << "\033[97m" << parting_client->getNickname()
			<< "\033[92m has left the channel \033[97m" << channel_to_leave->getChannelName()
			<< "\033[92m successfully\033[0m" << std::endl;
	if (channel_to_leave->checkIfEmpty() == true) // TODO test whether the channel is deleted
	{
		std::cout << "\033[97m" << channel_to_leave->getChannelName()
			<< "\033[92m has been deleted as its last user (\033[97m" << parting_client->getNickname()
			<< "\033[92m) left the channel\033[0m" << std::endl;
		_server.removeChannel(channel_to_leave);
		channel_to_leave->~Channel(); // TODO check if this is alright, or whether we need to free anything.
	}
}
