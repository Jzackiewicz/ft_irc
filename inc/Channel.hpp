#pragma once
#include "Client.hpp"
#include "IrcUtil.hpp"
#include "Numerics.hpp"
#include <exception>
#include <iostream>
#include <string>
#include <sys/socket.h>
#include <vector>

class Channel
{
  private:
	std::string _name;
	std::string _topic;
	std::vector<Client *> _clients;
	std::vector<Client *> _invited_clients;
	std::vector<Client *> _operators;
	size_t _user_limit; // 0 = no limit
	bool _invite_only;
	bool _locked_topic;
	std::string _password; // blank = no password

  public:
	Channel(std::string name, std::string topic, Client *founder, std::string password);
	~Channel(void);

	//	GETTERS
	Client		*getClientByName(std::string name);
	Client		*getClientByIndex(size_t index);
	size_t		getUserCount();
	std::string	getChannelNickList();
	std::string	getChannelName(void) const;
	std::string	getTopic(void) const;
	std::string	getPassword(void) const;
	bool		getLockedTopic(void) const;
	bool		getInviteOnly(void) const;
	std::string	getModes(void) const;

	//	CHANNEL OPERATIONS
	void		inviteToChannel(Client *_target, Client *_requester);
	void		joinChannel(Client *client, std::string password);
	void		leaveChannel(Client *client);
	void		trykick(Client *_target, Client *_requester);
	void		setTopic(std::string new_topic);
	void		enableInviteOnly();
	void		disableInviteOnly();
	void		changeInviteMode(char order, Client *requester, std::string client_cmd);
	void		lockTopic();
	void		unlockTopic();
	void		changeTopicMode(char order, Client *requester, std::string client_cmd);
	void		makeOperator(Client *_target, Client *_requester);
	void		removeOperator(Client *_target, Client *_requester);
	void		setUserLimit(size_t new_user_limit);
	void		setPassword(std::string new_password);
	
	//	CHECKERS
	bool		checkIfConnected(Client *client);
	bool		checkIfInvited(Client *client);
	bool		checkIfOperator(Client *client);
	bool		checkIfEmpty(void);

	//	SENDING UTILS
	void		broadcastToAll(std::string message);
	void		broadcastToOthers(Client *_sender, std::string message);
	void		broadcastModes(Client *requester, bool broadcast_to_all);

	//	EXCEPTIONS
	class BadChannelMask : public std::exception
	{
	  public:
		const char *what() const throw();
	};

	class ChannelFull : public std::exception
	{
	  public:
		const char *what() const throw();
	};

	class ChannelPrivate : public std::exception
	{
	  public:
		const char *what() const throw();
	};

	class AlreadyConnected : public std::exception
	{
	  public:
		const char *what() const throw();
	};

	class BadChannelPassword : public std::exception
	{
	  public:
		const char *what() const throw();
	};

	class NoPermissions : public std::exception
	{
	  public:
		const char *what() const throw();
	};

	class NotConnected : public std::exception
	{
	  public:
		const char *what() const throw();
	};

	class InviteOnly : public std::exception
	{
	  public:
		const char *what() const throw();
	};
};
