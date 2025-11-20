#include "CommandExecutor.hpp"

void badInvite(Client *client)
{
	
}

void CommandExecutor::_handleInvite(Server &_server, t_parsed &_parsed)
{
	Client 		*_requester = _server.getClientByFd(_parsed.client_fd);

	std::cout << "\033[93mUser " << "\033[97m" << _requester->getUsername()
		<< "\033[93m used INVITE\033[0m" << std::endl;
	if (_parsed.tokens.size() != 3)
		return (IrcUtil::sendNumeric(_requester, "461", _requester->getNickname(), ERR_NEEDMOREPARAMS_461("INVITE")));
	Channel		*channel = _server.getChannelByName(_parsed.tokens[1]);
	if (!channel)
		return (IrcUtil::sendNumeric(_requester, "403", _parsed.tokens[1], ERR_NOSUCHCHANNEL_403()));
	if (channel->checkIfOperator(_requester) == false)
		return (IrcUtil::sendNumeric(_requester, "482", _parsed.tokens[1], ERR_CHANOPRIVSNEEDED_482()));
	Client		*_target = _server.getClientByNickname(_parsed.tokens[2]);
	if (!_target)
		return (IrcUtil::sendNumeric(_requester, "401", _parsed.tokens[1], ERR_NOSUCHNICK_401()));  // TODO test this formatting
	channel->inviteToChannel(_target, _requester);
}
