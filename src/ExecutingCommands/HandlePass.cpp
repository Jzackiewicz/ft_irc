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
			std::cout << "\033[91mClient at fd number <\033[97m" << client->getSocketFd() <<  "\033[91m> didn't enter a passowrd, or entered it incorrectly\033[0m" << std::endl;
			IrcUtil::sendNumeric(client, "461", "", ERR_NEEDMOREPARAMS_461("PASS"));
			IrcUtil::sendRaw(client, "ERROR :Closing Link: The password was either not entered, or entered incorrectly\r\n");
			// TODO disconnect the client here "void disconnectClientByPointer(Client *client_to_disconnect)"
			return;
		}
		if (pwd != _parsed.tokens[1])
		{
			std::cout << "\033[91mClient at fd number <\033[97m" << client->getSocketFd() <<  "\033[91m> used a bad password\033[0m" << std::endl;
			std::cerr << _parsed.tokens[1] << std::endl;
			IrcUtil::sendNumeric(client, "464", "", ERR_PASSWDMISMATCH_464());
			IrcUtil::sendRaw(client, "ERROR :Closing Link: Incorrect server password\r\n");
			// TODO disconnect the client here "void disconnectClientByPointer(Client *client_to_disconnect)"
			return;
		}
		client->authenticate();
	}
}
