/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbozic <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 18:27:03 by dbozic            #+#    #+#             */
/*   Updated: 2025/08/13 18:27:03 by dbozic           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <iostream>
#include <string.h>

// some man that was hidden in a web address VVV

// nt status;struct addrinfo hints;struct addrinfo *servinfo; 
// will point to the resultsmemset(&hints, 0, sizeof hints); 
// make sure the struct is emptyhints.ai_family = AF_UNSPEC; 
// don't care IPv4 or IPv6hints.ai_socktype = SOCK_STREAM; 
// TCP stream socketshints.ai_flags = AI_PASSIVE; 
// fill in my IP for meif ((status = getaddrinfo(NULL, "3490", &hints, &servinfo)) != 0) {fprintf(stderr, "getaddrinfo error: %s\n", gai_strerror(status));exit(1);}
// servinfo now points to a linked list of 1 or more struct addrinfos// ... do everything until you don't need servinfo anymore ....freeaddrinfo(servinfo); 
// free the linked-list

int main(void) // Gregs Gregtacular GRIC
{
	addrinfo	*servinfo;
	addrinfo	addrhints;
	const char	*port = "6667";
	int			status;

	memset(&addrhints, 0, sizeof(addrhints));
	addrhints.ai_family = AF_UNSPEC;
	addrhints.ai_socktype = SOCK_STREAM; // SOCK_STREAM = TCP and SOCK_DGRAM = UDP
	addrhints.ai_flags = AI_PASSIVE; // Wildcard IP address
	addrhints.ai_protocol = 0; // any protocall
	addrhints.ai_canonname = NULL;
	addrhints.ai_addr = NULL;
	addrhints.ai_next = NULL;
	status = getaddrinfo(NULL, port, &addrhints, &servinfo);
	//getaddrinfo gives us potential IPs to listen on
	if (status != 0)
	{
		std::cerr << "ERROR: getaddrinfo(): " << gai_strerror(status) << std::endl;
		return (1);
	}

	int	socketfd;
	while (servinfo)
	{
		socketfd = socket(servinfo->ai_family,
						servinfo->ai_socktype,
						servinfo->ai_protocol);
		if (socketfd != -1)
		{
			if (bind(socketfd, servinfo->ai_addr, servinfo->ai_addrlen) == 0)
			{
				std::cout << "IRC successful bind" << std::endl;
				break; // successful bind
			}
		}
		servinfo = servinfo->ai_next;
	}
	if (!servinfo)
	{
		std::cerr << "ERROR: no available networks to bind to" << std::endl;
		return (2);
	}
	//socket -> make a door
	//bind -> reserve an IP to listen on
	
	sockaddr_in *clientaddr;
	socklen_t clientlen = sizeof(clientaddr);
	status = listen(socketfd, 5);
	if (status == -1) // backlog of 5 clients
	{
		std::cerr << "ERROR: listen(): " << gai_strerror(status) << std::endl;
		return (1);
	}

	while (1)
	{
		std::cout << "IRC_SERVER is now accepting clients" << std::endl;
		accept(socketfd, (sockaddr*)&clientaddr, &clientlen);
		std::cout << "IRC successfully accepted a new client" << std::endl;
	}
	//listen -> actually listen
	//accept -> allow a client to communicate


	//recv -> take from recieved buffer
	//send -> put to send out buffer

	freeaddrinfo(servinfo);
	std::cout << "IRC SERVER CLOSED" << std::endl;
	return (0);
}