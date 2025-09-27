#pragma once

#include <string>
#include <vector>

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

		WHO = 11,
		QUIT = 12,
	};

	int client_fd;
	std::string rawInput;
	std::vector<std::string> tokens;
	s_parsed::command_e command;
} t_parsed;
