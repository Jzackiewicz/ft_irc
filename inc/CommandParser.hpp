#pragma once

#include "s_parsed.hpp"
#include <algorithm>
#include <string>
#include <vector>

class CommandParser
{
  private:
	CommandParser();
	CommandParser(const CommandParser &);
	CommandParser &operator=(const CommandParser &);
	~CommandParser();

	static std::vector<std::string> _stringTokenize(std::string s, std::string delimeter);
	static void _findCmdName(s_parsed &parsed);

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
	static s_parsed parseInput(std::string cmd);
};
