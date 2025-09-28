#pragma once

#include <string>
#include <vector>
//TODO URGENT add parsing for PING, PART, WHO, and QUIT commands

typedef struct s_parsed
{
	enum command_e
	{
		NONE = 0,

		CAP = 1,
		PASS = 2,
		NICK = 3,
		USER = 4,

		JOIN = 5,
		TOPIC = 6,
		INVITE = 7,
		KICK = 8,

		MODE = 9,

		PRIVMSG = 10,

		PING = 11,
		PART = 12,
		WHO = 13,
		QUIT = 14,
	};

	int client_fd;
	std::string rawInput;
	std::vector<std::string> tokens;
	s_parsed::command_e command;
} t_parsed;
