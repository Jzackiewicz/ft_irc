#include "CommandExecutor.hpp"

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
