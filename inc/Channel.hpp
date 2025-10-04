/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Channel.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbozic <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 17:58:20 by dbozic            #+#    #+#             */
/*   Updated: 2025/09/19 17:58:21 by dbozic           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#include <string>
#include <vector>
#include <sys/socket.h>
#include <iostream>
#include "IrcUtil.hpp"
#include "Client.hpp"
#include <exception>

class Channel
{
	private:
		std::string				_name;
		std::string				_topic;
		std::vector<Client*>	_clients;
		std::vector<Client*>	_operators;
		int						_user_limit; // 0 = no limit
		bool					_invite_only;
		bool					_locked_topic;
		std::string				_password; // blank = no password

	public:
		Channel(std::string name, std::string topic, Client *founder, std::string server_name);
		~Channel(void);

		Client*		getClientByName(std::string name);
		Client*		getClientByIndex(size_t index);
		size_t		getUserCount();
		std::string getChannelNickList();
		void		joinChannel(Client *client, std::string server_name);
		void		leaveChannel(Client *client);
		bool		checkIfOperator(Client *client);
		void		kick(Client *client);
		void		setTopic(std::string new_topic);
		void		invite(Client *inviter, Client *to_be_invited);
		void		enableInviteOnly();
		void		disableInviteOnly();
		void		lockTopic();
		void		unlockTopic();
		void		makeOperator(Client *_target, Client *_requester, std::string _server_name);
		void		removeOperator(Client *_target, Client *_requester, std::string _server_name);
		void		setUserLimit(int new_user_limit);
		void		setPassword(std::string new_password);
		std::string	getChannelName(void);

		void		broadcastJoin(Client *_sender, std::string server_name);
		void 		broadcastPart(Client *_sender, std::string server_name, std::string message);

	class BadChannelMask : public std::exception
	{
		public:
			const char *what() const throw();
	};

	class ChannelFull : public std::exception
	{
		public:
			const char *what() const throw();
	};

	class ChannelPrivate : public std::exception
	{
		public:
			const char *what() const throw();
	};
};
