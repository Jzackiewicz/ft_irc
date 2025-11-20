#include "CommandExecutor.hpp"

static void sendTopicRPL(Channel *channel, std::string channel_name, Client *client)
{
	std::string topic = channel->getTopic();
	if (topic == "")
		return (IrcUtil::sendNumeric(client, "331", channel_name, RPL_NOTOPIC_331()));
	else
		return (IrcUtil::sendNumeric(client, "332", channel_name, topic));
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
		IrcUtil::sendNumeric(client, "482", channel->getChannelName(), ERR_CHANOPRIVSNEEDED_482());
		return;
	}
	channel->setTopic(new_topic);
	channel->broadcastToAll(client, ":" + client->getHostname() + " TOPIC " + channel->getChannelName() + " :" +
	                                    new_topic + "\r\n");
	std::cout << "\033[97m" << client->getNickname()
		<< "\033[92m has successfully changed the topic for \033[97m"
		<< channel->getChannelName() << "\033[0m" 
		<< "\033[92m to  \033[97m"
		<< channel->getTopic() << "\033[0m" << std::endl;
}

void CommandExecutor::_handleTopic(Server &_server, t_parsed &_parsed)
{
	Client *client = _server.getClientByFd(_parsed.client_fd);

	if (1 == _parsed.tokens.size()) //this will never happen since halloy doesn't allow it
		return (IrcUtil::sendNumeric(client, "461", "", ERR_NEEDMOREPARAMS_461("TOPIC")));

	std::string channel_name = _parsed.tokens[1];
	Channel *channel = _server.getChannelByName(channel_name);

	if (NULL == channel) // TODO test
		return (IrcUtil::sendNumeric(client, "403", _parsed.tokens[1], ERR_NOSUCHCHANNEL_403()));

	if (false == channel->checkIfConnected(client)) // TODO why shouldn't a client check the topic if they aren't connected
		return (IrcUtil::sendNumeric(client, "442", channel->getChannelName(), ERR_NOTONCHANNEL_442()));

	if (2 == _parsed.tokens.size())
		sendTopicRPL(channel, channel_name, client);
	else
		changeTopic(_parsed, channel, client);
}
