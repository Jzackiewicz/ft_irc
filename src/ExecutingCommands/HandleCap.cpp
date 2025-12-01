#include "CommandExecutor.hpp"

void CommandExecutor::_handleCap(Server &_server, t_parsed &_parsed)
{
	std::string message;
	std::string output;
	Client		*client;

	client = _server.getClientByFd(_parsed.client_fd);
	if (_parsed.tokens[1] == "LS")
	{
		message = ":" + _server.getServerName() + " CAP * LS :multi-prefix away-notify extended-join account-notify";
		output = message + "\r\n";
		IrcUtil::sendRaw(client, output);
	}
	else if (_parsed.tokens[1] == "REQ")
	{
		message = "CAP * ACK :multi-prefix away-notify extended-join account-notify";
		output = message + "\r\n";
		IrcUtil::sendRaw(client, output);
	}
	else if (_parsed.tokens[1] == "END")
	{
		IrcUtil::sendRaw(client, ":" + _server.getServerName() + " 001 "
			+ client->getNickname() +
		    " :Welcome to C H E E S E!\r\n");
		IrcUtil::sendRaw(client, ":" + _server.getServerName() + " 002 "
			+ client->getNickname() +
		    " :Your host is " + _server.getServerName() + "\r\n");
		IrcUtil::sendRaw(client, ":" + _server.getServerName() + " 003 "
			+ client->getNickname() +
		    " :This server was created at some point\r\n");
	}
}