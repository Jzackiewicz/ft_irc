#include "CommandExecutor.hpp"
#include <sstream>

std::string	parsePrivmsgTokens(const std::vector<std::string> &tokens)
{
	std::string text;

	for (size_t i = 2; i < tokens.size(); i++)
	{
		text += tokens[i];
		if (i != tokens.size() - 1)
			text += " ";
	}
	if (!text.empty() && text[0] == ':')
		text = text.substr(1);
	return text;
}

void	printVector(const std::vector<std::string> &vec)
{
	for (std::vector<std::string>::const_iterator it = vec.begin(); it != vec.end(); ++it)
	{
		std::cout << *it << std::endl;
	}
}

std::vector<std::string>	getRecipients(const std::string &recipients)
{
	std::vector<std::string> targets;
	std::istringstream ss(recipients);
	std::string item;

	if (recipients.empty())
		return targets;
	while (std::getline(ss, item, ','))
	{
		if (!item.empty())
			targets.push_back(item);
	}
	return targets;
}

void CommandExecutor::_handlePrivmsg(Server &_server, t_parsed &_parsed)
{
	Client		*sender;
	std::string	text;
	
	sender = _server.getClientByFd(_parsed.client_fd);

	if (_parsed.tokens.size() < 2)
	{
		IrcUtil::sendNumeric(sender, "411", "PRIVMSG", "No recipient given (PRIVMSG)");
		return;
	}
	if (_parsed.tokens.size() < 3)
	{
		IrcUtil::sendNumeric(sender, "412", "", "No text to send");
		return;
	}
	text = parsePrivmsgTokens(_parsed.tokens);
	if (text.empty())
	{
		IrcUtil::sendNumeric(sender, "412", "", "No text to send");
		return;
	}
	std::vector<std::string> targets = getRecipients(_parsed.tokens[1]);
	printVector(targets);

}