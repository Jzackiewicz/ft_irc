#include "CommandExecutor.hpp"

static void badKickInput(Client *requester)
{
	std::cout << "\033[97m" << requester->getNickname() << "\033[91m used MODE incorrectly\033[0m" << std::endl;
}

void CommandExecutor::_handleKick(Server &_server, t_parsed &_parsed)
{
	Client		*requester;
	Client		*client_to_be_kicked;
	Channel		*channel;
	std::string	kick_message = "";

	requester = _server.getClientByFd(_parsed.client_fd);
	if (_parsed.tokens.size() < 3 || _parsed.tokens.size() > 4)
		return (badKickInput(requester));
	if (_parsed.tokens.size() == 4)
		kick_message = _parsed.tokens[3];
	channel = _server.getChannelByName(_parsed.tokens[1]);
	if (!channel)
	{
		IrcUtil::sendNumeric(requester, "403", _parsed.tokens[1], "No such channel");
		return (badKickInput(requester));
	}
	client_to_be_kicked = channel->getClientByName(_parsed.tokens[2]);
	if (!client_to_be_kicked)
	{
		IrcUtil::sendNumeric(requester, "441", channel->getChannelName(), ERR_USERNOTINCHANNEL_441());
		return (badKickInput(requester));
	}
	try
	{
		channel->trykick(client_to_be_kicked, requester);
		channel->broadcastToAll(":" + requester->getHostname() + " KICK "
			+ channel->getChannelName() + " " + client_to_be_kicked->getNickname() + " :" + kick_message + "\r\n");
		IrcUtil::sendRaw(client_to_be_kicked, ":" + requester->getHostname() + " KICK "
			+ channel->getChannelName() + " " + client_to_be_kicked->getNickname() + " :"
			+ kick_message + "\r\n");
		std::cout << "\033[97m" << requester->getNickname()
			<< "\033[92m has successfully kicked \033[97m"
			<< client_to_be_kicked->getNickname() << "\033[0m" << std::endl;
	}
	catch (std::exception &e)
	{
		std::cerr << "Exception: " << e.what() << std::endl;
		std::cout << "\033[97m" << requester->getNickname()
					<< "\033[91m failed to kick \033[97m"
					<< client_to_be_kicked->getNickname() << "\033[0m" << std::endl;
	}
}
