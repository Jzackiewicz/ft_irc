#pragma once
#include "Channel.hpp"
#include "Client.hpp"
#include <iostream>
#include <string>
#include <sys/socket.h>

class IrcUtil
{
  public:
	static void sendRaw(Client *client, std::string raw);
	static void sendNumeric(Client *_client, std::string numeric_reply_num, std::string target, std::string message);

  private:
	IrcUtil();
	~IrcUtil();
};
