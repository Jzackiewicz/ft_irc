#include "CommandExecutor.hpp"

// all_of would be soo nice here, guess i'll have to stick to C like code
bool isAlnumString(const std::string &str)
{
	for (size_t i = 0; i < str.size(); i++)
		if (!isalnum(str[i]))
			return (false);
	return (true);
}

// If the function assigns a nick it returns true
bool AssignNickname(Server &_server, std::string &_nickname, Client *_client)
{
	if (_server.getClientByNickname(_nickname))
	{
		IrcUtil::sendRaw(_client, ":" + _server.getServerName() + " 433 * "
			+ _nickname + " :Nickname is already in use\r\n");
		std::cout << "\033[91mA user tried to set their nickname as \033[97m"
			<< _nickname << "\033[91m but it was already taken\033[0m" << std::endl;
		return (false);
	}
	else if (isAlnumString(_nickname) == false)
	{
		IrcUtil::sendRaw(_client, ":" + _server.getServerName() + " 432 * "
			+ _nickname + " :" + ERR_ERRONEUSNICKNAME_432() + "\r\n");
		return (false);
	}
	_client->setNickname(_nickname);
	std::cout << "\033[93mA user set their nickname as \033[97m"
		<< _nickname << "\033[0m" << std::endl;
	return (true);
}

void CommandExecutor::_handleNick(Server &_server, t_parsed &_parsed)
{
	Client *client = _server.getClientByFd(_parsed.client_fd);

	if (_parsed.tokens.size() != 2)
		return (IrcUtil::sendNumeric(client, "461", client->getNickname(), ERR_NEEDMOREPARAMS_461("NICK")));
	if (client->getNickname().empty() == true)
	{
		if (AssignNickname(_server, _parsed.tokens[1], client) == false)
			client->setNickname(_server.findUnregisteredNick());
	}
	else
	{
		std::string oldHostname = client->getHostname();
		if (AssignNickname(_server, _parsed.tokens[1], client) == true)
			_server.broadcastToAll(":" + oldHostname + " NICK :" + client->getNickname() + "\r\n");
	}
}
