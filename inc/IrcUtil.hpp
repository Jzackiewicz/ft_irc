/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   IrcUtil.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbozic <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/28 12:55:58 by dbozic            #+#    #+#             */
/*   Updated: 2025/10/05 13:47:40 by mamichal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#include "Channel.hpp"
#include "Client.hpp"
#include <iostream>
#include <string>
#include <sys/socket.h>

class IrcUtil
{
  public:
	static void sendWithDebug(Client *client, std::string output);
	static std::string formOutput(std::string server_name, Client *client, std::string numeric_reply_num,
	                              std::string target, std::string message);
	void sendRaw(Client *client, std::string raw);
	void sendNumeric(Client *_client, std::string numeric_reply_num, std::string target, std::string message);

  private:
	IrcUtil();
	~IrcUtil();
};
