#include "../inc/Channel.hpp"

Channel::Channel(std::string name, std::string topic, Client *founder, std::string password)
    : _name(name), _topic(topic), _user_limit(0), _invite_only(false), _locked_topic(false), _password(password), _modes("")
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
	{
		if (this->_clients[i]->getNickname() == name)
			return (this->_clients[i]);
	}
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
	std::string names_list;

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

void Channel::inviteToChannel(Client *_target, Client *_requester)
{ // TODO not the best order to do things, I should send the messages after both for loops really.
	for (size_t i = 0; i < this->_clients.size(); i++)
	{
		if (this->_clients[i] == _target)
			return (IrcUtil::sendNumeric(_requester, "443", _name,
				ERR_USERONCHANNEL_443(_target->getNickname(), _name)));
	}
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
	{
		if (this->_invited_clients[i] == _target)
			return;
	}
	_invited_clients.push_back(_target);
}

void Channel::joinChannel(Client *client, std::string password)
{
	std::string output;
	std::string names_list;

	if (this->getUserCount() == this->_user_limit && _user_limit != 0)
	{
		IrcUtil::sendNumeric(client, "471", this->_name, ERR_CHANNELISFULL_471());
		throw(Channel::ChannelFull());
	}
	if (password != this->_password)
	{
		if (this->_password != "")
		{
			IrcUtil::sendNumeric(client, "475", this->_name, ERR_BADCHANNELKEY_475());
			throw(BadChannelPassword());
		}
	}
	if (checkIfConnected(client) == false)
		this->_clients.push_back(client);
	else
		throw(AlreadyConnected());
	this->broadcastToAll(client, ":" + client->getHostname() + " JOIN :" + this->_name + "\r\n");
	if (this->_topic == "No topic is set")
		IrcUtil::sendNumeric(client, "331", this->_name, "No topic is set");
	else
		IrcUtil::sendNumeric(client, "332", this->_name, "<" + this->_topic + ">");

	names_list = this->getChannelNickList();
	output = ":" + client->getServerName() + " 353 " + client->getNickname() + " = " + this->_name + " :" + names_list +
	         "\r\n";
	IrcUtil::sendRaw(client, output);
	IrcUtil::sendNumeric(client, "366", this->_name, "End of /NAMES list.");
}

void Channel::leaveChannel(Client *client)
{
	for (size_t i = 0; i < this->_clients.size(); i++)
	{
		if (this->_clients[i]->getUsername() == client->getUsername())
		{
			this->_clients.erase(this->_clients.begin() + i);
			return;
		}
	}
}

bool Channel::checkIfConnected(Client *client)
{
	for (size_t i = 0; i < this->_clients.size(); i++)
	{
		if (this->_clients[i] == client)
			return (true);
	}
	return (false);
}

bool Channel::checkIfInvited(Client *client)
{
	for (size_t i = 0; i < this->_invited_clients.size(); i++)
	{
		if (this->_invited_clients[i] == client)
			return (true);
	}
	return (false);
}

bool Channel::checkIfOperator(Client *client)
{
	for (size_t i = 0; i < this->_operators.size(); i++)
	{
		if (this->_operators[i] == client)
			return (true);
	}
	return (false);
}

void Channel::kick(Client *_target, Client *_requester)
{
	if (checkIfOperator(_requester) == false)
	{ // TODO when sending errors, they end up in the main chat instead of channel chat. Check if that is OK.
		IrcUtil::sendNumeric(_requester, "482", this->_name, "You're not channel operator");
		throw(NoPermissions());
	}
	if (checkIfConnected(_target) == false ||
	    checkIfConnected(_requester) ==
	        false) // TODO check everywhere for whether the requester is connected. I'm sure we have a lot of gaps where
	               // users can do stuff in channels they aren't connected to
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

void Channel::invite(Client *_target, Client *_requester)
{
	// TODO:
}

void Channel::enableInviteOnly()
{
	this->_invite_only = true;
}

void Channel::disableInviteOnly()
{
	this->_invite_only = false;
}

void Channel::lockTopic()
{
	this->_locked_topic = true;
}

void Channel::unlockTopic()
{
	this->_locked_topic = false;
}

void Channel::makeOperator(Client *_target, Client *_requester)
{
	if (this->checkIfOperator(_target) == false && (!_requester || this->checkIfOperator(_requester) == true))
	{
		std::string output;

		output = ":" + _target->getHostname() + " MODE " + this->_name + " +o " + _target->getNickname() + "\r\n";
		for (size_t i = 0; i < this->_clients.size(); i++)
			IrcUtil::sendRaw(_clients[i], output);
		this->_operators.push_back(_target);
		if (!_requester)
		{
			std::cout << "\033[97m" << _target->getNickname()
			          << "\033[92m became operator by default for the channel \033[97m" << this->_name << "\033[0m"
			          << std::endl;
			return;
		}
		std::cout << "\033[97m" << _requester->getNickname() << "\033[92m gave \033[97m" << _target->getNickname()
		          << "\033[92m operator rights for the channel \033[97m" << this->_name << "\033[0m" << std::endl;
	}
	else if (this->checkIfOperator(_target) == true && this->checkIfOperator(_requester) == true)
	{
		std::cout << "\033[97m" << _requester->getNickname() << "\033[91m tried to give operator rights to \033[97m"
		          << _target->getNickname() << "\033[91m but \033[97m" << _target->getNickname()
		          << "\033[91m already had operator rights\033[0m" << std::endl;
	}
	else
	{
		std::cout << "\033[97m" << _requester->getNickname() << "\033[91m tried to make \033[97m"
		          << _target->getNickname() << "\033[91m an operator, but didn't have operator rights\033[0m"
		          << std::endl;
	}
}

void Channel::removeOperator(Client *_target, Client *_requester)
{
	if (this->checkIfOperator(_target) == true && this->checkIfOperator(_requester) == true)
	{
		std::string output;

		for (size_t i = 0; i < this->_operators.size(); i++)
		{
			if (this->_operators[i]->getUsername() == _target->getUsername())
			{
				this->_operators.erase(this->_operators.begin() + i);
			}
		}
		output = ":" + _target->getHostname() + " MODE " + this->_name + " -o " + _target->getNickname() + "\r\n";
		for (size_t i = 0; i < this->_clients.size(); i++)
			IrcUtil::sendRaw(_clients[i], output);

		std::cout << "\033[97m" << _target->getNickname()
		          << "\033[92m removed operator rights for \033[97m" + _target->getNickname()
		          << +"\033[92m in \033[97m" + this->_name + "\033[0m" << std::endl;
	}
	else if (this->checkIfOperator(_target) == false && this->checkIfOperator(_requester) == true)
	{
		std::cout << "\033[97m" << _requester->getNickname() << "\033[91m tried remove operator rights for \033[97m"
		          << _target->getNickname() << "\033[91m but \033[97m" << _target->getNickname()
		          << "\033[91m already isn't an operator\033[0m" << std::endl;
	}
	else
	{
		std::cout << "\033[97m" << _requester->getNickname() << "\033[91m tried remove operator rights for \033[97m"
		          << _target->getNickname() << "\033[91m but \033[97m" << _requester->getNickname()
		          << "\033[91m didn't have the operator rights to do so\033[0m" << std::endl;
	}
}

void Channel::setUserLimit(size_t new_user_limit)
{
	this->_user_limit = new_user_limit;
}

void Channel::setPassword(std::string new_password)
{
	this->_password = new_password;
}

void Channel::changeModes(char new_mode)
{
	if (this->_modes.find(new_mode) == std::string::npos)
		this->_modes += new_mode;
	else
	{
		size_t pos = this->_modes.find(new_mode);;
		this->_modes.erase(pos, 1);
	}
}

std::string Channel::getChannelName(void) const
{
	return (this->_name);
}

std::string Channel::getTopic() const
{
	return (this->_topic);
}

bool Channel::getLockedTopic(void) const
{
	return (_locked_topic);
}

std::string Channel::getModes(void) const // TODO _modes is empty when I use it to check for invite only
{ // I will be making a getinvitemode function while this doesn't work since I CBA to get this whole system working
	return (_modes);
}

bool Channel::getInviteOnly(void) const
{
	return (_invite_only);
}

void Channel::broadcastToAll(Client *_sender, std::string raw)
{
	for (size_t i = 0; i < this->_clients.size(); i++)
		IrcUtil::sendRaw(_clients[i], raw);
}

void Channel::broadcastToOthers(Client *_sender, std::string raw)
{
	for (size_t i = 0; i < this->_clients.size(); i++)
	{
		if (this->_clients[i] != _sender)
			IrcUtil::sendRaw(_clients[i], raw);
	}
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