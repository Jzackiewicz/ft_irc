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

Channel::Channel(std::string name, std::string topic, Client *founder)
	: _name(name), _topic(topic)
{
	this->_clients.push_back(founder);
	this->_operators.push_back(founder);
}

Channel::~Channel()
{
}

//TODO make all these functions
//TODO have the functions that can fail return something to indicate failure

Client *Channel::getClientByName(std::string name)
{
	for (size_t i = 0; i < this->_clients.size(); ++i)
    {
        if (this->_clients[i]->getUsername() == name)
			return (this->_clients[i]);
    }
    return (NULL);
}

void	Channel::joinChannel(Client *client)
{
	if (!getClientByName(client->getUsername()))
		this->_clients.push_back(client);
}

void	Channel::leaveChannel(Client *client)
{
	for (size_t i = 0; i < this->_clients.size(); ++i)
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
	//TODO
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

void	Channel::makeOperator(Client *client)
{
	if (this->checkIfOperator(client) == false)
		this->_operators.push_back(client);
}

void	Channel::removeOperator(Client *client)
{
	if (checkIfOperator(client) == true)
	{
		for (size_t i = 0; i < this->_operators.size(); ++i)
		{
			if (this->_operators[i]->getUsername() == client->getUsername())
			{
				this->_operators.erase(this->_operators.begin() + i);
				return ;
			}
		}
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

std::string	Channel::getName(void)
{
	return (this->_name);
}

