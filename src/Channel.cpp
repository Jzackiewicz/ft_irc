/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Channel.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbozic <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 17:58:32 by dbozic            #+#    #+#             */
/*   Updated: 2025/09/19 17:58:32 by dbozic           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/Channel.hpp"

Channel::Channel(std::string name, std::string topic, Client *founder,
	std::string server_name) : _name(name), _topic(topic)
{
	if (name[0] != '&' && name[0] != '#')
	{
		std::string output;
		output = IrcUtil::formOutput(server_name, founder, "476", //ERR_BADCHANMASK
			this->_name, "Bad Channel Mask");
		IrcUtil::sendWithDebug(founder, output);
		throw (Channel::BadChannelMask());
	}
	this->_clients.push_back(founder);
}

Channel::~Channel()
{
}

//TODO make all these functions
//TODO have the functions that can fail return something to indicate failure

Client *Channel::getClientByName(std::string name)
{ //TODO this is redundant thanks to getClientByFd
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
	return(this->_clients.size());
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

void	Channel::joinChannel(Client *client, std::string server_name)
{
	std::string output;
	std::string names_list;

	if (!getClientByName(client->getUsername()))
		this->_clients.push_back(client);
	output = ":" + client->getHostname(server_name) + " JOIN :" + this->_name + "\r\n";
	IrcUtil::sendWithDebug(client, output);

	if (this->_topic == "No topic is set")
	{
		output = IrcUtil::formOutput(server_name, client, "331", //RPL_NOTOPIC
			this->_name, "No topic is set");
	}
	else
	{	//TODO test this live
		output = IrcUtil::formOutput(server_name, client, "332", // RPL_TOPIC
			this->_name, "<" + this->_topic + ">");
	}
	IrcUtil::sendWithDebug(client, output);

	names_list = this->getChannelNickList();
	output = ":" + server_name + " 353 " + client->getNickname() + " = "
		+ this->_name + " :" + names_list + "\r\n";
	IrcUtil::sendWithDebug(client, output);

	output = IrcUtil::formOutput(server_name, client, "366", // RPL_ENDOFNAMES
		this->_name, "End of /NAMES list.");
	IrcUtil::sendWithDebug(client, output);
}

void	Channel::leaveChannel(Client *client)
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

bool	Channel::checkIfOperator(Client *client)
{
	for (size_t i = 0; i < this->_operators.size(); i++)
	{
		if (this->_operators[i]->getUsername() == client->getUsername())
			return (true);
	}
	return (false);
}

void	Channel::kick(Client *client)
{
	this->leaveChannel(client);
}

void	Channel::setTopic(std::string new_topic)
{
	this->_topic = new_topic;
}

void	Channel::invite(Client *inviter, Client *to_be_invited)
{
	//TODO
}

void	Channel::enableInviteOnly()
{
	this->_invite_only = true;
}

void	Channel::disableInviteOnly()
{
	this->_invite_only = false;
}

void	Channel::lockTopic()
{
	this->_locked_topic = true;
}

void	Channel::unlockTopic()
{
	this->_locked_topic = false;
}

void	Channel::makeOperator(Client *_target, Client *_requester, std::string _server_name)
{
	if (this->checkIfOperator(_target) == false
		&& !_requester || this->checkIfOperator(_requester) == true)
	{
		std::string output;

		output = ":" + _target->getHostname(_server_name) + " MODE " + this->_name
			+ " +o " +_target->getNickname() + "\r\n";
		for (size_t i = 0; i < this->_clients.size(); i++)
			IrcUtil::sendWithDebug(_clients[i], output);
		this->_operators.push_back(_target);
		if (!_requester)
		{
			std::cout << "\033[97m" << _target->getNickname()
			<< "\033[92m became operator by default for the channel \033[97m"
			<< this->_name << "\033[0m" << std::endl;
			return ;
		}
		std::cout << "\033[97m" << _requester->getNickname()
		<< "\033[92m gave \033[97m" << _target->getNickname()
		<< "\033[92m operator rights for the channel \033[97m"
		<< this->_name << "\033[0m" << std::endl;
	}
	else if (this->checkIfOperator(_target) == true
		&&this->checkIfOperator(_requester) == true)
	{
		std::cout << "\033[97m" << _requester->getNickname()
		<< "\033[91m tried to give operator rights to \033[97m"
		<< _target->getNickname() << "\033[91m but \033[97m"
		<< _target->getNickname() 
		<< "\033[91m already had operator rights\033[0m" << std::endl;
	}
	else
	{
		std::cout << "\033[97m" << _requester->getNickname() 
		<< "\033[91m tried to make \033[97m" << _target->getNickname()
		<< "\033[91m an operator, but didn't have operator rights\033[0m"
		<< std::endl;
	}
}

void	Channel::removeOperator(Client *_target, Client *_requester, std::string _server_name)
{
	if (this->checkIfOperator(_target) == true
		&& this->checkIfOperator(_requester) == true)
	{
		std::string output;

		for (size_t i = 0; i < this->_operators.size(); i++)
		{
			if (this->_operators[i]->getUsername() == _target->getUsername())
			{
				this->_operators.erase(this->_operators.begin() + i);
			}
		}
		output = ":" + _target->getHostname(_server_name) + " MODE " + this->_name
			+ " -o " +_target->getNickname() + "\r\n";
		for (size_t i = 0; i < this->_clients.size(); i++)
			IrcUtil::sendWithDebug(_clients[i], output);

		std::cout << "\033[97m" << _target->getNickname()
		<< "\033[92m removed operator rights for \033[97m" + _target->getNickname()
		<< + "\033[92m in \033[97m" + this->_name + "\033[0m" << std::endl;
	}
	else if (this->checkIfOperator(_target) == false
		&& this->checkIfOperator(_requester) == true)
	{
		std::cout << "\033[97m" << _requester->getNickname() 
		<< "\033[91m tried remove operator rights for \033[97m"
		<< _target->getNickname()
		<< "\033[91m but \033[97m" << _target->getNickname()
		<< "\033[91m already isn't an operator\033[0m"
		<< std::endl;
	}
	else
	{
		std::cout << "\033[97m" << _requester->getNickname() 
		<< "\033[91m tried remove operator rights for \033[97m"
		<< _target->getNickname()
		<< "\033[91m but \033[97m" << _requester->getNickname()
		<< "\033[91m didn't have the operator rights to do so\033[0m"
		<< std::endl;
	}
}

void	Channel::setUserLimit(int new_user_limit)
{
	this->_user_limit = new_user_limit;
}

void	Channel::setPassword(std::string new_password)
{
	this->_password = new_password;
}

std::string	Channel::getChannelName(void)
{
	return (this->_name);
}

/* void Channel::broadcastToAll(Client *_sender, std::string message)
{

} */

void Channel::broadcastJoin(Client *_sender, std::string server_name)
{
	std::string output;

	output = ":" + _sender->getHostname(server_name)
		+ " JOIN :" + this->_name + "\r\n";
	for (size_t i = 0; i < this->_clients.size(); i++)
	{
		if (this->_clients[i] != _sender)
			IrcUtil::sendWithDebug(_clients[i], output);
	}
}

void Channel::broadcastPart(Client *_sender, std::string server_name, std::string message)
{
	std::string output;

	output = ":" + _sender->getHostname(server_name) + " PART " + this->_name
	+ " " + message + "\r\n";
	for (size_t i = 0; i < this->_clients.size(); i++)
		IrcUtil::sendWithDebug(_clients[i], output);
}

const char *Channel::BadChannelMask::what() const throw()
{
	return("Bad Channel Mask");
}

const char *Channel::ChannelFull::what() const throw()
{
	return("Channel is full");
}

const char *Channel::ChannelPrivate::what() const throw()
{
	return("Channel is private");
}
