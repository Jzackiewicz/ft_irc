#include "CommandExecutor.hpp"

void CommandExecutor::_handlePing(Server &_server, t_parsed &_parsed)
{
	std::string output;

	if (_parsed.tokens[1].empty())
	{
		IrcUtil::sendNumeric(_server.getClientByFd(_parsed.client_fd), "461", "", ERR_NEEDMOREPARAMS_461("PING"));
		return;
	}
	output = "PONG :" + _parsed.tokens[1] + "\r\n";
	IrcUtil::sendRaw(_server.getClientByFd(_parsed.client_fd), output);
}
