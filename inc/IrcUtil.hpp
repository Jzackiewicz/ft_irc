/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   IrcUtil.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbozic <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/28 12:55:58 by dbozic            #+#    #+#             */
/*   Updated: 2025/09/28 12:55:59 by dbozic           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#include <string>
#include <iostream>
#include <sys/socket.h>
#include "Client.hpp"
#include "Channel.hpp"

class IrcUtil
{
public: //TODO make this object undeclarable
	IrcUtil();
	~IrcUtil();
	static void	sendWithDebug(Client *client, std::string output);
	static std::string formOutput(std::string server_name,
		Client *client, std::string numeric_reply_num,
		std::string target, std::string message);
};


