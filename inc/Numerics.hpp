// numeric_replies.hpp
#pragma once
#include <string>

// — Known numeric replies (suffix only, no leading ':') —

// 001-005
#define RPL_WELCOME_001(nick, user, host)                                      \
  ("Welcome to the Internet Relay Network " + std::string(nick) + "!" +        \
   std::string(user) + "@" + std::string(host))

#define RPL_YOURHOST_002(servername, version)                                  \
  ("Your host is " + std::string(servername) + ", running version " +          \
   std::string(version))

#define RPL_CREATED_003(date) ("This server was created " + std::string(date))

#define RPL_MYINFO_004(server_name, version, usermodes, chanmodes,             \
                       chanmodes_param)                                        \
  (std::string(server_name) + " " + std::string(version) + " " +               \
   std::string(usermodes) + " " + std::string(chanmodes) +                     \
   (std::string(chanmodes_param).empty()                                       \
        ? ""                                                                   \
        : (" " + std::string(chanmodes_param))))

#define RPL_ISUPPORT_005(tokens)                                               \
  (std::string(tokens) + " :are supported by this server")

// 010
#define RPL_BOUNCE_010(servername, port)                                       \
  ("Try server " + std::string(servername) + ", port " + std::to_string(port))

// 200-215 (trace / stats)
#define RPL_TRACELINK_200(version, dest, next, proto_info)                     \
  ("Link " + std::string(version) + " " + std::string(dest) + " " +            \
   std::string(next) +                                                         \
   (std::string(proto_info).empty() ? "" : (" " + std::string(proto_info))))

#define RPL_TRACECONNECTING_201(cls, server)                                   \
  ("Try. " + std::string(cls) + " " + std::string(server))

#define RPL_TRACEHANDSHAKE_202(cls, server)                                    \
  ("H.S. " + std::string(cls) + " " + std::string(server))

#define RPL_TRACEUNKNOWN_203(cls, addr)                                        \
  ("???? " + std::string(cls) +                                                \
   (std::string(addr).empty() ? "" : (" " + std::string(addr))))

#define RPL_TRACEOPERATOR_204(cls, nick)                                       \
  ("Oper " + std::string(cls) + " " + std::string(nick))

#define RPL_TRACEUSER_205(cls, nick)                                           \
  ("User " + std::string(cls) + " " + std::string(nick))

#define RPL_TRACESERVER_206(cls, server_info)                                  \
  ("Serv " + std::string(cls) + " " + std::string(server_info))

#define RPL_TRACESERVICE_207(cls, name, type, active_type)                     \
  ("Service " + std::string(cls) + " " + std::string(name) + " " +             \
   std::string(type) + " " + std::string(active_type))

#define RPL_TRACENEWTYPE_208(newtype, client_name)                             \
  (std::string(newtype) + " 0 " + std::string(client_name))

#define RPL_TRACECLASS_209(cls, count)                                         \
  ("Class " + std::string(cls) + " " + std::to_string(count))

#define RPL_TRACERECONNECT_210() ("Reconnecting")

#define RPL_STATS_210(stats) (std::string(stats))

#define RPL_STATSLINKINFO_211(linkname, sendq, sent_msgs, sent_bytes,          \
                              recvd_msgs, recvd_bytes, time_open)              \
  (std::string(linkname) + " " + std::to_string(sendq) + " " +                 \
   std::to_string(sent_msgs) + " " + std::to_string(sent_bytes) + " " +        \
   std::to_string(recvd_msgs) + " " + std::to_string(recvd_bytes) + " " +      \
   std::to_string(time_open))

#define RPL_STATSCOMMANDS_212(command, count, byte_count, remote_count)        \
  (std::string(command) + " " + std::to_string(count) +                        \
   ((byte_count < 0) ? ""                                                      \
                     : (" " + std::to_string(byte_count) + " " +               \
                        std::to_string(remote_count))))

#define RPL_STATSCLINE_213(host, name, port, cls)                              \
  ("C " + std::string(host) + " * " + std::string(name) + " " +                \
   std::to_string(port) + " " + std::string(cls))

#define RPL_STATSNLINE_214(host, name, port, cls)                              \
  ("N " + std::string(host) + " * " + std::string(name) + " " +                \
   std::to_string(port) + " " + std::string(cls))

#define RPL_STATSILINE_215(host1, host2, port, cls)                            \
  ("I " + std::string(host1) + " * " + std::string(host2) + " " +              \
   std::to_string(port) + " " + std::string(cls))

// 251-266 (lusers / admin)
#define RPL_LUSERCLIENT_251(count, max)                                        \
  ("There are " + std::to_string(count) + " users and max " +                  \
   std::to_string(max))

#define RPL_LUSEROP_252(ops) (std::to_string(ops) + " :operator(s) online")

#define RPL_LUSERUNKNOWN_253(unknown)                                          \
  (std::to_string(unknown) + " :unknown connection(s)")

#define RPL_LUSERCHANNELS_254(channels)                                        \
  (std::to_string(channels) + " :channels formed")

#define RPL_LUSERME_255(clients, servers)                                      \
  ("I have " + std::to_string(clients) + " clients and " +                     \
   std::to_string(servers) + " servers")

#define RPL_ADMINME_256(server) (std::string(server))

#define RPL_ADMINLOC1_257(info) (std::string(info))

#define RPL_ADMINLOC2_258(info) (std::string(info))

#define RPL_ADMINEMAIL_259(email) (std::string(email))

#define RPL_WHOISCERTFP_276(nick, fingerprint)                                 \
  (std::string(nick) + " has client certificate fingerprint " +                \
   std::string(fingerprint))

// 300-399 (whois, list, topic, version)
#define RPL_NONE_300() ("No entries")

#define RPL_AWAY_301(nick, awaymsg)                                            \
  (std::string(nick) + " " + std::string(awaymsg))

#define RPL_USERHOST_302(replies) (std::string(replies))

#define RPL_UNAWAY_305(nick)                                                   \
  (std::string(nick) + " You are no longer marked away")

#define RPL_NOWAWAY_306(nick) (std::string(nick) + " You have been marked away")

#define RPL_WHOISREGNICK_307(nick) (std::string(nick) + " is a registered nick")

#define RPL_WHOISUSER_311(nick, user, host, realname)                          \
  (std::string(nick) + " " + std::string(user) + " " + std::string(host) +     \
   " * " + std::string(realname))

#define RPL_WHOISSERVER_312(nick, server, info)                                \
  (std::string(nick) + " " + std::string(server) + " " + std::string(info))

#define RPL_WHOISOPERATOR_313(nick) (std::string(nick) + " :is an IRC operator")

#define RPL_WHOWASUSER_314(nick, user, host, realname)                         \
  (std::string(nick) + " " + std::string(user) + " " + std::string(host) +     \
   " * " + std::string(realname))

#define RPL_ENDOFWHO_315() ("End of WHO list")

#define RPL_WHOISIDLE_317(nick, idle, signon)                                  \
  (std::string(nick) + " " + std::to_string(idle) + " " +                      \
   std::to_string(signon))

#define RPL_ENDOFWHOIS_318(nick) (std::string(nick) + " End of WHOIS")

#define RPL_WHOISCHANNELS_319(nick, channels)                                  \
  (std::string(nick) + " " + std::string(channels))

#define RPL_WHOISSPECIAL_320(nick, flags)                                      \
  (std::string(nick) + " " + std::string(flags))

#define RPL_LISTSTART_321() ("Channel :Users Name")

#define RPL_LIST_322(channel, users, topic)                                    \
  (std::string(channel) + " " + std::to_string(users) + " " +                  \
   std::string(topic))

#define RPL_LISTEND_323() ("End of LIST")

#define RPL_CHANNELMODEIS_324(channel, modes, params)                          \
  (std::string(channel) + " " + std::string(modes) +                           \
   (std::string(params).empty() ? "" : (" " + std::string(params))))

#define RPL_CREATIONTIME_329(channel, ts)                                      \
  (std::string(channel) + " " + std::to_string(ts))

#define RPL_WHOISACCOUNT_330(nick, account)                                    \
  (std::string(nick) + " is logged in as " + std::string(account))

#define RPL_NOTOPIC_331(channel) (std::string(channel) + " No topic is set")

#define RPL_TOPIC_332(channel, topic)                                          \
  (std::string(channel) + " " + std::string(topic))

#define RPL_TOPICWHOTIME_333(channel, who, ts)                                 \
  (std::string(channel) + " " + std::string(who) + " " + std::to_string(ts))

#define RPL_INVITELIST_336(channel, invitees)                                  \
  (std::string(channel) + " " + std::string(invitees))

#define RPL_ENDOFINVITELIST_337(channel)                                       \
  (std::string(channel) + " End of invite list")

#define RPL_INVEXLIST_346(channel, masklist)                                   \
  (std::string(channel) + " " + std::string(masklist))

#define RPL_ENDOFINVEXLIST_347(channel)                                        \
  (std::string(channel) + " End of invite-ex list")

#define RPL_EXCEPTLIST_348(channel, masklist)                                  \
  (std::string(channel) + " " + std::string(masklist))

#define RPL_ENDOFEXCEPTLIST_349(channel)                                       \
  (std::string(channel) + " End of except list")

#define RPL_VERSION_351(version, debug, server, comments)                      \
  (std::string(version) + " " + std::string(debug) + " " +                     \
   std::string(server) + " " + std::string(comments))

#define RPL_WHOREPLY_352(channel, user, host, server, nick, flags, hops, real) \
  (std::string(channel) + " " + std::string(user) + " " + std::string(host) +  \
   " " + std::string(server) + " " + std::string(nick) + " " +                 \
   std::string(flags) + " " + std::to_string(hops) + " " + std::string(real))

#define RPL_NAMREPLY_353(kind, channel, names)                                 \
  (std::string(kind) + " " + std::string(channel) + " " + std::string(names))

#define RPL_LINKS_364(server1, server2, hopcount, serv_info)                   \
  (std::string(server1) + " " + std::string(server2) + " " +                   \
   std::to_string(hopcount) + " " + std::string(serv_info))

#define RPL_ENDOFLINKS_365() ("End of LINKS list")

#define RPL_ENDOFNAMES_366(channel)                                            \
  (std::string(channel) + " End of NAMES list")

#define RPL_BANLIST_367(channel, banmask, who, ts)                             \
  (std::string(channel) + " " + std::string(banmask) + " " +                   \
   std::string(who) + " " + std::to_string(ts))

#define RPL_ENDOFBANLIST_368(channel)                                          \
  (std::string(channel) + " End of Ban list")

#define RPL_ENDOFWHOWAS_369(nick) (std::string(nick) + " End of WHOWAS")

#define RPL_INFO_371(line) (std::string(line))

#define RPL_MOTD_372(line) (std::string(line))

#define RPL_ENDOFINFO_374() ("End of INFO")

#define RPL_MOTDSTART_375(server)                                              \
  ("- " + std::string(server) + " Message of the day -")

#define RPL_ENDOFMOTD_376() ("End of MOTD")

#define RPL_WHOISHOST_378(nick, user, host)                                    \
  (std::string(nick) + " is connecting from " + std::string(user) + "@" +      \
   std::string(host))

#define RPL_WHOISMODES_379(nick, modes)                                        \
  (std::string(nick) + " has modes " + std::string(modes))

#define RPL_YOUREOPER_381() ("You are now an IRC operator")

#define RPL_REHASHING_382(configfile) (std::string(configfile) + " Rehashing")

#define RPL_TIME_391(server, timestamp)                                        \
  (std::string(server) + " " + std::string(timestamp))

// 400-499 (errors)
#define ERR_UNKNOWNERROR_400() ("Unknown error")

#define ERR_NOSUCHNICK_401(nick) (std::string(nick) + " No such nick/channel")

#define ERR_NOSUCHSERVER_402(server) (std::string(server) + " No such server")

#define ERR_NOSUCHCHANNEL_403(channel)                                         \
  (std::string(channel) + " No such channel")

#define ERR_CANNOTSENDTOCHAN_404(channel, reason)                              \
  (std::string(channel) + " " + std::string(reason))

#define ERR_TOOMANYCHANNELS_405(channel)                                       \
  (std::string(channel) + " You have joined too many channels")

#define ERR_WASNOSUCHNICK_406(nick)                                            \
  (std::string(nick) + " There was no such nick")

#define ERR_TOOMANYTARGETS_407(target)                                         \
  (std::string(target) + " Duplicate recipients. No message delivered")

#define ERR_NOORIGIN_409(reason) (std::string(reason))

#define ERR_INVALIDCAPCMD_410(badcmd, reason)                                  \
  (std::string(badcmd) + " " + std::string(reason))

#define ERR_NORECIPIENT_411(command)                                           \
  ("No recipient given (" + std::string(command) + ")")

#define ERR_NOTEXTTOSEND_412() ("No text to send")

#define ERR_NOTOPLEVEL_413(mask)                                               \
  (std::string(mask) + " No toplevel domain specified")

#define ERR_WILDTOPLEVEL_414(mask)                                             \
  (std::string(mask) + " Wildcard in toplevel domain")

#define ERR_INPUTTOOLONG_417() ("Input line too long")

#define ERR_UNKNOWNCOMMAND_421(command)                                        \
  (std::string(command) + " Unknown command")

#define ERR_NOMOTD_422() ("MOTD File is missing")

#define ERR_NONICKNAMEGIVEN_431() ("No nickname given")

#define ERR_ERRONEUSNICKNAME_432(nick)                                         \
  (std::string(nick) + " Erroneous nickname")

#define ERR_NICKNAMEINUSE_433(nick)                                            \
  (std::string(nick) + " Nickname is already in use")

#define ERR_TARGETTOOFAST_439() ("Target too fast")

#define ERR_SERVICESDOWN_440() ("Services down")

#define ERR_USERNOTINCHANNEL_441(nick, channel)                                \
  (std::string(nick) + " " + std::string(channel) +                            \
   " They aren't on that channel")

#define ERR_NOTONCHANNEL_442(channel)                                          \
  (std::string(channel) + " You're not on that channel")

#define ERR_USERONCHANNEL_443(nick, channel)                                   \
  (std::string(nick) + " " + std::string(channel) + " is already on channel")

#define ERR_NOTREGISTERED_451() ("You have not registered")

#define ERR_NEEDMOREPARAMS_461(command)                                        \
  (std::string(command) + " Not enough parameters")

#define ERR_ALREADYREGISTERED_462() ("You may not reregister")

#define ERR_PASSWDMISMATCH_464() ("Password incorrect")

#define ERR_YOUREBANNEDCREEP_465() ("You are banned from this server")

#define ERR_CHANNELISFULL_471(channel)                                         \
  (std::string(channel) + " Channel is full")

#define ERR_UNKNOWNMODE_472(mode)                                              \
  (std::string(mode) + " is unknown mode char to me")

#define ERR_INVITEONLYCHAN_473(channel)                                        \
  (std::string(channel) + " Cannot join channel (+i)")

#define ERR_BANNEDFROMCHAN_474(channel)                                        \
  (std::string(channel) + " Cannot join channel (+b)")

#define ERR_BADCHANNELKEY_475(channel)                                         \
  (std::string(channel) + " Cannot join channel (+k)")

#define ERR_BADCHANMASK_476(mask) (std::string(mask) + " Bad Channel Mask")

#define ERR_NOPRIVILEGES_481()                                                 \
  ("Permission Denied- You do not have the required privileges")

#define ERR_CHANOPRIVSNEEDED_482(channel)                                      \
  (std::string(channel) + " You're not channel operator")

#define ERR_CANTKILLSERVER_483() ("You can't kill a server!")

#define ERR_NOOPERHOST_491() ("No O-lines for your host")

#define ERR_UMODEUNKNOWNFLAG_501() ("Unknown MODE flag")

#define ERR_USERSDONTMATCH_502() ("Cannot change mode for other users")

#define ERR_HELPNOTFOUND_524(topic) (std::string(topic) + " No help available")

#define ERR_INVALIDKEY_525() ("Invalid channel key")

// TLS / SASL related
#define RPL_STARTTLS_670() ("Begin TLS negotiation")

#define RPL_WHOISSECURE_671(nick)                                              \
  (std::string(nick) + " is using a secure connection")

#define ERR_STARTTLS_691() ("TLS already active")

#define ERR_INVALIDMODEPARAM_696(mode, param)                                  \
  (std::string(mode) + " " + std::string(param) + " Invalid mode parameter")

#define RPL_HELPSTART_704(keyword) (std::string(keyword) + " Help start")

#define RPL_HELPTXT_705(text) (std::string(text))

#define RPL_ENDOFHELP_706() ("End of HELP")

#define ERR_NOPRIVS_723()                                                      \
  ("Permission Denied- You do not have the required privileges")

// SASL
#define RPL_LOGGEDIN_900(account)                                              \
  (std::string(account) + " You are now logged in")

#define RPL_LOGGEDOUT_901() ("You are now logged out")

#define ERR_NICKLOCKED_902() ("Nick is temporarily locked")

#define RPL_SASLSUCCESS_903() ("SASL authentication successful")

#define ERR_SASLFAIL_904() ("SASL authentication failed")

#define ERR_SASLTOOLONG_905() ("SASL message too long")

#define ERR_SASLABORTED_906() ("SASL authentication aborted")

#define ERR_SASLALREADY_907() ("SASL already in progress")

#define RPL_SASLMECHS_908(mechs)                                               \
  (std::string(mechs) + " Available SASL mechanisms")

// End known block

// --- Generated stubs for missing numerics ---
// #define RPL_NUMERIC_006(...) ("[numeric 006 - stub]")
// #define RPL_NUMERIC_007(...) ("[numeric 007 - stub]")
// #define RPL_NUMERIC_008(...) ("[numeric 008 - stub]")
// #define RPL_NUMERIC_009(...) ("[numeric 009 - stub]")
// #define RPL_NUMERIC_011(...) ("[numeric 011 - stub]")
// #define RPL_NUMERIC_012(...) ("[numeric 012 - stub]")
// #define RPL_NUMERIC_013(...) ("[numeric 013 - stub]")
// #define RPL_NUMERIC_014(...) ("[numeric 014 - stub]")
// #define RPL_NUMERIC_015(...) ("[numeric 015 - stub]")
// #define RPL_NUMERIC_016(...) ("[numeric 016 - stub]")
// #define RPL_NUMERIC_017(...) ("[numeric 017 - stub]")
// #define RPL_NUMERIC_018(...) ("[numeric 018 - stub]")
// #define RPL_NUMERIC_019(...) ("[numeric 019 - stub]")
// #define RPL_NUMERIC_020(...) ("[numeric 020 - stub]")
// #define RPL_NUMERIC_021(...) ("[numeric 021 - stub]")
// #define RPL_NUMERIC_022(...) ("[numeric 022 - stub]")
// #define RPL_NUMERIC_023(...) ("[numeric 023 - stub]")
// #define RPL_NUMERIC_024(...) ("[numeric 024 - stub]")
// #define RPL_NUMERIC_025(...) ("[numeric 025 - stub]")
// #define RPL_NUMERIC_026(...) ("[numeric 026 - stub]")
// #define RPL_NUMERIC_027(...) ("[numeric 027 - stub]")
// #define RPL_NUMERIC_028(...) ("[numeric 028 - stub]")
// #define RPL_NUMERIC_029(...) ("[numeric 029 - stub]")
// #define RPL_NUMERIC_030(...) ("[numeric 030 - stub]")
// #define RPL_NUMERIC_031(...) ("[numeric 031 - stub]")
// #define RPL_NUMERIC_032(...) ("[numeric 032 - stub]")
// #define RPL_NUMERIC_033(...) ("[numeric 033 - stub]")
// #define RPL_NUMERIC_034(...) ("[numeric 034 - stub]")
// #define RPL_NUMERIC_035(...) ("[numeric 035 - stub]")
// #define RPL_NUMERIC_036(...) ("[numeric 036 - stub]")
// #define RPL_NUMERIC_037(...) ("[numeric 037 - stub]")
// #define RPL_NUMERIC_038(...) ("[numeric 038 - stub]")
// #define RPL_NUMERIC_039(...) ("[numeric 039 - stub]")
// #define RPL_NUMERIC_040(...) ("[numeric 040 - stub]")
// #define RPL_NUMERIC_041(...) ("[numeric 041 - stub]")
// #define RPL_NUMERIC_042(...) ("[numeric 042 - stub]")
// #define RPL_NUMERIC_043(...) ("[numeric 043 - stub]")
// #define RPL_NUMERIC_044(...) ("[numeric 044 - stub]")
// #define RPL_NUMERIC_045(...) ("[numeric 045 - stub]")
// #define RPL_NUMERIC_046(...) ("[numeric 046 - stub]")
// #define RPL_NUMERIC_047(...) ("[numeric 047 - stub]")
// #define RPL_NUMERIC_048(...) ("[numeric 048 - stub]")
// #define RPL_NUMERIC_049(...) ("[numeric 049 - stub]")
// #define RPL_NUMERIC_050(...) ("[numeric 050 - stub]")
// #define RPL_NUMERIC_051(...) ("[numeric 051 - stub]")
// #define RPL_NUMERIC_052(...) ("[numeric 052 - stub]")
// #define RPL_NUMERIC_053(...) ("[numeric 053 - stub]")
// #define RPL_NUMERIC_054(...) ("[numeric 054 - stub]")
// #define RPL_NUMERIC_055(...) ("[numeric 055 - stub]")
// #define RPL_NUMERIC_056(...) ("[numeric 056 - stub]")
// #define RPL_NUMERIC_057(...) ("[numeric 057 - stub]")
// #define RPL_NUMERIC_058(...) ("[numeric 058 - stub]")
// #define RPL_NUMERIC_059(...) ("[numeric 059 - stub]")
// #define RPL_NUMERIC_060(...) ("[numeric 060 - stub]")
// #define RPL_NUMERIC_061(...) ("[numeric 061 - stub]")
// #define RPL_NUMERIC_062(...) ("[numeric 062 - stub]")
// #define RPL_NUMERIC_063(...) ("[numeric 063 - stub]")
// #define RPL_NUMERIC_064(...) ("[numeric 064 - stub]")
// #define RPL_NUMERIC_065(...) ("[numeric 065 - stub]")
// #define RPL_NUMERIC_066(...) ("[numeric 066 - stub]")
// #define RPL_NUMERIC_067(...) ("[numeric 067 - stub]")
// #define RPL_NUMERIC_068(...) ("[numeric 068 - stub]")
// #define RPL_NUMERIC_069(...) ("[numeric 069 - stub]")
// #define RPL_NUMERIC_070(...) ("[numeric 070 - stub]")
// #define RPL_NUMERIC_071(...) ("[numeric 071 - stub]")
// #define RPL_NUMERIC_072(...) ("[numeric 072 - stub]")
// #define RPL_NUMERIC_073(...) ("[numeric 073 - stub]")
// #define RPL_NUMERIC_074(...) ("[numeric 074 - stub]")
// #define RPL_NUMERIC_075(...) ("[numeric 075 - stub]")
// #define RPL_NUMERIC_076(...) ("[numeric 076 - stub]")
// #define RPL_NUMERIC_077(...) ("[numeric 077 - stub]")
// #define RPL_NUMERIC_078(...) ("[numeric 078 - stub]")
// #define RPL_NUMERIC_079(...) ("[numeric 079 - stub]")
// #define RPL_NUMERIC_080(...) ("[numeric 080 - stub]")
// #define RPL_NUMERIC_081(...) ("[numeric 081 - stub]")
// #define RPL_NUMERIC_082(...) ("[numeric 082 - stub]")
// #define RPL_NUMERIC_083(...) ("[numeric 083 - stub]")
// #define RPL_NUMERIC_084(...) ("[numeric 084 - stub]")
// #define RPL_NUMERIC_085(...) ("[numeric 085 - stub]")
// #define RPL_NUMERIC_086(...) ("[numeric 086 - stub]")
// #define RPL_NUMERIC_087(...) ("[numeric 087 - stub]")
// #define RPL_NUMERIC_088(...) ("[numeric 088 - stub]")
// #define RPL_NUMERIC_089(...) ("[numeric 089 - stub]")
// #define RPL_NUMERIC_090(...) ("[numeric 090 - stub]")
// #define RPL_NUMERIC_091(...) ("[numeric 091 - stub]")
// #define RPL_NUMERIC_092(...) ("[numeric 092 - stub]")
// #define RPL_NUMERIC_093(...) ("[numeric 093 - stub]")
// #define RPL_NUMERIC_094(...) ("[numeric 094 - stub]")
// #define RPL_NUMERIC_095(...) ("[numeric 095 - stub]")
// #define RPL_NUMERIC_096(...) ("[numeric 096 - stub]")
// #define RPL_NUMERIC_097(...) ("[numeric 097 - stub]")
// #define RPL_NUMERIC_098(...) ("[numeric 098 - stub]")
// #define RPL_NUMERIC_099(...) ("[numeric 099 - stub]")
// #define RPL_NUMERIC_100(...) ("[numeric 100 - stub]")
// #define RPL_NUMERIC_101(...) ("[numeric 101 - stub]")
// #define RPL_NUMERIC_102(...) ("[numeric 102 - stub]")
// #define RPL_NUMERIC_103(...) ("[numeric 103 - stub]")
// #define RPL_NUMERIC_104(...) ("[numeric 104 - stub]")
// #define RPL_NUMERIC_105(...) ("[numeric 105 - stub]")
// #define RPL_NUMERIC_106(...) ("[numeric 106 - stub]")
// #define RPL_NUMERIC_107(...) ("[numeric 107 - stub]")
// #define RPL_NUMERIC_108(...) ("[numeric 108 - stub]")
// #define RPL_NUMERIC_109(...) ("[numeric 109 - stub]")
// #define RPL_NUMERIC_110(...) ("[numeric 110 - stub]")
// #define RPL_NUMERIC_111(...) ("[numeric 111 - stub]")
// #define RPL_NUMERIC_112(...) ("[numeric 112 - stub]")
// #define RPL_NUMERIC_113(...) ("[numeric 113 - stub]")
// #define RPL_NUMERIC_114(...) ("[numeric 114 - stub]")
// #define RPL_NUMERIC_115(...) ("[numeric 115 - stub]")
// #define RPL_NUMERIC_116(...) ("[numeric 116 - stub]")
// #define RPL_NUMERIC_117(...) ("[numeric 117 - stub]")
// #define RPL_NUMERIC_118(...) ("[numeric 118 - stub]")
// #define RPL_NUMERIC_119(...) ("[numeric 119 - stub]")
// #define RPL_NUMERIC_120(...) ("[numeric 120 - stub]")
// #define RPL_NUMERIC_121(...) ("[numeric 121 - stub]")
// #define RPL_NUMERIC_122(...) ("[numeric 122 - stub]")
// #define RPL_NUMERIC_123(...) ("[numeric 123 - stub]")
// #define RPL_NUMERIC_124(...) ("[numeric 124 - stub]")
// #define RPL_NUMERIC_125(...) ("[numeric 125 - stub]")
// #define RPL_NUMERIC_126(...) ("[numeric 126 - stub]")
// #define RPL_NUMERIC_127(...) ("[numeric 127 - stub]")
// #define RPL_NUMERIC_128(...) ("[numeric 128 - stub]")
// #define RPL_NUMERIC_129(...) ("[numeric 129 - stub]")
// #define RPL_NUMERIC_130(...) ("[numeric 130 - stub]")
// #define RPL_NUMERIC_131(...) ("[numeric 131 - stub]")
// #define RPL_NUMERIC_132(...) ("[numeric 132 - stub]")
// #define RPL_NUMERIC_133(...) ("[numeric 133 - stub]")
// #define RPL_NUMERIC_134(...) ("[numeric 134 - stub]")
// #define RPL_NUMERIC_135(...) ("[numeric 135 - stub]")
// #define RPL_NUMERIC_136(...) ("[numeric 136 - stub]")
// #define RPL_NUMERIC_137(...) ("[numeric 137 - stub]")
// #define RPL_NUMERIC_138(...) ("[numeric 138 - stub]")
// #define RPL_NUMERIC_139(...) ("[numeric 139 - stub]")
// #define RPL_NUMERIC_140(...) ("[numeric 140 - stub]")
// #define RPL_NUMERIC_141(...) ("[numeric 141 - stub]")
// #define RPL_NUMERIC_142(...) ("[numeric 142 - stub]")
// #define RPL_NUMERIC_143(...) ("[numeric 143 - stub]")
// #define RPL_NUMERIC_144(...) ("[numeric 144 - stub]")
// #define RPL_NUMERIC_145(...) ("[numeric 145 - stub]")
// #define RPL_NUMERIC_146(...) ("[numeric 146 - stub]")
// #define RPL_NUMERIC_147(...) ("[numeric 147 - stub]")
// #define RPL_NUMERIC_148(...) ("[numeric 148 - stub]")
// #define RPL_NUMERIC_149(...) ("[numeric 149 - stub]")
// #define RPL_NUMERIC_150(...) ("[numeric 150 - stub]")
// #define RPL_NUMERIC_151(...) ("[numeric 151 - stub]")
// #define RPL_NUMERIC_152(...) ("[numeric 152 - stub]")
// #define RPL_NUMERIC_153(...) ("[numeric 153 - stub]")
// #define RPL_NUMERIC_154(...) ("[numeric 154 - stub]")
// #define RPL_NUMERIC_155(...) ("[numeric 155 - stub]")
// #define RPL_NUMERIC_156(...) ("[numeric 156 - stub]")
// #define RPL_NUMERIC_157(...) ("[numeric 157 - stub]")
// #define RPL_NUMERIC_158(...) ("[numeric 158 - stub]")
// #define RPL_NUMERIC_159(...) ("[numeric 159 - stub]")
// #define RPL_NUMERIC_160(...) ("[numeric 160 - stub]")
// #define RPL_NUMERIC_161(...) ("[numeric 161 - stub]")
// #define RPL_NUMERIC_162(...) ("[numeric 162 - stub]")
// #define RPL_NUMERIC_163(...) ("[numeric 163 - stub]")
// #define RPL_NUMERIC_164(...) ("[numeric 164 - stub]")
// #define RPL_NUMERIC_165(...) ("[numeric 165 - stub]")
// #define RPL_NUMERIC_166(...) ("[numeric 166 - stub]")
// #define RPL_NUMERIC_167(...) ("[numeric 167 - stub]")
// #define RPL_NUMERIC_168(...) ("[numeric 168 - stub]")
// #define RPL_NUMERIC_169(...) ("[numeric 169 - stub]")
// #define RPL_NUMERIC_170(...) ("[numeric 170 - stub]")
// #define RPL_NUMERIC_171(...) ("[numeric 171 - stub]")
// #define RPL_NUMERIC_172(...) ("[numeric 172 - stub]")
// #define RPL_NUMERIC_173(...) ("[numeric 173 - stub]")
// #define RPL_NUMERIC_174(...) ("[numeric 174 - stub]")
// #define RPL_NUMERIC_175(...) ("[numeric 175 - stub]")
// #define RPL_NUMERIC_176(...) ("[numeric 176 - stub]")
// #define RPL_NUMERIC_177(...) ("[numeric 177 - stub]")
// #define RPL_NUMERIC_178(...) ("[numeric 178 - stub]")
// #define RPL_NUMERIC_179(...) ("[numeric 179 - stub]")
// #define RPL_NUMERIC_180(...) ("[numeric 180 - stub]")
// #define RPL_NUMERIC_181(...) ("[numeric 181 - stub]")
// #define RPL_NUMERIC_182(...) ("[numeric 182 - stub]")
// #define RPL_NUMERIC_183(...) ("[numeric 183 - stub]")
// #define RPL_NUMERIC_184(...) ("[numeric 184 - stub]")
// #define RPL_NUMERIC_185(...) ("[numeric 185 - stub]")
// #define RPL_NUMERIC_186(...) ("[numeric 186 - stub]")
// #define RPL_NUMERIC_187(...) ("[numeric 187 - stub]")
// #define RPL_NUMERIC_188(...) ("[numeric 188 - stub]")
// #define RPL_NUMERIC_189(...) ("[numeric 189 - stub]")
// #define RPL_NUMERIC_190(...) ("[numeric 190 - stub]")
// #define RPL_NUMERIC_191(...) ("[numeric 191 - stub]")
// #define RPL_NUMERIC_192(...) ("[numeric 192 - stub]")
// #define RPL_NUMERIC_193(...) ("[numeric 193 - stub]")
// #define RPL_NUMERIC_194(...) ("[numeric 194 - stub]")
// #define RPL_NUMERIC_195(...) ("[numeric 195 - stub]")
// #define RPL_NUMERIC_196(...) ("[numeric 196 - stub]")
// #define RPL_NUMERIC_197(...) ("[numeric 197 - stub]")
// #define RPL_NUMERIC_198(...) ("[numeric 198 - stub]")
// #define RPL_NUMERIC_199(...) ("[numeric 199 - stub]")
// #define RPL_NUMERIC_216(...) ("[numeric 216 - stub]")
// #define RPL_NUMERIC_217(...) ("[numeric 217 - stub]")
// #define RPL_NUMERIC_218(...) ("[numeric 218 - stub]")
// #define RPL_NUMERIC_219(...) ("[numeric 219 - stub]")
// #define RPL_NUMERIC_220(...) ("[numeric 220 - stub]")
// #define RPL_NUMERIC_221(...) ("[numeric 221 - stub]")
// #define RPL_NUMERIC_222(...) ("[numeric 222 - stub]")
// #define RPL_NUMERIC_223(...) ("[numeric 223 - stub]")
// #define RPL_NUMERIC_224(...) ("[numeric 224 - stub]")
// #define RPL_NUMERIC_225(...) ("[numeric 225 - stub]")
// #define RPL_NUMERIC_226(...) ("[numeric 226 - stub]")
// #define RPL_NUMERIC_227(...) ("[numeric 227 - stub]")
// #define RPL_NUMERIC_228(...) ("[numeric 228 - stub]")
// #define RPL_NUMERIC_229(...) ("[numeric 229 - stub]")
// #define RPL_NUMERIC_230(...) ("[numeric 230 - stub]")
// #define RPL_NUMERIC_231(...) ("[numeric 231 - stub]")
// #define RPL_NUMERIC_232(...) ("[numeric 232 - stub]")
// #define RPL_NUMERIC_233(...) ("[numeric 233 - stub]")
// #define RPL_NUMERIC_234(...) ("[numeric 234 - stub]")
// #define RPL_NUMERIC_235(...) ("[numeric 235 - stub]")
// #define RPL_NUMERIC_236(...) ("[numeric 236 - stub]")
// #define RPL_NUMERIC_237(...) ("[numeric 237 - stub]")
// #define RPL_NUMERIC_238(...) ("[numeric 238 - stub]")
// #define RPL_NUMERIC_239(...) ("[numeric 239 - stub]")
// #define RPL_NUMERIC_240(...) ("[numeric 240 - stub]")
// #define RPL_NUMERIC_241(...) ("[numeric 241 - stub]")
// #define RPL_NUMERIC_242(...) ("[numeric 242 - stub]")
// #define RPL_NUMERIC_243(...) ("[numeric 243 - stub]")
// #define RPL_NUMERIC_244(...) ("[numeric 244 - stub]")
// #define RPL_NUMERIC_245(...) ("[numeric 245 - stub]")
// #define RPL_NUMERIC_246(...) ("[numeric 246 - stub]")
// #define RPL_NUMERIC_247(...) ("[numeric 247 - stub]")
// #define RPL_NUMERIC_248(...) ("[numeric 248 - stub]")
// #define RPL_NUMERIC_249(...) ("[numeric 249 - stub]")
// #define RPL_NUMERIC_250(...) ("[numeric 250 - stub]")
// #define RPL_NUMERIC_260(...) ("[numeric 260 - stub]")
// #define RPL_NUMERIC_261(...) ("[numeric 261 - stub]")
// #define RPL_NUMERIC_262(...) ("[numeric 262 - stub]")
// #define RPL_NUMERIC_263(...) ("[numeric 263 - stub]")
// #define RPL_NUMERIC_264(...) ("[numeric 264 - stub]")
// #define RPL_NUMERIC_265(...) ("[numeric 265 - stub]")
// #define RPL_NUMERIC_266(...) ("[numeric 266 - stub]")
// #define RPL_NUMERIC_267(...) ("[numeric 267 - stub]")
// #define RPL_NUMERIC_268(...) ("[numeric 268 - stub]")
// #define RPL_NUMERIC_269(...) ("[numeric 269 - stub]")
// #define RPL_NUMERIC_270(...) ("[numeric 270 - stub]")
// #define RPL_NUMERIC_271(...) ("[numeric 271 - stub]")
// #define RPL_NUMERIC_272(...) ("[numeric 272 - stub]")
// #define RPL_NUMERIC_273(...) ("[numeric 273 - stub]")
// #define RPL_NUMERIC_274(...) ("[numeric 274 - stub]")
// #define RPL_NUMERIC_275(...) ("[numeric 275 - stub]")
// #define RPL_NUMERIC_277(...) ("[numeric 277 - stub]")
// #define RPL_NUMERIC_278(...) ("[numeric 278 - stub]")
// #define RPL_NUMERIC_279(...) ("[numeric 279 - stub]")
// #define RPL_NUMERIC_280(...) ("[numeric 280 - stub]")
// #define RPL_NUMERIC_281(...) ("[numeric 281 - stub]")
// #define RPL_NUMERIC_282(...) ("[numeric 282 - stub]")
// #define RPL_NUMERIC_283(...) ("[numeric 283 - stub]")
// #define RPL_NUMERIC_284(...) ("[numeric 284 - stub]")
// #define RPL_NUMERIC_285(...) ("[numeric 285 - stub]")
// #define RPL_NUMERIC_286(...) ("[numeric 286 - stub]")
// #define RPL_NUMERIC_287(...) ("[numeric 287 - stub]")
// #define RPL_NUMERIC_288(...) ("[numeric 288 - stub]")
// #define RPL_NUMERIC_289(...) ("[numeric 289 - stub]")
// #define RPL_NUMERIC_290(...) ("[numeric 290 - stub]")
// #define RPL_NUMERIC_291(...) ("[numeric 291 - stub]")
// #define RPL_NUMERIC_292(...) ("[numeric 292 - stub]")
// #define RPL_NUMERIC_293(...) ("[numeric 293 - stub]")
// #define RPL_NUMERIC_294(...) ("[numeric 294 - stub]")
// #define RPL_NUMERIC_295(...) ("[numeric 295 - stub]")
// #define RPL_NUMERIC_296(...) ("[numeric 296 - stub]")
// #define RPL_NUMERIC_297(...) ("[numeric 297 - stub]")
// #define RPL_NUMERIC_298(...) ("[numeric 298 - stub]")
// #define RPL_NUMERIC_299(...) ("[numeric 299 - stub]")
// #define RPL_NUMERIC_303(...) ("[numeric 303 - stub]")
// #define RPL_NUMERIC_304(...) ("[numeric 304 - stub]")
// #define RPL_NUMERIC_308(...) ("[numeric 308 - stub]")
// #define RPL_NUMERIC_309(...) ("[numeric 309 - stub]")
// #define RPL_NUMERIC_310(...) ("[numeric 310 - stub]")
// #define RPL_NUMERIC_316(...) ("[numeric 316 - stub]")
// #define RPL_NUMERIC_325(...) ("[numeric 325 - stub]")
// #define RPL_NUMERIC_326(...) ("[numeric 326 - stub]")
// #define RPL_NUMERIC_327(...) ("[numeric 327 - stub]")
// #define RPL_NUMERIC_328(...) ("[numeric 328 - stub]")
// #define RPL_NUMERIC_334(...) ("[numeric 334 - stub]")
// #define RPL_NUMERIC_335(...) ("[numeric 335 - stub]")
// #define RPL_NUMERIC_338(...) ("[numeric 338 - stub]")
// #define RPL_NUMERIC_339(...) ("[numeric 339 - stub]")
// #define RPL_NUMERIC_340(...) ("[numeric 340 - stub]")
// #define RPL_NUMERIC_341(...) ("[numeric 341 - stub]")
// #define RPL_NUMERIC_342(...) ("[numeric 342 - stub]")
// #define RPL_NUMERIC_343(...) ("[numeric 343 - stub]")
// #define RPL_NUMERIC_344(...) ("[numeric 344 - stub]")
// #define RPL_NUMERIC_345(...) ("[numeric 345 - stub]")
// #define RPL_NUMERIC_350(...) ("[numeric 350 - stub]")
// #define RPL_NUMERIC_354(...) ("[numeric 354 - stub]")
// #define RPL_NUMERIC_355(...) ("[numeric 355 - stub]")
// #define RPL_NUMERIC_356(...) ("[numeric 356 - stub]")
// #define RPL_NUMERIC_357(...) ("[numeric 357 - stub]")
// #define RPL_NUMERIC_358(...) ("[numeric 358 - stub]")
// #define RPL_NUMERIC_359(...) ("[numeric 359 - stub]")
// #define RPL_NUMERIC_360(...) ("[numeric 360 - stub]")
// #define RPL_NUMERIC_361(...) ("[numeric 361 - stub]")
// #define RPL_NUMERIC_362(...) ("[numeric 362 - stub]")
// #define RPL_NUMERIC_363(...) ("[numeric 363 - stub]")
// #define RPL_NUMERIC_370(...) ("[numeric 370 - stub]")
// #define RPL_NUMERIC_373(...) ("[numeric 373 - stub]")
// #define RPL_NUMERIC_377(...) ("[numeric 377 - stub]")
// #define RPL_NUMERIC_380(...) ("[numeric 380 - stub]")
// #define RPL_NUMERIC_383(...) ("[numeric 383 - stub]")
// #define RPL_NUMERIC_384(...) ("[numeric 384 - stub]")
// #define RPL_NUMERIC_385(...) ("[numeric 385 - stub]")
// #define RPL_NUMERIC_386(...) ("[numeric 386 - stub]")
// #define RPL_NUMERIC_387(...) ("[numeric 387 - stub]")
// #define RPL_NUMERIC_388(...) ("[numeric 388 - stub]")
// #define RPL_NUMERIC_389(...) ("[numeric 389 - stub]")
// #define RPL_NUMERIC_390(...) ("[numeric 390 - stub]")
// #define RPL_NUMERIC_392(...) ("[numeric 392 - stub]")
// #define RPL_NUMERIC_393(...) ("[numeric 393 - stub]")
// #define RPL_NUMERIC_394(...) ("[numeric 394 - stub]")
// #define RPL_NUMERIC_395(...) ("[numeric 395 - stub]")
// #define RPL_NUMERIC_396(...) ("[numeric 396 - stub]")
// #define RPL_NUMERIC_397(...) ("[numeric 397 - stub]")
// #define RPL_NUMERIC_398(...) ("[numeric 398 - stub]")
// #define RPL_NUMERIC_399(...) ("[numeric 399 - stub]")
// #define ERR_NUMERIC_408(...) ("[numeric 408 - stub]")
// #define ERR_NUMERIC_415(...) ("[numeric 415 - stub]")
// #define ERR_NUMERIC_416(...) ("[numeric 416 - stub]")
// #define ERR_NUMERIC_418(...) ("[numeric 418 - stub]")
// #define ERR_NUMERIC_419(...) ("[numeric 419 - stub]")
// #define ERR_NUMERIC_420(...) ("[numeric 420 - stub]")
// #define ERR_NUMERIC_423(...) ("[numeric 423 - stub]")
// #define ERR_NUMERIC_424(...) ("[numeric 424 - stub]")
// #define ERR_NUMERIC_425(...) ("[numeric 425 - stub]")
// #define ERR_NUMERIC_426(...) ("[numeric 426 - stub]")
// #define ERR_NUMERIC_427(...) ("[numeric 427 - stub]")
// #define ERR_NUMERIC_428(...) ("[numeric 428 - stub]")
// #define ERR_NUMERIC_429(...) ("[numeric 429 - stub]")
// #define ERR_NUMERIC_430(...) ("[numeric 430 - stub]")
// #define ERR_NUMERIC_434(...) ("[numeric 434 - stub]")
// #define ERR_NUMERIC_435(...) ("[numeric 435 - stub]")
// #define ERR_NUMERIC_436(...) ("[numeric 436 - stub]")
// #define ERR_NUMERIC_437(...) ("[numeric 437 - stub]")
// #define ERR_NUMERIC_438(...) ("[numeric 438 - stub]")
// #define ERR_NUMERIC_444(...) ("[numeric 444 - stub]")
// #define ERR_NUMERIC_445(...) ("[numeric 445 - stub]")
// #define ERR_NUMERIC_446(...) ("[numeric 446 - stub]")
// #define ERR_NUMERIC_447(...) ("[numeric 447 - stub]")
// #define ERR_NUMERIC_448(...) ("[numeric 448 - stub]")
// #define ERR_NUMERIC_449(...) ("[numeric 449 - stub]")
// #define ERR_NUMERIC_450(...) ("[numeric 450 - stub]")
// #define ERR_NUMERIC_452(...) ("[numeric 452 - stub]")
// #define ERR_NUMERIC_453(...) ("[numeric 453 - stub]")
// #define ERR_NUMERIC_454(...) ("[numeric 454 - stub]")
// #define ERR_NUMERIC_455(...) ("[numeric 455 - stub]")
// #define ERR_NUMERIC_456(...) ("[numeric 456 - stub]")
// #define ERR_NUMERIC_457(...) ("[numeric 457 - stub]")
// #define ERR_NUMERIC_458(...) ("[numeric 458 - stub]")
// #define ERR_NUMERIC_459(...) ("[numeric 459 - stub]")
// #define ERR_NUMERIC_460(...) ("[numeric 460 - stub]")
// #define ERR_NUMERIC_463(...) ("[numeric 463 - stub]")
// #define ERR_NUMERIC_466(...) ("[numeric 466 - stub]")
// #define ERR_NUMERIC_467(...) ("[numeric 467 - stub]")
// #define ERR_NUMERIC_468(...) ("[numeric 468 - stub]")
// #define ERR_NUMERIC_469(...) ("[numeric 469 - stub]")
// #define ERR_NUMERIC_470(...) ("[numeric 470 - stub]")
// #define ERR_NUMERIC_477(...) ("[numeric 477 - stub]")
// #define ERR_NUMERIC_478(...) ("[numeric 478 - stub]")
// #define ERR_NUMERIC_479(...) ("[numeric 479 - stub]")
// #define ERR_NUMERIC_480(...) ("[numeric 480 - stub]")
// #define ERR_NUMERIC_484(...) ("[numeric 484 - stub]")
// #define ERR_NUMERIC_485(...) ("[numeric 485 - stub]")
// #define ERR_NUMERIC_486(...) ("[numeric 486 - stub]")
// #define ERR_NUMERIC_487(...) ("[numeric 487 - stub]")
// #define ERR_NUMERIC_488(...) ("[numeric 488 - stub]")
// #define ERR_NUMERIC_489(...) ("[numeric 489 - stub]")
// #define ERR_NUMERIC_490(...) ("[numeric 490 - stub]")
// #define ERR_NUMERIC_492(...) ("[numeric 492 - stub]")
// #define ERR_NUMERIC_493(...) ("[numeric 493 - stub]")
// #define ERR_NUMERIC_494(...) ("[numeric 494 - stub]")
// #define ERR_NUMERIC_495(...) ("[numeric 495 - stub]")
// #define ERR_NUMERIC_496(...) ("[numeric 496 - stub]")
// #define ERR_NUMERIC_497(...) ("[numeric 497 - stub]")
// #define ERR_NUMERIC_498(...) ("[numeric 498 - stub]")
// #define ERR_NUMERIC_499(...) ("[numeric 499 - stub]")
// #define ERR_NUMERIC_500(...) ("[numeric 500 - stub]")
// #define ERR_NUMERIC_503(...) ("[numeric 503 - stub]")
// #define ERR_NUMERIC_504(...) ("[numeric 504 - stub]")
// #define ERR_NUMERIC_505(...) ("[numeric 505 - stub]")
// #define ERR_NUMERIC_506(...) ("[numeric 506 - stub]")
// #define ERR_NUMERIC_507(...) ("[numeric 507 - stub]")
// #define ERR_NUMERIC_508(...) ("[numeric 508 - stub]")
// #define ERR_NUMERIC_509(...) ("[numeric 509 - stub]")
// #define ERR_NUMERIC_510(...) ("[numeric 510 - stub]")
// #define ERR_NUMERIC_511(...) ("[numeric 511 - stub]")
// #define ERR_NUMERIC_512(...) ("[numeric 512 - stub]")
// #define ERR_NUMERIC_513(...) ("[numeric 513 - stub]")
// #define ERR_NUMERIC_514(...) ("[numeric 514 - stub]")
// #define ERR_NUMERIC_515(...) ("[numeric 515 - stub]")
// #define ERR_NUMERIC_516(...) ("[numeric 516 - stub]")
// #define ERR_NUMERIC_517(...) ("[numeric 517 - stub]")
// #define ERR_NUMERIC_518(...) ("[numeric 518 - stub]")
// #define ERR_NUMERIC_519(...) ("[numeric 519 - stub]")
// #define ERR_NUMERIC_520(...) ("[numeric 520 - stub]")
// #define ERR_NUMERIC_521(...) ("[numeric 521 - stub]")
// #define ERR_NUMERIC_522(...) ("[numeric 522 - stub]")
// #define ERR_NUMERIC_523(...) ("[numeric 523 - stub]")
// #define ERR_NUMERIC_526(...) ("[numeric 526 - stub]")
// #define ERR_NUMERIC_527(...) ("[numeric 527 - stub]")
// #define ERR_NUMERIC_528(...) ("[numeric 528 - stub]")
// #define ERR_NUMERIC_529(...) ("[numeric 529 - stub]")
// #define ERR_NUMERIC_530(...) ("[numeric 530 - stub]")
// #define ERR_NUMERIC_531(...) ("[numeric 531 - stub]")
// #define ERR_NUMERIC_532(...) ("[numeric 532 - stub]")
// #define ERR_NUMERIC_533(...) ("[numeric 533 - stub]")
// #define ERR_NUMERIC_534(...) ("[numeric 534 - stub]")
// #define ERR_NUMERIC_535(...) ("[numeric 535 - stub]")
// #define ERR_NUMERIC_536(...) ("[numeric 536 - stub]")
// #define ERR_NUMERIC_537(...) ("[numeric 537 - stub]")
// #define ERR_NUMERIC_538(...) ("[numeric 538 - stub]")
// #define ERR_NUMERIC_539(...) ("[numeric 539 - stub]")
// #define ERR_NUMERIC_540(...) ("[numeric 540 - stub]")
// #define ERR_NUMERIC_541(...) ("[numeric 541 - stub]")
// #define ERR_NUMERIC_542(...) ("[numeric 542 - stub]")
// #define ERR_NUMERIC_543(...) ("[numeric 543 - stub]")
// #define ERR_NUMERIC_544(...) ("[numeric 544 - stub]")
// #define ERR_NUMERIC_545(...) ("[numeric 545 - stub]")
// #define ERR_NUMERIC_546(...) ("[numeric 546 - stub]")
// #define ERR_NUMERIC_547(...) ("[numeric 547 - stub]")
// #define ERR_NUMERIC_548(...) ("[numeric 548 - stub]")
// #define ERR_NUMERIC_549(...) ("[numeric 549 - stub]")
// #define ERR_NUMERIC_550(...) ("[numeric 550 - stub]")
// #define ERR_NUMERIC_551(...) ("[numeric 551 - stub]")
// #define ERR_NUMERIC_552(...) ("[numeric 552 - stub]")
// #define ERR_NUMERIC_553(...) ("[numeric 553 - stub]")
// #define ERR_NUMERIC_554(...) ("[numeric 554 - stub]")
// #define ERR_NUMERIC_555(...) ("[numeric 555 - stub]")
// #define ERR_NUMERIC_556(...) ("[numeric 556 - stub]")
// #define ERR_NUMERIC_557(...) ("[numeric 557 - stub]")
// #define ERR_NUMERIC_558(...) ("[numeric 558 - stub]")
// #define ERR_NUMERIC_559(...) ("[numeric 559 - stub]")
// #define ERR_NUMERIC_560(...) ("[numeric 560 - stub]")
// #define ERR_NUMERIC_561(...) ("[numeric 561 - stub]")
// #define ERR_NUMERIC_562(...) ("[numeric 562 - stub]")
// #define ERR_NUMERIC_563(...) ("[numeric 563 - stub]")
// #define ERR_NUMERIC_564(...) ("[numeric 564 - stub]")
// #define ERR_NUMERIC_565(...) ("[numeric 565 - stub]")
// #define ERR_NUMERIC_566(...) ("[numeric 566 - stub]")
// #define ERR_NUMERIC_567(...) ("[numeric 567 - stub]")
// #define ERR_NUMERIC_568(...) ("[numeric 568 - stub]")
// #define ERR_NUMERIC_569(...) ("[numeric 569 - stub]")
// #define ERR_NUMERIC_570(...) ("[numeric 570 - stub]")
// #define ERR_NUMERIC_571(...) ("[numeric 571 - stub]")
// #define ERR_NUMERIC_572(...) ("[numeric 572 - stub]")
// #define ERR_NUMERIC_573(...) ("[numeric 573 - stub]")
// #define ERR_NUMERIC_574(...) ("[numeric 574 - stub]")
// #define ERR_NUMERIC_575(...) ("[numeric 575 - stub]")
// #define ERR_NUMERIC_576(...) ("[numeric 576 - stub]")
// #define ERR_NUMERIC_577(...) ("[numeric 577 - stub]")
// #define ERR_NUMERIC_578(...) ("[numeric 578 - stub]")
// #define ERR_NUMERIC_579(...) ("[numeric 579 - stub]")
// #define ERR_NUMERIC_580(...) ("[numeric 580 - stub]")
// #define ERR_NUMERIC_581(...) ("[numeric 581 - stub]")
// #define ERR_NUMERIC_582(...) ("[numeric 582 - stub]")
// #define ERR_NUMERIC_583(...) ("[numeric 583 - stub]")
// #define ERR_NUMERIC_584(...) ("[numeric 584 - stub]")
// #define ERR_NUMERIC_585(...) ("[numeric 585 - stub]")
// #define ERR_NUMERIC_586(...) ("[numeric 586 - stub]")
// #define ERR_NUMERIC_587(...) ("[numeric 587 - stub]")
// #define ERR_NUMERIC_588(...) ("[numeric 588 - stub]")
// #define ERR_NUMERIC_589(...) ("[numeric 589 - stub]")
// #define ERR_NUMERIC_590(...) ("[numeric 590 - stub]")
// #define ERR_NUMERIC_591(...) ("[numeric 591 - stub]")
// #define ERR_NUMERIC_592(...) ("[numeric 592 - stub]")
// #define ERR_NUMERIC_593(...) ("[numeric 593 - stub]")
// #define ERR_NUMERIC_594(...) ("[numeric 594 - stub]")
// #define ERR_NUMERIC_595(...) ("[numeric 595 - stub]")
// #define ERR_NUMERIC_596(...) ("[numeric 596 - stub]")
// #define ERR_NUMERIC_597(...) ("[numeric 597 - stub]")
// #define ERR_NUMERIC_598(...) ("[numeric 598 - stub]")
// #define ERR_NUMERIC_599(...) ("[numeric 599 - stub]")
// #define RPL_NUMERIC_600(...) ("[numeric 600 - stub]")
// #define RPL_NUMERIC_601(...) ("[numeric 601 - stub]")
// #define RPL_NUMERIC_602(...) ("[numeric 602 - stub]")
// #define RPL_NUMERIC_603(...) ("[numeric 603 - stub]")
// #define RPL_NUMERIC_604(...) ("[numeric 604 - stub]")
// #define RPL_NUMERIC_605(...) ("[numeric 605 - stub]")
// #define RPL_NUMERIC_606(...) ("[numeric 606 - stub]")
// #define RPL_NUMERIC_607(...) ("[numeric 607 - stub]")
// #define RPL_NUMERIC_608(...) ("[numeric 608 - stub]")
// #define RPL_NUMERIC_609(...) ("[numeric 609 - stub]")
// #define RPL_NUMERIC_610(...) ("[numeric 610 - stub]")
// #define RPL_NUMERIC_611(...) ("[numeric 611 - stub]")
// #define RPL_NUMERIC_612(...) ("[numeric 612 - stub]")
// #define RPL_NUMERIC_613(...) ("[numeric 613 - stub]")
// #define RPL_NUMERIC_614(...) ("[numeric 614 - stub]")
// #define RPL_NUMERIC_615(...) ("[numeric 615 - stub]")
// #define RPL_NUMERIC_616(...) ("[numeric 616 - stub]")
// #define RPL_NUMERIC_617(...) ("[numeric 617 - stub]")
// #define RPL_NUMERIC_618(...) ("[numeric 618 - stub]")
// #define RPL_NUMERIC_619(...) ("[numeric 619 - stub]")
// #define RPL_NUMERIC_620(...) ("[numeric 620 - stub]")
// #define RPL_NUMERIC_621(...) ("[numeric 621 - stub]")
// #define RPL_NUMERIC_622(...) ("[numeric 622 - stub]")
// #define RPL_NUMERIC_623(...) ("[numeric 623 - stub]")
// #define RPL_NUMERIC_624(...) ("[numeric 624 - stub]")
// #define RPL_NUMERIC_625(...) ("[numeric 625 - stub]")
// #define RPL_NUMERIC_626(...) ("[numeric 626 - stub]")
// #define RPL_NUMERIC_627(...) ("[numeric 627 - stub]")
// #define RPL_NUMERIC_628(...) ("[numeric 628 - stub]")
// #define RPL_NUMERIC_629(...) ("[numeric 629 - stub]")
// #define RPL_NUMERIC_630(...) ("[numeric 630 - stub]")
// #define RPL_NUMERIC_631(...) ("[numeric 631 - stub]")
// #define RPL_NUMERIC_632(...) ("[numeric 632 - stub]")
// #define RPL_NUMERIC_633(...) ("[numeric 633 - stub]")
// #define RPL_NUMERIC_634(...) ("[numeric 634 - stub]")
// #define RPL_NUMERIC_635(...) ("[numeric 635 - stub]")
// #define RPL_NUMERIC_636(...) ("[numeric 636 - stub]")
// #define RPL_NUMERIC_637(...) ("[numeric 637 - stub]")
// #define RPL_NUMERIC_638(...) ("[numeric 638 - stub]")
// #define RPL_NUMERIC_639(...) ("[numeric 639 - stub]")
// #define RPL_NUMERIC_640(...) ("[numeric 640 - stub]")
// #define RPL_NUMERIC_641(...) ("[numeric 641 - stub]")
// #define RPL_NUMERIC_642(...) ("[numeric 642 - stub]")
// #define RPL_NUMERIC_643(...) ("[numeric 643 - stub]")
// #define RPL_NUMERIC_644(...) ("[numeric 644 - stub]")
// #define RPL_NUMERIC_645(...) ("[numeric 645 - stub]")
// #define RPL_NUMERIC_646(...) ("[numeric 646 - stub]")
// #define RPL_NUMERIC_647(...) ("[numeric 647 - stub]")
// #define RPL_NUMERIC_648(...) ("[numeric 648 - stub]")
// #define RPL_NUMERIC_649(...) ("[numeric 649 - stub]")
// #define RPL_NUMERIC_650(...) ("[numeric 650 - stub]")
// #define RPL_NUMERIC_651(...) ("[numeric 651 - stub]")
// #define RPL_NUMERIC_652(...) ("[numeric 652 - stub]")
// #define RPL_NUMERIC_653(...) ("[numeric 653 - stub]")
// #define RPL_NUMERIC_654(...) ("[numeric 654 - stub]")
// #define RPL_NUMERIC_655(...) ("[numeric 655 - stub]")
// #define RPL_NUMERIC_656(...) ("[numeric 656 - stub]")
// #define RPL_NUMERIC_657(...) ("[numeric 657 - stub]")
// #define RPL_NUMERIC_658(...) ("[numeric 658 - stub]")
// #define RPL_NUMERIC_659(...) ("[numeric 659 - stub]")
// #define RPL_NUMERIC_660(...) ("[numeric 660 - stub]")
// #define RPL_NUMERIC_661(...) ("[numeric 661 - stub]")
// #define RPL_NUMERIC_662(...) ("[numeric 662 - stub]")
// #define RPL_NUMERIC_663(...) ("[numeric 663 - stub]")
// #define RPL_NUMERIC_664(...) ("[numeric 664 - stub]")
// #define RPL_NUMERIC_665(...) ("[numeric 665 - stub]")
// #define RPL_NUMERIC_666(...) ("[numeric 666 - stub]")
// #define RPL_NUMERIC_667(...) ("[numeric 667 - stub]")
// #define RPL_NUMERIC_668(...) ("[numeric 668 - stub]")
// #define RPL_NUMERIC_669(...) ("[numeric 669 - stub]")
// #define RPL_NUMERIC_672(...) ("[numeric 672 - stub]")
// #define RPL_NUMERIC_673(...) ("[numeric 673 - stub]")
// #define RPL_NUMERIC_674(...) ("[numeric 674 - stub]")
// #define RPL_NUMERIC_675(...) ("[numeric 675 - stub]")
// #define RPL_NUMERIC_676(...) ("[numeric 676 - stub]")
// #define RPL_NUMERIC_677(...) ("[numeric 677 - stub]")
// #define RPL_NUMERIC_678(...) ("[numeric 678 - stub]")
// #define RPL_NUMERIC_679(...) ("[numeric 679 - stub]")
// #define RPL_NUMERIC_680(...) ("[numeric 680 - stub]")
// #define RPL_NUMERIC_681(...) ("[numeric 681 - stub]")
// #define RPL_NUMERIC_682(...) ("[numeric 682 - stub]")
// #define RPL_NUMERIC_683(...) ("[numeric 683 - stub]")
// #define RPL_NUMERIC_684(...) ("[numeric 684 - stub]")
// #define RPL_NUMERIC_685(...) ("[numeric 685 - stub]")
// #define RPL_NUMERIC_686(...) ("[numeric 686 - stub]")
// #define RPL_NUMERIC_687(...) ("[numeric 687 - stub]")
// #define RPL_NUMERIC_688(...) ("[numeric 688 - stub]")
// #define RPL_NUMERIC_689(...) ("[numeric 689 - stub]")
// #define RPL_NUMERIC_690(...) ("[numeric 690 - stub]")
// #define RPL_NUMERIC_692(...) ("[numeric 692 - stub]")
// #define RPL_NUMERIC_693(...) ("[numeric 693 - stub]")
// #define RPL_NUMERIC_694(...) ("[numeric 694 - stub]")
// #define RPL_NUMERIC_695(...) ("[numeric 695 - stub]")
// #define RPL_NUMERIC_697(...) ("[numeric 697 - stub]")
// #define RPL_NUMERIC_698(...) ("[numeric 698 - stub]")
// #define RPL_NUMERIC_699(...) ("[numeric 699 - stub]")
// #define RPL_NUMERIC_700(...) ("[numeric 700 - stub]")
// #define RPL_NUMERIC_701(...) ("[numeric 701 - stub]")
// #define RPL_NUMERIC_702(...) ("[numeric 702 - stub]")
// #define RPL_NUMERIC_703(...) ("[numeric 703 - stub]")
// #define RPL_NUMERIC_707(...) ("[numeric 707 - stub]")
// #define RPL_NUMERIC_708(...) ("[numeric 708 - stub]")
// #define RPL_NUMERIC_709(...) ("[numeric 709 - stub]")
// #define RPL_NUMERIC_710(...) ("[numeric 710 - stub]")
// #define RPL_NUMERIC_711(...) ("[numeric 711 - stub]")
// #define RPL_NUMERIC_712(...) ("[numeric 712 - stub]")
// #define RPL_NUMERIC_713(...) ("[numeric 713 - stub]")
// #define RPL_NUMERIC_714(...) ("[numeric 714 - stub]")
// #define RPL_NUMERIC_715(...) ("[numeric 715 - stub]")
// #define RPL_NUMERIC_716(...) ("[numeric 716 - stub]")
// #define RPL_NUMERIC_717(...) ("[numeric 717 - stub]")
// #define RPL_NUMERIC_718(...) ("[numeric 718 - stub]")
// #define RPL_NUMERIC_719(...) ("[numeric 719 - stub]")
// #define RPL_NUMERIC_720(...) ("[numeric 720 - stub]")
// #define RPL_NUMERIC_721(...) ("[numeric 721 - stub]")
// #define RPL_NUMERIC_722(...) ("[numeric 722 - stub]")
// #define RPL_NUMERIC_724(...) ("[numeric 724 - stub]")
// #define RPL_NUMERIC_725(...) ("[numeric 725 - stub]")
// #define RPL_NUMERIC_726(...) ("[numeric 726 - stub]")
// #define RPL_NUMERIC_727(...) ("[numeric 727 - stub]")
// #define RPL_NUMERIC_728(...) ("[numeric 728 - stub]")
// #define RPL_NUMERIC_729(...) ("[numeric 729 - stub]")
// #define RPL_NUMERIC_730(...) ("[numeric 730 - stub]")
// #define RPL_NUMERIC_731(...) ("[numeric 731 - stub]")
// #define RPL_NUMERIC_732(...) ("[numeric 732 - stub]")
// #define RPL_NUMERIC_733(...) ("[numeric 733 - stub]")
// #define RPL_NUMERIC_734(...) ("[numeric 734 - stub]")
// #define RPL_NUMERIC_735(...) ("[numeric 735 - stub]")
// #define RPL_NUMERIC_736(...) ("[numeric 736 - stub]")
// #define RPL_NUMERIC_737(...) ("[numeric 737 - stub]")
// #define RPL_NUMERIC_738(...) ("[numeric 738 - stub]")
// #define RPL_NUMERIC_739(...) ("[numeric 739 - stub]")
// #define RPL_NUMERIC_740(...) ("[numeric 740 - stub]")
// #define RPL_NUMERIC_741(...) ("[numeric 741 - stub]")
// #define RPL_NUMERIC_742(...) ("[numeric 742 - stub]")
// #define RPL_NUMERIC_743(...) ("[numeric 743 - stub]")
// #define RPL_NUMERIC_744(...) ("[numeric 744 - stub]")
// #define RPL_NUMERIC_745(...) ("[numeric 745 - stub]")
// #define RPL_NUMERIC_746(...) ("[numeric 746 - stub]")
// #define RPL_NUMERIC_747(...) ("[numeric 747 - stub]")
// #define RPL_NUMERIC_748(...) ("[numeric 748 - stub]")
// #define RPL_NUMERIC_749(...) ("[numeric 749 - stub]")
// #define RPL_NUMERIC_750(...) ("[numeric 750 - stub]")
// #define RPL_NUMERIC_751(...) ("[numeric 751 - stub]")
// #define RPL_NUMERIC_752(...) ("[numeric 752 - stub]")
// #define RPL_NUMERIC_753(...) ("[numeric 753 - stub]")
// #define RPL_NUMERIC_754(...) ("[numeric 754 - stub]")
// #define RPL_NUMERIC_755(...) ("[numeric 755 - stub]")
// #define RPL_NUMERIC_756(...) ("[numeric 756 - stub]")
// #define RPL_NUMERIC_757(...) ("[numeric 757 - stub]")
// #define RPL_NUMERIC_758(...) ("[numeric 758 - stub]")
// #define RPL_NUMERIC_759(...) ("[numeric 759 - stub]")
// #define RPL_NUMERIC_760(...) ("[numeric 760 - stub]")
// #define RPL_NUMERIC_761(...) ("[numeric 761 - stub]")
// #define RPL_NUMERIC_762(...) ("[numeric 762 - stub]")
// #define RPL_NUMERIC_763(...) ("[numeric 763 - stub]")
// #define RPL_NUMERIC_764(...) ("[numeric 764 - stub]")
// #define RPL_NUMERIC_765(...) ("[numeric 765 - stub]")
// #define RPL_NUMERIC_766(...) ("[numeric 766 - stub]")
// #define RPL_NUMERIC_767(...) ("[numeric 767 - stub]")
// #define RPL_NUMERIC_768(...) ("[numeric 768 - stub]")
// #define RPL_NUMERIC_769(...) ("[numeric 769 - stub]")
// #define RPL_NUMERIC_770(...) ("[numeric 770 - stub]")
// #define RPL_NUMERIC_771(...) ("[numeric 771 - stub]")
// #define RPL_NUMERIC_772(...) ("[numeric 772 - stub]")
// #define RPL_NUMERIC_773(...) ("[numeric 773 - stub]")
// #define RPL_NUMERIC_774(...) ("[numeric 774 - stub]")
// #define RPL_NUMERIC_775(...) ("[numeric 775 - stub]")
// #define RPL_NUMERIC_776(...) ("[numeric 776 - stub]")
// #define RPL_NUMERIC_777(...) ("[numeric 777 - stub]")
// #define RPL_NUMERIC_778(...) ("[numeric 778 - stub]")
// #define RPL_NUMERIC_779(...) ("[numeric 779 - stub]")
// #define RPL_NUMERIC_780(...) ("[numeric 780 - stub]")
// #define RPL_NUMERIC_781(...) ("[numeric 781 - stub]")
// #define RPL_NUMERIC_782(...) ("[numeric 782 - stub]")
// #define RPL_NUMERIC_783(...) ("[numeric 783 - stub]")
// #define RPL_NUMERIC_784(...) ("[numeric 784 - stub]")
// #define RPL_NUMERIC_785(...) ("[numeric 785 - stub]")
// #define RPL_NUMERIC_786(...) ("[numeric 786 - stub]")
// #define RPL_NUMERIC_787(...) ("[numeric 787 - stub]")
// #define RPL_NUMERIC_788(...) ("[numeric 788 - stub]")
// #define RPL_NUMERIC_789(...) ("[numeric 789 - stub]")
// #define RPL_NUMERIC_790(...) ("[numeric 790 - stub]")
// #define RPL_NUMERIC_791(...) ("[numeric 791 - stub]")
// #define RPL_NUMERIC_792(...) ("[numeric 792 - stub]")
// #define RPL_NUMERIC_793(...) ("[numeric 793 - stub]")
// #define RPL_NUMERIC_794(...) ("[numeric 794 - stub]")
// #define RPL_NUMERIC_795(...) ("[numeric 795 - stub]")
// #define RPL_NUMERIC_796(...) ("[numeric 796 - stub]")
// #define RPL_NUMERIC_797(...) ("[numeric 797 - stub]")
// #define RPL_NUMERIC_798(...) ("[numeric 798 - stub]")
// #define RPL_NUMERIC_799(...) ("[numeric 799 - stub]")
// #define RPL_NUMERIC_800(...) ("[numeric 800 - stub]")
// #define RPL_NUMERIC_801(...) ("[numeric 801 - stub]")
// #define RPL_NUMERIC_802(...) ("[numeric 802 - stub]")
// #define RPL_NUMERIC_803(...) ("[numeric 803 - stub]")
// #define RPL_NUMERIC_804(...) ("[numeric 804 - stub]")
// #define RPL_NUMERIC_805(...) ("[numeric 805 - stub]")
// #define RPL_NUMERIC_806(...) ("[numeric 806 - stub]")
// #define RPL_NUMERIC_807(...) ("[numeric 807 - stub]")
// #define RPL_NUMERIC_808(...) ("[numeric 808 - stub]")
// #define RPL_NUMERIC_809(...) ("[numeric 809 - stub]")
// #define RPL_NUMERIC_810(...) ("[numeric 810 - stub]")
// #define RPL_NUMERIC_811(...) ("[numeric 811 - stub]")
// #define RPL_NUMERIC_812(...) ("[numeric 812 - stub]")
// #define RPL_NUMERIC_813(...) ("[numeric 813 - stub]")
// #define RPL_NUMERIC_814(...) ("[numeric 814 - stub]")
// #define RPL_NUMERIC_815(...) ("[numeric 815 - stub]")
// #define RPL_NUMERIC_816(...) ("[numeric 816 - stub]")
// #define RPL_NUMERIC_817(...) ("[numeric 817 - stub]")
// #define RPL_NUMERIC_818(...) ("[numeric 818 - stub]")
// #define RPL_NUMERIC_819(...) ("[numeric 819 - stub]")
// #define RPL_NUMERIC_820(...) ("[numeric 820 - stub]")
// #define RPL_NUMERIC_821(...) ("[numeric 821 - stub]")
// #define RPL_NUMERIC_822(...) ("[numeric 822 - stub]")
// #define RPL_NUMERIC_823(...) ("[numeric 823 - stub]")
// #define RPL_NUMERIC_824(...) ("[numeric 824 - stub]")
// #define RPL_NUMERIC_825(...) ("[numeric 825 - stub]")
// #define RPL_NUMERIC_826(...) ("[numeric 826 - stub]")
// #define RPL_NUMERIC_827(...) ("[numeric 827 - stub]")
// #define RPL_NUMERIC_828(...) ("[numeric 828 - stub]")
// #define RPL_NUMERIC_829(...) ("[numeric 829 - stub]")
// #define RPL_NUMERIC_830(...) ("[numeric 830 - stub]")
// #define RPL_NUMERIC_831(...) ("[numeric 831 - stub]")
// #define RPL_NUMERIC_832(...) ("[numeric 832 - stub]")
// #define RPL_NUMERIC_833(...) ("[numeric 833 - stub]")
// #define RPL_NUMERIC_834(...) ("[numeric 834 - stub]")
// #define RPL_NUMERIC_835(...) ("[numeric 835 - stub]")
// #define RPL_NUMERIC_836(...) ("[numeric 836 - stub]")
// #define RPL_NUMERIC_837(...) ("[numeric 837 - stub]")
// #define RPL_NUMERIC_838(...) ("[numeric 838 - stub]")
// #define RPL_NUMERIC_839(...) ("[numeric 839 - stub]")
// #define RPL_NUMERIC_840(...) ("[numeric 840 - stub]")
// #define RPL_NUMERIC_841(...) ("[numeric 841 - stub]")
// #define RPL_NUMERIC_842(...) ("[numeric 842 - stub]")
// #define RPL_NUMERIC_843(...) ("[numeric 843 - stub]")
// #define RPL_NUMERIC_844(...) ("[numeric 844 - stub]")
// #define RPL_NUMERIC_845(...) ("[numeric 845 - stub]")
// #define RPL_NUMERIC_846(...) ("[numeric 846 - stub]")
// #define RPL_NUMERIC_847(...) ("[numeric 847 - stub]")
// #define RPL_NUMERIC_848(...) ("[numeric 848 - stub]")
// #define RPL_NUMERIC_849(...) ("[numeric 849 - stub]")
// #define RPL_NUMERIC_850(...) ("[numeric 850 - stub]")
// #define RPL_NUMERIC_851(...) ("[numeric 851 - stub]")
// #define RPL_NUMERIC_852(...) ("[numeric 852 - stub]")
// #define RPL_NUMERIC_853(...) ("[numeric 853 - stub]")
// #define RPL_NUMERIC_854(...) ("[numeric 854 - stub]")
// #define RPL_NUMERIC_855(...) ("[numeric 855 - stub]")
// #define RPL_NUMERIC_856(...) ("[numeric 856 - stub]")
// #define RPL_NUMERIC_857(...) ("[numeric 857 - stub]")
// #define RPL_NUMERIC_858(...) ("[numeric 858 - stub]")
// #define RPL_NUMERIC_859(...) ("[numeric 859 - stub]")
// #define RPL_NUMERIC_860(...) ("[numeric 860 - stub]")
// #define RPL_NUMERIC_861(...) ("[numeric 861 - stub]")
// #define RPL_NUMERIC_862(...) ("[numeric 862 - stub]")
// #define RPL_NUMERIC_863(...) ("[numeric 863 - stub]")
// #define RPL_NUMERIC_864(...) ("[numeric 864 - stub]")
// #define RPL_NUMERIC_865(...) ("[numeric 865 - stub]")
// #define RPL_NUMERIC_866(...) ("[numeric 866 - stub]")
// #define RPL_NUMERIC_867(...) ("[numeric 867 - stub]")
// #define RPL_NUMERIC_868(...) ("[numeric 868 - stub]")
// #define RPL_NUMERIC_869(...) ("[numeric 869 - stub]")
// #define RPL_NUMERIC_870(...) ("[numeric 870 - stub]")
// #define RPL_NUMERIC_871(...) ("[numeric 871 - stub]")
// #define RPL_NUMERIC_872(...) ("[numeric 872 - stub]")
// #define RPL_NUMERIC_873(...) ("[numeric 873 - stub]")
// #define RPL_NUMERIC_874(...) ("[numeric 874 - stub]")
// #define RPL_NUMERIC_875(...) ("[numeric 875 - stub]")
// #define RPL_NUMERIC_876(...) ("[numeric 876 - stub]")
// #define RPL_NUMERIC_877(...) ("[numeric 877 - stub]")
// #define RPL_NUMERIC_878(...) ("[numeric 878 - stub]")
// #define RPL_NUMERIC_879(...) ("[numeric 879 - stub]")
// #define RPL_NUMERIC_880(...) ("[numeric 880 - stub]")
// #define RPL_NUMERIC_881(...) ("[numeric 881 - stub]")
// #define RPL_NUMERIC_882(...) ("[numeric 882 - stub]")
// #define RPL_NUMERIC_883(...) ("[numeric 883 - stub]")
// #define RPL_NUMERIC_884(...) ("[numeric 884 - stub]")
// #define RPL_NUMERIC_885(...) ("[numeric 885 - stub]")
// #define RPL_NUMERIC_886(...) ("[numeric 886 - stub]")
// #define RPL_NUMERIC_887(...) ("[numeric 887 - stub]")
// #define RPL_NUMERIC_888(...) ("[numeric 888 - stub]")
// #define RPL_NUMERIC_889(...) ("[numeric 889 - stub]")
// #define RPL_NUMERIC_890(...) ("[numeric 890 - stub]")
// #define RPL_NUMERIC_891(...) ("[numeric 891 - stub]")
// #define RPL_NUMERIC_892(...) ("[numeric 892 - stub]")
// #define RPL_NUMERIC_893(...) ("[numeric 893 - stub]")
// #define RPL_NUMERIC_894(...) ("[numeric 894 - stub]")
// #define RPL_NUMERIC_895(...) ("[numeric 895 - stub]")
// #define RPL_NUMERIC_896(...) ("[numeric 896 - stub]")
// #define RPL_NUMERIC_897(...) ("[numeric 897 - stub]")
// #define RPL_NUMERIC_898(...) ("[numeric 898 - stub]")
// #define RPL_NUMERIC_899(...) ("[numeric 899 - stub]")
