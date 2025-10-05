/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   IrcUtil.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbozic <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/28 12:55:32 by dbozic            #+#    #+#             */
/*   Updated: 2025/10/05 13:47:20 by mamichal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/IrcUtil.hpp"

void IrcUtil::sendWithDebug(Client *client, std::string output)
{
	std::cout << "\033[95mSending to fd " << "<\033[97m" << client->getSocketFd() << "\033[95m>:\033[93m" << output
	          << "... \033[0m";
	send(client->getSocketFd(), output.c_str(), output.size(), 0);
	std::cout << "\033[92mSent!\033[0m" << std::endl;
}

std::string IrcUtil::formOutput(std::string server_name, Client *client, std::string numeric_reply_num,
                                std::string target, std::string message)
{
	return (":" + server_name + " " + numeric_reply_num + " " + client->getNickname() + " " + target + " :" + message +
	        "\r\n");
}
