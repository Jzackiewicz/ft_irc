#include "../inc/IrcUtil.hpp"

void IrcUtil::sendNumeric(Client *_client, std::string numeric_reply_num, std::string target, std::string message)
{
	std::string output;
	std::string nick;

	if (numeric_reply_num == "464")
		nick = "*";
	else
		nick = _client->getNickname();
	output = ":" + _client->getServerName() + " " + numeric_reply_num + " " + nick + " " + target +
	    " :" + message + "\r\n";
	std::cout << "\033[95mSending to fd " << "<\033[97m" << _client->getSocketFd() << "\033[95m>:\033[93m" << output
	     << "... \033[0m";
	send(_client->getSocketFd(), output.c_str(), output.size(), 0);
	std::cout << "\033[92mSent!\033[0m" << std::endl;
}

void IrcUtil::sendRaw(Client *client, std::string raw)
{
	std::cout << "\033[95mSending to fd " << "<\033[97m" << client->getSocketFd() << "\033[95m>:\033[93m" << raw
	    << "... \033[0m";
	send(client->getSocketFd(), raw.c_str(), raw.size(), 0);
	std::cout << "\033[92mSent!\033[0m" << std::endl;
}
