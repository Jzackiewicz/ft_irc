#pragma once

#include "s_parsed.hpp"
#include <algorithm>
#include <string>
#include <vector>

class CommandParser
{
  private:
	std::vector<std::string> _stringTokenize(std::string s, std::string delimeter) const;
	void _findCmdName(s_parsed &parsed) const;

  public:
	CommandParser();
	CommandParser(const CommandParser &);
	CommandParser &operator=(const CommandParser &);
	~CommandParser();

	s_parsed parseInput(std::string cmd) const;
};
