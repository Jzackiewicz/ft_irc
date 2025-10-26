#include "CommandExecutor.hpp"

// TODO: Have this handle conflicting / repeated nicknames and disallowed nickname characters.
void CommandExecutor::_handleNick(Server &_server, t_parsed &_parsed)
{
	Client *currentClient = _server.getClientByFd(_parsed.client_fd);

	currentClient->setNickname(_parsed.tokens[1]);

	std::cout << "\033[93mSet user nickname at fd "
	          << "<\033[97m" << _parsed.client_fd << "\033[93m> as \"\033[97m" << _parsed.tokens[1]
	          << "\033[93m\"\033[0m" << std::endl;
}