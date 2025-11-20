#include "CommandExecutor.hpp"

void CommandExecutor::_handleNick(Server &_server, t_parsed &_parsed)
{
	Client *currentClient = _server.getClientByFd(_parsed.client_fd);

	if (currentClient->getNickname().empty() && _server.getClientByNickname(_parsed.tokens[1]))
	{ // TODO check for empty nicknames and set them as unregistered
		std::cout << "\033[91mA user tried to join the server using the nickname \033[97m"
			<< _parsed.tokens[1] << "\033[91m but the nickname was already taken\033[0m" << std::endl;
		IrcUtil::sendRaw(currentClient, ":" + _server.getServerName() + " 433 * "
			+ _parsed.tokens[1] + " :Nickname is already in use\r\n");
		// IrcUtil::sendRaw(currentClient, "ERROR :Closing Link: Nickname already in use on this server\r\n"); // this will stop halloy from responding
		currentClient->setNickname(_server.findUnregisteredNick());
	}
	else if (!currentClient->getNickname().empty())
	{
		currentClient->setNickname(_parsed.tokens[1]);
		std::cout << "\033[93mSet user nickname at fd "
	          << "<\033[97m" << _parsed.client_fd << "\033[93m> as \033[97m" << _parsed.tokens[1]
	          << "\033[93m\"\033[0m" << std::endl;
	}
	else
	{
		std::cout << "\033[93mUpdated user nickname at fd "	<< "<\033[97m"
		<< _parsed.client_fd << "\033[93m> from \033[97m" << currentClient->getNickname() 
		<< "\033[93m to \033[97m" << _parsed.tokens[1] << "\033[93m\"\033[0m" << std::endl;
		currentClient->setNickname(_parsed.tokens[1]);
	}
}
