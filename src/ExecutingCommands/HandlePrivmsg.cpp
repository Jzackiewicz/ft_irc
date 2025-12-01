#include "CommandExecutor.hpp"
#include <sstream>

std::string	getText(const std::vector<std::string> &tokens)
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

static bool isChannelName(const std::string &s)
{
	return !s.empty() && (s[0] == '#' || s[0] == '&');
}

std::set<std::string>	getUniqueRecipients(const std::string &recipients)
{
	std::set<std::string>	targets;
	std::istringstream		ss(recipients);
	std::string				item;

	if (recipients.empty())
		return targets;
	while (std::getline(ss, item, ','))
	{
		if (!item.empty())
			targets.insert(item);
	}
	return targets;
}

bool validateInput(Server &_server, t_parsed &_parsed, Client *&sender, std::string &text, std::set<std::string> &targets)
{
	sender = _server.getClientByFd(_parsed.client_fd);

	if (_parsed.tokens.size() < 2)
	{
		IrcUtil::sendNumeric(sender, "411", "", ERR_NORECIPIENT_411("PRIVMSG"));
		return false;
	}
	if (_parsed.tokens.size() < 3)
	{
		IrcUtil::sendNumeric(sender, "412", "", ERR_NOTEXTTOSEND_412());
		return false;
	}
	text = getText(_parsed.tokens);
	if (text.empty())
	{
		IrcUtil::sendNumeric(sender, "412", "", ERR_NOTEXTTOSEND_412());
		return false;
	}
	targets = getUniqueRecipients(_parsed.tokens[1]);
	if (targets.empty())
	{
		IrcUtil::sendNumeric(sender, "411", "", ERR_NORECIPIENT_411("PRIVMSG"));
		return false;
	}
	return true;
}

void sendToChannel(Server &_server, Client *sender, const std::string &target, const std::string &prefix, const std::string &text)
{
	Channel *channel = _server.getChannelByName(target);
	if (!channel)
	{
		IrcUtil::sendNumeric(sender, "403", target, ERR_NOSUCHCHANNEL_403());
		return;
	}
	if (channel->getClientByName(sender->getNickname()) == NULL)
	{
		IrcUtil::sendNumeric(sender, "404", target, ERR_CANNOTSENDTOCHAN_404(channel->getChannelName(), "You're not on that channel"));
		return;
	}
	channel->broadcastToOthers(sender, prefix + " PRIVMSG " + channel->getChannelName() + " :" + text + "\r\n");
}

void sendToUser(Server &_server, Client *sender, const std::string &target, const std::string &prefix, const std::string &text)
{
	Client *recipient = _server.getClientByNickname(target);
	if (!recipient)
	{
		IrcUtil::sendNumeric(sender, "401", target, ERR_NOSUCHNICK_401()); // TODO test this formatting
		return;
	}
	IrcUtil::sendRaw(recipient, prefix + " PRIVMSG " + recipient->getNickname() + " :" + text + "\r\n");
}


void CommandExecutor::_handlePrivmsg(Server &_server, t_parsed &_parsed)
{
	Client		*sender = NULL;
	std::string	text;
	std::set<std::string> targets;

	if (!validateInput(_server, _parsed, sender, text, targets))
		return;

	const std::string prefix = ":" + sender->getNickname()
						+ "!" + sender->getUsername()
						+ "@" + sender->getHostname(); //TODO CHECK
 
	for (std::set<std::string>::const_iterator it = targets.begin(); it != targets.end(); ++it)
	{
		const std::string &target = *it;
		if (isChannelName(target))
			sendToChannel(_server, sender, target, prefix, text);
		else
			sendToUser(_server, sender, target, prefix, text);
	}
}