#include "../inc/Channel.hpp"

Channel::Channel(std::string name, std::string topic, Client *founder, std::string password)
    : _name(name), _topic(topic), _user_limit(0), _invite_only(false), _locked_topic(false), _password(password)
{
	if (name[0] != '&' && name[0] != '#')
	{
		IrcUtil::sendNumeric(founder, "476", this->_name, "Bad Channel Mask");
		throw(Channel::BadChannelMask());
	}
}

Channel::~Channel()
{
}

// TODO Make sure all the functions that can fail are protected from segfaulting.

Client *Channel::getClientByName(std::string name)
{
	for (size_t i = 0; i < this->_clients.size(); i++)
		if (this->_clients[i]->getNickname() == name)
			return (this->_clients[i]);
	return (NULL);
}

Client *Channel::getClientByIndex(size_t index)
{
	if (this->_clients.empty() || index >= _clients.size())
		return (NULL);
	return (this->_clients[index]);
}

size_t Channel::getUserCount()
{
	return (this->_clients.size());
}

std::string Channel::getChannelNickList()
{
	std::string names_list = "";

	for (size_t i = 0; i < this->_clients.size(); i++)
	{
		if (i != 0)
			names_list = names_list + " ";
		if (this->checkIfOperator(this->_clients[i]) == true)
			names_list = names_list + "@";
		names_list = names_list + this->_clients[i]->getNickname();
	}
	return (names_list);
}

std::string Channel::getChannelName(void) const
{
	return (this->_name);
}

std::string Channel::getTopic() const
{
	return (this->_topic);
}

std::string	Channel::getPassword(void) const
{
	return (this->_password);
}

bool Channel::getLockedTopic(void) const
{
	return (_locked_topic);
}

std::string Channel::getModes(void) const
{
	std::string positive_modes = "+";
	bool		pos_modes = false;
	std::string	negative_modes = "-";
	bool		neg_modes = false;
	std::string	modes = "";

	if (_invite_only == true)
	{
		pos_modes = true;
		positive_modes += "i";
	}
	else
	{
		neg_modes = true;
		negative_modes += "i";
	}
	if (_user_limit)
	{
		pos_modes = true;
		positive_modes += "l";
	}
	else
	{
		neg_modes = true;
		negative_modes += "l";
	}
	if (_locked_topic == true)
	{
		pos_modes = true;
		positive_modes += "t";
	}
	else
	{
		neg_modes = true;
		negative_modes += "t";
	}
	if (_password.empty())
	{
		neg_modes = true;
		negative_modes += "k";
	}
	else
	{
		pos_modes = true;
		positive_modes += "k";
	}
	if (pos_modes == true)
		modes += positive_modes;
	if (neg_modes == true)
		modes += negative_modes;
	std::cout << "MODES!! " << modes << std::endl;
	return (modes);
}

bool Channel::getInviteOnly(void) const
{
	return (_invite_only);
}

void Channel::inviteToChannel(Client *_target, Client *_requester)
{ // TODO not the best order to do things, I should send the messages after both for loops really.
	for (size_t i = 0; i < this->_clients.size(); i++)
		if (this->_clients[i] == _target)
			return (IrcUtil::sendNumeric(_requester, "443", _name,
				ERR_USERONCHANNEL_443(_target->getNickname(), _name)));
	IrcUtil::sendNumeric(_target, "341", _name, "You have been invited by "
						+ _requester->getNickname());
	IrcUtil::sendNumeric(_requester, "341", _name, "Invite Sent to "
						+ _target->getNickname());
	std::cout << "\033[97m" << _requester->getNickname()
		<< "\033[92m has successfully invited \033[97m"
		<< _target->getNickname() << "\033[0m" 
		<< "\033[92m to the channel \033[97m"
		<< _name << "\033[0m" << std::endl;
	for (size_t i = 0; i < this->_invited_clients.size(); i++)
		if (this->_invited_clients[i] == _target)
			return;
	_invited_clients.push_back(_target);
}

void Channel::joinChannel(Client *client, std::string password)
{
	if (this->getUserCount() == this->_user_limit && _user_limit != 0)
	{
		IrcUtil::sendNumeric(client, "471", this->_name, ERR_CHANNELISFULL_471());
		throw(Channel::ChannelFull());
	}
	if (password != this->_password && this->_password != "")
	{
			IrcUtil::sendNumeric(client, "475", this->_name, ERR_BADCHANNELKEY_475());
			throw(BadChannelPassword());
	}
	if (checkIfConnected(client) == false)
		this->_clients.push_back(client);
	else
		throw(AlreadyConnected());
	this->broadcastToAll(":" + client->getHostname() + " JOIN :" + this->_name + "\r\n");
	if (this->_topic == "No topic is set")
		IrcUtil::sendNumeric(client, "331", this->_name, "No topic is set");
	else
		IrcUtil::sendNumeric(client, "332", this->_name, this->_topic);
	IrcUtil::sendRaw(client, ":" + client->getServerName() + " 353 " + client->getNickname() + " = " + this->_name + " :" + this->getChannelNickList() + "\r\n");
	IrcUtil::sendNumeric(client, "366", this->_name, "End of /NAMES list.");
}

void Channel::leaveChannel(Client *client)
{
	for (size_t i = 0; i < this->_clients.size(); i++)
	{
		if (this->_clients[i]->getUsername() == client->getUsername())
		{
			this->_clients.erase(this->_clients.begin() + i);
			return ;
		}
	}
}

void Channel::trykick(Client *_target, Client *_requester)
{
	if (checkIfOperator(_requester) == false)
	{
		IrcUtil::sendNumeric(_requester, "482", this->_name, "You're not channel operator");
		throw(NoPermissions());
	}
	if (checkIfConnected(_target) == false || checkIfConnected(_requester) == false)
	{
		IrcUtil::sendNumeric(_requester, "441", this->_name, ERR_USERNOTINCHANNEL_441());
		throw(NotConnected());
	}
	leaveChannel(_target);
}

void Channel::setTopic(std::string new_topic)
{
	this->_topic = new_topic;
}

void Channel::enableInviteOnly()
{
	this->_invite_only = true;
}

void Channel::disableInviteOnly()
{
	this->_invite_only = false;
}

void Channel::changeInviteMode(char order, Client *requester, std::string client_cmd)
{
	if (order == '+' && _invite_only == false)
		this->enableInviteOnly();
	else if (order == '-' && _invite_only == true)
		this->disableInviteOnly();
	else
		return ;
	this->broadcastToAll(":" + requester->getHostname() + " " + client_cmd + "\r\n");
	std::cout << "\033[97m" << requester->getNickname() 
		<< "\033[92m set a new channel mode\033[0m" << std::endl;
	this->broadcastModes(requester, true);
}

void Channel::lockTopic()
{
	this->_locked_topic = true;
}

void Channel::unlockTopic()
{
	this->_locked_topic = false;
}

void Channel::changeTopicMode(char order, Client *requester, std::string client_cmd)
{
	if (order == '+' && _locked_topic == false)
		this->lockTopic();
	else if (order == '-' && _locked_topic == true)
		this->unlockTopic();
	else
		return ;
	this->broadcastToAll(":" + requester->getHostname() + " " + client_cmd + "\r\n");
	std::cout << "\033[97m" << requester->getNickname() 
		<< "\033[92m set a new channel mode\033[0m" << std::endl;
	this->broadcastModes(requester, true);
}

void Channel::makeOperator(Client *_target, Client *_requester)
{
	if (this->checkIfOperator(_target) == false)
	{
		if (!_requester)
		{
			_requester = _target;
			std::cout << "\033[97m" << _target->getNickname() << "\033[92m became operator by default for the channel \033[97m"
			<< this->_name << "\033[0m" << std::endl;
		}
		else
			std::cout << "\033[97m" << _requester->getNickname() << "\033[92m gave \033[97m" << _target->getNickname()
		          << "\033[92m operator rights for the channel \033[97m" << this->_name << "\033[0m" << std::endl;
		broadcastToAll(":" + _requester->getHostname() + " MODE " + this->_name + " +o " + _target->getNickname() + "\r\n");
		this->_operators.push_back(_target);
	}
	else
		std::cout << "\033[97m" << _requester->getNickname() << "\033[91m tried to give operator rights to \033[97m"
		    	<< _target->getNickname() << "\033[91m but \033[97m" << _target->getNickname()
		        	<< "\033[91m already had operator rights\033[0m" << std::endl;
}

void Channel::removeOperator(Client *_target, Client *_requester)
{
	if (this->checkIfOperator(_target) == true)
	{
		for (size_t i = 0; i < this->_operators.size(); i++)
			if (this->_operators[i]->getUsername() == _target->getUsername())
				this->_operators.erase(this->_operators.begin() + i);
		broadcastToAll(":" + _requester->getHostname() + " MODE " + this->_name + " -o " + _target->getNickname() + "\r\n");
		std::cout << "\033[97m" << _requester->getNickname() << "\033[92m removed operator rights for \033[97m" + _target->getNickname()
		          << +"\033[92m in \033[97m" + this->_name + "\033[0m" << std::endl;
	}
	else
		std::cout << "\033[97m" << _requester->getNickname() << "\033[91m tried remove operator rights for \033[97m"
		        << _target->getNickname() << "\033[91m but \033[97m" << _target->getNickname()
		        	<< "\033[91m already isn't an operator\033[0m" << std::endl;
}

void Channel::setUserLimit(size_t new_user_limit)
{
	this->_user_limit = new_user_limit;
}

void Channel::setPassword(std::string new_password)
{
	this->_password = new_password;
}

bool Channel::checkIfConnected(Client *client)
{
	for (size_t i = 0; i < this->_clients.size(); i++)
		if (this->_clients[i] == client)
			return (true);
	return (false);
}

bool Channel::checkIfInvited(Client *client)
{
	for (size_t i = 0; i < this->_invited_clients.size(); i++)
		if (this->_invited_clients[i] == client)
			return (true);
	return (false);
}

bool Channel::checkIfOperator(Client *client)
{
	for (size_t i = 0; i < this->_operators.size(); i++)
		if (this->_operators[i] == client)
			return (true);
	return (false);
}

bool Channel::checkIfEmpty(void)
{
	if (_clients.size() == 0)
		return (true);
	return (false);
}

void Channel::broadcastToAll(std::string raw)
{
	for (size_t i = 0; i < this->_clients.size(); i++)
		IrcUtil::sendRaw(_clients[i], raw);
}

void Channel::broadcastToOthers(Client *_sender, std::string raw)
{
	for (size_t i = 0; i < this->_clients.size(); i++)
		if (this->_clients[i] != _sender)
			IrcUtil::sendRaw(_clients[i], raw);
}

void Channel::broadcastModes(Client *requester, bool broadcast_to_all)
{
	std::string channelModes = this->getModes();

	if (channelModes.empty())
		return;
	if (broadcast_to_all == false)
		IrcUtil::sendRaw(requester, ":" + requester->getServerName() + " 324 "
			+ requester->getNickname() + " " + this->getChannelName() + " "
				+ channelModes + "\r\n");
	else
		this->broadcastToAll(":" + requester->getServerName() + " 324 "
			+ requester->getNickname() + " " + this->getChannelName() + " "
				+ channelModes + "\r\n");
}

const char *Channel::BadChannelMask::what() const throw()
{
	return ("Bad channel mask");
}

const char *Channel::ChannelFull::what() const throw()
{
	return ("Channel is full");
}

const char *Channel::ChannelPrivate::what() const throw()
{
	return ("Channel is private");
}

const char *Channel::AlreadyConnected::what() const throw()
{
	return ("User is already connected to the channel");
}

const char *Channel::BadChannelPassword::what() const throw()
{
	return ("User used an incorrect password");
}

const char *Channel::NoPermissions::what() const throw()
{
	return ("User did not enough permissions");
}

const char *Channel::NotConnected::what() const throw()
{
	return ("User is not connected to the channel");
}

const char *Channel::InviteOnly::what() const throw()
{
	return ("Channel is invite only");
}