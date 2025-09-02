#include "CommandParser.hpp"

std::vector<std::string> CommandParser::_stringTokenize(std::string s, std::string delimeter) const
{
	std::vector<std::string> tokens;
	std::string token;
	size_t pos = 0;

	while ((pos = s.find(delimeter)) != std::string::npos)
	{
		token = s.substr(0, pos);
		tokens.push_back(token);
		s.erase(0, pos + delimeter.length());
	}
	tokens.push_back(s);

	return (tokens);
}

std::vector<std::string> CommandParser::parseInput(std::string cmd) const
{
	if (cmd.empty())
		return (std::vector<std::string>());

	std::size_t firstNoSpace = cmd.find_first_not_of(" \t\v");
	if (firstNoSpace != std::string::npos)
		cmd = cmd.substr(firstNoSpace);

	return (_stringTokenize(cmd, " "));
}
