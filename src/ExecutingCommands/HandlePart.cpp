#include "CommandExecutor.hpp"

void CommandExecutor::_handlePart(Server &_server, t_parsed &_parsed) //TODO manage what happens when everyone leaves a channel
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