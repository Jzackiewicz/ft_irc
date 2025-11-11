#include "CommandExecutor.hpp"

static void sendTopicRPL(Channel *channel, std::string channel_name, Client *client)
{
	std::string topic = channel->getTopic();
	if (topic == "")
		return (IrcUtil::sendNumeric(client, "331", "", RPL_NOTOPIC_331(channel_name)));
	else
		return (IrcUtil::sendNumeric(client, "332", "", RPL_TOPIC_332(channel_name, topic)));
}

static void changeTopic(s_parsed _parsed, Channel *channel, Client *client)
{
	std::string new_topic;
	bool isLocked = channel->getLockedTopic();

	if (_parsed.tokens.size() >= 3)
		// TODO: if there are 3 tokens (with : being the third concatanate all
		// the remeining tokens to make the topic longer than 1 word [and remove
		// the : from the topic itself])
		// EXAMPLE:
		//   TOPIC #test :New topic          ; Setting the topic on "#test" to
		//                                 "New topic".
		//
		// TOPIC #test :                   ; Clearing the topic on "#test"
		//
		// TOPIC #test                     ; Checking the topic for "#test"
		//
		new_topic = _parsed.tokens[2];
	else
		new_topic = "";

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
