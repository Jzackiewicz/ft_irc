/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Channel.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbozic <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 18:58:41 by dbozic            #+#    #+#             */
/*   Updated: 2025/09/09 18:58:42 by dbozic           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#include <string>

class Channel
{
private:
	std::string channelName;
	// 	Channels names are strings (beginning with a '&' or '#' character) of
	//    length up to 200 characters.  Apart from the the requirement that the
	//    first character being either '&' or '#'; the only restriction on a
	//    channel name is that it may not contain any spaces (' '), a control G
	//    (^G or ASCII 7), or a comma (',' which is used as a list item
	//    separator by the protocol).
	// 	We will most probably only be doing & from what I understand.
	//list of all clients connected
	//list of all channel operators
	//
public:
	Channel(/* args */);
	~Channel();
};

Channel::Channel(/* args */)
{
}

Channel::~Channel()
{
}