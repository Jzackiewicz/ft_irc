#include "CommandParser.hpp"
#include "s_parsed.hpp"

std::vector<std::string> CommandParser::_stringTokenize(std::string s, std::string delimeter)
{
	std::vector<std::string> tokens;
	std::string token;
	size_t pos = 0;

	while ((pos = s.find(delimeter)) != std::string::npos && pos != s.length() - 1)
	{
		token = s.substr(0, pos);
		tokens.push_back(token);
		s.erase(0, pos + delimeter.length());
	}
	tokens.push_back(s);

	return (tokens);
}

void CommandParser::_findCmdName(s_parsed &parsed)
{
	std::string cmdCall = parsed.tokens[0];

	for (size_t i = 0; i < cmdCall.length(); i++)
		cmdCall[i] = std::toupper(cmdCall[i]);

	if ("CAP" == cmdCall)
		parsed.command = t_parsed::CAP;
	else if ("PASS" == cmdCall)
		parsed.command = t_parsed::PASS;
	else if ("NICK" == cmdCall)
		parsed.command = t_parsed::NICK;
	else if ("USER" == cmdCall)
		parsed.command = t_parsed::USER;
	else if ("JOIN" == cmdCall)
		parsed.command = t_parsed::JOIN;
	else if ("TOPIC" == cmdCall)
		parsed.command = t_parsed::TOPIC;
	else if ("INVITE" == cmdCall)
		parsed.command = t_parsed::INVITE;
	else if ("KICK" == cmdCall)
		parsed.command = t_parsed::KICK;
	else if ("MODE" == cmdCall)
		parsed.command = t_parsed::MODE;
	else if ("PRIVMSG" == cmdCall)
		parsed.command = t_parsed::PRIVMSG;
}

/**
 *
 * @brief Parse a raw input from user
 * @cmd input from user,
 *
 * @return A struct containing: raw input, a vector of command tokens and a command enum \
 * if no command return raw input, vector of tokens + NONE
 *
 **/
t_parsed CommandParser::parseInput(std::string cmd)
{
	t_parsed parsed;
	parsed.rawInput = cmd;
	parsed.tokens = std::vector<std::string>();
	parsed.command = s_parsed::NONE;

	if (cmd.empty())
		return (parsed);

	std::size_t firstNoSpace = cmd.find_first_not_of(" \t\v");
	if (firstNoSpace != std::string::npos)
		cmd = cmd.substr(firstNoSpace);

	parsed.tokens = _stringTokenize(cmd, " ");

	_findCmdName(parsed);

	return (parsed);
}
