#include "CommandExecutor.hpp"

// TODO: Do not allow users to have special characters like @ in thier
//	names, it makes it look like their channel operators

void CommandExecutor::_handleCap(Server &_server, t_parsed &_parsed)
{ // TODO: check if cheese.server is ok to have as the server name
	std::string message;
	std::string output;

	if (_parsed.tokens[1] == "LS")
	{
		message = ":" + _server.getServerName() + " CAP * LS :multi-prefix away-notify extended-join account-notify";
		output = message + "\r\n";
		IrcUtil::sendRaw(_server.getClientByFd(_parsed.client_fd), output);
	}
	else if (_parsed.tokens[1] == "REQ")
	{
		message = "CAP * ACK :multi-prefix away-notify extended-join account-notify";
		output = message + "\r\n";
		IrcUtil::sendRaw(_server.getClientByFd(_parsed.client_fd), output);
	}
	else if (_parsed.tokens[1] == "END")
	{
		message = ":" + _server.getServerName() + " 001 " + _server.getClientByFd(_parsed.client_fd)->getNickname() +
		          " :Welcome to " + _server.getServerName() + "!";
		output = message + "\r\n";
		IrcUtil::sendRaw(_server.getClientByFd(_parsed.client_fd), output);
	}
}