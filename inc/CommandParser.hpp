#pragma once

#include <string>
#include <vector>

class CommandParser
{
  private:
	std::vector<std::string> _stringTokenize(std::string s, std::string delimeter) const;

  public:
	CommandParser();
	CommandParser(const CommandParser &);
	CommandParser &operator=(const CommandParser &);
	~CommandParser();

	std::vector<std::string> parseInput(std::string cmd) const;
};
