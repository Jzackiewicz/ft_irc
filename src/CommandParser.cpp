#include "CommandParser.hpp"
#include "s_parsed.hpp"

std::map<const std::string, unsigned int> CommandParser::_initCommands()
{
	std::map<const std::string, unsigned int> commands;
	commands["CAP"] = t_parsed::CAP;
	commands["PASS"] = t_parsed::PASS;
	commands["NICK"] = t_parsed::NICK;
	commands["USER"] = t_parsed::USER;
	commands["JOIN"] = t_parsed::JOIN;
	commands["TOPIC"] = t_parsed::TOPIC;
	commands["INVITE"] = t_parsed::INVITE;
	commands["KICK"] = t_parsed::KICK;
	commands["MODE"] = t_parsed::MODE;
	commands["PRIVMSG"] = t_parsed::PRIVMSG;
	commands["PING"] = t_parsed::PING;
	commands["PART"] = t_parsed::PART;
	commands["WHO"] = t_parsed::WHO;
	commands["QUIT"] = t_parsed::QUIT;

	return (commands);
}

std::map<const std::string, unsigned int> CommandParser::_commands = _initCommands();

std::vector<std::string> CommandParser::_stringTokenize(std::string s, std::string delimeter)
{
	std::vector<std::string> tokens;
	std::string token;
	size_t pos = 0;

	while ((pos = s.find(delimeter)) != std::string::npos && pos != s.length() - 1)
	{
		if (s[0] == ':')
			break;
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

	if (_commands.count(cmdCall))
		parsed.command = static_cast<s_parsed::command_e>(_commands[cmdCall]);
	else
		parsed.command = s_parsed::NONE;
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
t_parsed CommandParser::parseInput(int client_fd, std::string cmd)
{
	t_parsed parsed;
	parsed.client_fd = client_fd;
	parsed.rawInput = cmd;
	parsed.tokens = std::vector<std::string>();
	parsed.command = s_parsed::NONE;

	if (cmd.empty())
		return (parsed);

	std::size_t firstNoSpace = cmd.find_first_not_of(" \t\v");
	std::size_t lastNoSpace = cmd.find_last_not_of(" \t\v");
	if (firstNoSpace != std::string::npos && lastNoSpace != std::string::npos)
		cmd = cmd.substr(firstNoSpace, lastNoSpace + 1);

	parsed.tokens = _stringTokenize(cmd, " ");

	_findCmdName(parsed);

	return (parsed);
}
