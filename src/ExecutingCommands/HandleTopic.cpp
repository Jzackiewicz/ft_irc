#include "CommandExecutor.hpp"

static void sendTopicRPL(Channel *channel, std::string channel_name, Client *client)
{
	std::string topic = channel->getTopic();
	if (topic == "")
		return (IrcUtil::sendNumeric(client, "331", "", RPL_NOTOPIC_331(channel_name)));
	else
		return (IrcUtil::sendNumeric(client, "332", "", RPL_TOPIC_332(channel_name, topic)));
}

static std::string determineTopic(s_parsed _parsed)
{
	std::string new_topic;

	if (_parsed.tokens.size() == 3 && _parsed.tokens[2] == ":")
		new_topic = "";
	else
	{
		std::string::size_type start = _parsed.rawInput.find(_parsed.tokens[2]);
		if (':' == _parsed.rawInput[start])
			start++;
		new_topic = _parsed.rawInput.substr(start);
	}
	return (new_topic);
}

static void changeTopic(s_parsed _parsed, Channel *channel, Client *client)
{
	std::string new_topic = determineTopic(_parsed);
	bool isLocked = channel->getLockedTopic();

	if (channel->getTopic() == new_topic)
		return;
	if (isLocked && !channel->checkIfOperator(client))
	{
		IrcUtil::sendNumeric(client, "482", "", ERR_CHANOPRIVSNEEDED_482(channel->getChannelName()));
		return;
	}
	channel->setTopic(new_topic);
	channel->broadcastToAll(client, ":" + client->getHostname() + " TOPIC " + channel->getChannelName() + " :" +
	                                    new_topic + "\r\n");
}

void CommandExecutor::_handleTopic(Server &_server, t_parsed &_parsed)
{
	Client *client = _server.getClientByFd(_parsed.client_fd);

	if (1 == _parsed.tokens.size())
		return (IrcUtil::sendNumeric(client, "461", "", ERR_NEEDMOREPARAMS_461("TOPIC")));

	std::string channel_name = _parsed.tokens[1];
	Channel *channel = _server.getChannelByName(channel_name);

	if (NULL == channel)
		return (IrcUtil::sendNumeric(client, "403", "", ERR_NOSUCHCHANNEL_403(channel_name)));

	if (false == channel->checkIfConnected(client))
		return (IrcUtil::sendNumeric(client, "442", "", ERR_NOTONCHANNEL_442(channel_name)));

	if (2 == _parsed.tokens.size())
		sendTopicRPL(channel, channel_name, client);
	else
		changeTopic(_parsed, channel, client);
}
