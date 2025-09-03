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
	static s_parsed parseInput(std::string cmd);
};
