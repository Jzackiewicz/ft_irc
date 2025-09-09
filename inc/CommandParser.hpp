#pragma once

#include "s_parsed.hpp"
#include <algorithm>
#include <map>
#include <string>
#include <vector>

class CommandParser
{
  private:
	static std::map<const std::string, unsigned int> _commands;

	CommandParser();
	CommandParser(const CommandParser &);
	CommandParser &operator=(const CommandParser &);
	~CommandParser();

	static std::vector<std::string> _stringTokenize(std::string s, std::string delimeter);
	static void _findCmdName(s_parsed &parsed);
	static std::map<const std::string, unsigned int> _initCommands();

  public:
	/**
	 *
	 * @brief Parse a raw input from user
	 * @cmd input from user,
	 *
	 * @return A struct containing: raw input, a vector of command tokens and a command enum \
	 * if no command return raw input, vector of tokens + NONE
	 *
	 **/
	static s_parsed parseInput(int client_fd, std::string cmd);
};
