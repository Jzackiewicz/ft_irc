#include "CommandExecutor.hpp"

void CommandExecutor::_handleUser(Server &_server, t_parsed &_parsed)
{
	Client *currentClient = _server.getClientByFd(_parsed.client_fd);
	if ("" != currentClient->getUsername())
	{
		IrcUtil::sendNumeric(currentClient, "462", "", ERR_ALREADYREGISTERED_462());
		return;
	}

	currentClient->setUsername(_parsed.tokens[1]);

	std::cout << "\033[93mSet user username at fd "
	          << "<\033[97m" << _parsed.client_fd << "\033[93m> as \"\033[97m" << _parsed.tokens[1]
	          << "\033[93m\"\033[0m" << std::endl;

	currentClient->setRealname(_parsed.tokens[4]);

	std::cout << "\033[93mSet "
	          << "\033[97m" << currentClient->getUsername() << "\033[93m's real name as \"\033[97m" << _parsed.tokens[4]
	          << "\033[93m\"\033[0m" << std::endl;
}
