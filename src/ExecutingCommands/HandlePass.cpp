#include "CommandExecutor.hpp"

void CommandExecutor::_handlePass(Server &_server, t_parsed &_parsed)
{
	Client *client = _server.getClientByFd(_parsed.client_fd);
	if (true == client->isAuthenticated())
		IrcUtil::sendNumeric(client, "462", "", ERR_ALREADYREGISTERED_462());
	std::string pwd = _server.getPassword();
	if ("" == pwd)
		client->authenticate();
	else
	{
		if (_parsed.tokens.size() != 2)
		{
			IrcUtil::sendNumeric(client, "461", "", ERR_NEEDMOREPARAMS_461("PASS"));
			return;
		}
		if (pwd != _parsed.tokens[1])
		{
			std::cerr << _parsed.tokens[1] << std::endl;
			IrcUtil::sendNumeric(client, "464", "", ERR_PASSWDMISMATCH_464());
			return;
		}
		client->authenticate();
	}
}
