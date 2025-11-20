#include "CommandExecutor.hpp"

// TODO: Have this handle conflicting / repeated nicknames and disallowed nickname characters.
void CommandExecutor::_handleNick(Server &_server, t_parsed &_parsed)
{
	Client *currentClient = _server.getClientByFd(_parsed.client_fd);

	if (_server.getClientByNickname(_parsed.tokens[1]))
	{
		std::cout << "\033[91mA user tried to join the server using the nickname \033[97m"
			<< _parsed.tokens[1] << "\033[91m but the nickname was already taken\033[0m" << std::endl;
		IrcUtil::sendRaw(currentClient, ":" + _server.getServerName() + " 433 * "
			+ _parsed.tokens[1] + " :Nickname is already in use\r\n");
		IrcUtil::sendRaw(currentClient, "ERROR :Closing Link: Nickname already in use on this server\r\n");
	}
	else
	{
		currentClient->setNickname(_parsed.tokens[1]);
		std::cout << "\033[93mSet user nickname at fd "
	          << "<\033[97m" << _parsed.client_fd << "\033[93m> as \"\033[97m" << _parsed.tokens[1]
	          << "\033[93m\"\033[0m" << std::endl;
	}
}
