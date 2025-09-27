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

void	Channel::joinChannel(Client *client, std::string server_name)
{
	std::string output;

	if (!getClientByName(client->getUsername()))
		this->_clients.push_back(client);
	//Send
	output = ":" + client->getNickname()
		+ "!" + client->getUsername()
		+ "@" + server_name + " JOIN :" + this->_name + "\r\n";
	
	// std::cout << "SENDING >>" << output << std::endl;
	std::cout << "\033[93mSending to fd " << "<\033[97m" << client->getSocketFd()
		<< "\033[93m>: " << output << "... \033[0m";
	send(client->getSocketFd(), output.c_str(), output.size(), 0);
	std::cout << "\033[92mSent!\033[0m" << std::endl;
	
	output = ":" + server_name + " ";
	if (this->_topic == "No topic is set")
	{
		output = output + "331 " //RPL_NOTOPIC
		+ client->getNickname() + " " + this->_name
		+ " :" + "No topic is set\r\n";
	}
	else
	{
		output = output + "332 " //RPL_TOPIC
		+ client->getNickname() + " " + this->_name
		+ " :<" + this->_name + ">\r\n";
	}
	std::cout << "\033[93mSending to fd " << "<\033[97m" << client->getSocketFd()
		<< "\033[93m>: " << output << "... \033[0m";
	send(client->getSocketFd(), output.c_str(), output.size(), 0);
	std::cout << "\033[92mSent!\033[0m" << std::endl;

	output = ":" + server_name + " 353 "; // RPL_NAMREPLY
	output = output + client->getNickname() + " = "
		+ this->_name + " :";
	for (size_t i = 0; i < this->_clients.size(); ++i)
    {
		if (i != 0)
			output = output + " ";
		output = output + this->_clients[i]->getNickname() + "\r\n";
    }
	std::cout << "\033[93mSending to fd " << "<\033[97m" << client->getSocketFd()
		<< "\033[93m>: " << output << "... \033[0m";
	send(client->getSocketFd(), output.c_str(), output.size(), 0);
	std::cout << "\033[92mSent!\033[0m" << std::endl;
	output = ":" + server_name + " 366 " // RPL_ENDOFNAMES
		+ client->getNickname() + " "
		+ this->_name + " :End of /NAMES list.\r\n";
	std::cout << "\033[93mSending to fd " << "<\033[97m" << client->getSocketFd()
		<< "\033[93m>: " << output << "... \033[0m";
	send(client->getSocketFd(), output.c_str(), output.size(), 0);
	std::cout << "\033[92mSent!\033[0m" << std::endl;
}

// void CommandExecutor::_handleCap(Server &_server, t_parsed &_parsed)
// { //TODO check if cheese.server is a valid server name (variable set in constructor)
// 	if (_parsed.tokens[1] == "LS")
// 	{
// 		std::string message = ":" + _server.getServerName() + " CAP * LS :";
// 		std::string output = message + "\r\n";
// 		std::cout << "\033[93mSending to fd " << "<\033[97m" << _parsed.client_fd << "\033[93m>: " << message << "\n... \033[0m";
// 		send(_parsed.client_fd, output.c_str(), output.size(), 0);
// 		std::cout << "\033[92mSent!\033[0m" << std::endl;
// 	}
// 	else if (_parsed.tokens[1] == "END")
// 	{
// 		std::string	message = ":cheese.server 001 " 
// 		+ _server.getClientByFd(_parsed.client_fd)->getNickname()
// 		+ " :Welcome to " + _server.getServerName() + "!";
// 		std::string	output = message + "\r\n";
// 		std::cout << "\033[93mSending to fd " << "<\033[97m" << _parsed.client_fd << "\033[93m>: " << message << "\n... \033[0m";
// 		send(_parsed.client_fd, output.c_str(), output.size(), 0);
// 		std::cout << "\033[92mSent! CAP Handshake Complete!\033[0m" << std::endl;
// 	}
// }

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
	for (size_t i = 0; i < this->_operators.size(); ++i)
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

