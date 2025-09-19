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

void	Channel::joinChannel(Client *client)
{

}

void	Channel::leaveChannel(Client *client)
{

}

bool	Channel::checkIfOperator(Client *client)
{
	return (false);
}

void	Channel::kick(Client *client)
{

}

void	Channel::setTopic(std::string new_topic)
{

}

void	Channel::invite(Client *inviter, Client *to_be_invited)
{

}

void	Channel::enableInviteOnly()
{

}

void	Channel::disableInviteOnly()
{

}

void	Channel::lockTopic()
{

}

void	Channel::unlockTopic()
{

}

void	Channel::makeOperator(Client *client)
{

}

void	Channel::removeOperator(Client *client)
{

}

void	Channel::setUserLimit(int new_user_limit)
{

}

void	Channel::setPassword(std::string new_password)
{

}
