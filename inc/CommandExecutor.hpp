#pragma once

#include "Numerics.hpp"
#include "Server.hpp"
#include "s_parsed.hpp"
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include <set>

class CommandExecutor
{
  private:
	CommandExecutor();
	CommandExecutor(const CommandExecutor &);
	CommandExecutor &operator=(const CommandExecutor &);
	~CommandExecutor();

	static void _handleCap(Server &_server, t_parsed &_parsed);
	static void _handlePass(Server &_server, t_parsed &_parsed);
	static void _handleNick(Server &_server, t_parsed &_parsed);
	static void _handleUser(Server &_server, t_parsed &_parsed);
	static void _handleJoin(Server &_server, t_parsed &_parsed);
	static void _handleTopic(Server &_server, t_parsed &_parsed);
	static void _handleInvite(Server &_server, t_parsed &_parsed);
	static void _handleKick(Server &_server, t_parsed &_parsed);
	static void _handleMode(Server &_server, t_parsed &_parsed);
	static void _handlePrivmsg(Server &_server, t_parsed &_parsed);
	static void _handlePing(Server &_server, t_parsed &_parsed);
	static void _handlePart(Server &_server, t_parsed &_parsed);
	static void _handleWho(Server &_server, t_parsed &_parsed);
	static void _handleQuit(Server &_server, t_parsed &_parsed);
	static void _errorNonExistent(Server &_server, t_parsed &_parsed);

  public:
	static bool executeCommand(Server &_server, t_parsed &parsed);
};
