#ifndef INCLUDES_HPP
# define INCLUDES_HPP
#include <cstdlib>
#include "Command.hpp"
#include "Client.hpp"
#include "Channel.hpp"
#include "CommandExecutor.hpp"
#include "Server.hpp"

// ========================================== //
//        IRC NUMERIC REPLY CODES             //
// ========================================== //

// --- Connection & Registration --- //
# define RPL_WELCOME			"001"
# define RPL_YOURHOST			"002"
# define RPL_CREATED			"003"
# define RPL_MYINFO				"004"

# define RPL_WELCOME_MSG		":Welcome to the IRC Network "
# define RPL_YOURHOST_MSG		":Your host is ircserv, running version 1.0"
# define RPL_CREATED_MSG		":This server was created today"
# define RPL_MYINFO_MSG			"ircserv 1.0 o itkol"

// --- Channel Replies --- //
# define RPL_CHANNELMODEIS		"324"
# define RPL_NOTOPIC			"331"
# define RPL_TOPIC				"332"
# define RPL_INVITING			"341"
# define RPL_NAMREPLY			"353"
# define RPL_ENDOFNAMES			"366"

# define RPL_NOTOPIC_MSG		":No topic is set"
# define RPL_ENDOFNAMES_MSG		":End of /NAMES list"

// --- Error Replies --- //

// General
# define ERR_UNKNOWNCOMMAND		"421"
# define ERR_UNKNOWNCOMMAND_MSG	":Unknown command"

// Nick errors
# define ERR_NONICKNAMEGIVEN	"431"
# define ERR_ERRONEUSNICKNAME	"432"
# define ERR_NICKNAMEINUSE		"433"

# define ERR_NONICKNAMEGIVEN_MSG	":No nickname given"
# define ERR_ERRONEUSNICKNAME_MSG	":Erroneous nickname"
# define ERR_NICKNAMEINUSE_MSG		":Nickname is already in use"

// Channel errors
# define ERR_NOSUCHNICK			"401"
# define ERR_NOSUCHCHANNEL		"403"
# define ERR_CANNOTSENDTOCHAN	"404"
# define ERR_USERNOTINCHANNEL	"441"
# define ERR_NOTONCHANNEL		"442"
# define ERR_USERONCHANNEL		"443"
# define ERR_CHANOPRIVSNEEDED	"482"

# define ERR_NOSUCHNICK_MSG			":No such nick/channel"
# define ERR_NOSUCHCHANNEL_MSG		":No such channel"
# define ERR_CANNOTSENDTOCHAN_MSG	":Cannot send to channel"
# define ERR_USERNOTINCHANNEL_MSG	":They aren't on that channel"
# define ERR_NOTONCHANNEL_MSG		":You're not on that channel"
# define ERR_USERONCHANNEL_MSG		":is already on channel"
# define ERR_CHANOPRIVSNEEDED_MSG	":You're not channel operator"

// Registration errors
# define ERR_NOTREGISTERED		"451"
# define ERR_NEEDMOREPARAMS		"461"
# define ERR_ALREADYREGISTERED	"462"
# define ERR_PASSWDMISMATCH		"464"

# define ERR_NOTREGISTERED_MSG		":You have not registered"
# define ERR_NEEDMOREPARAMS_MSG		":Not enough parameters"
# define ERR_ALREADYREGISTERED_MSG	":You may not reregister"
# define ERR_PASSWDMISMATCH_MSG		":Password incorrect"

// Mode errors
# define ERR_UNKNOWNMODE		"472"
# define ERR_KEYSET				"467"

# define ERR_UNKNOWNMODE_MSG	":is unknown mode char to me"
# define ERR_KEYSET_MSG			":Channel key already set"

// Channel join restrictions
# define ERR_CHANNELISFULL		"471"
# define ERR_INVITEONLYCHAN		"473"
# define ERR_BADCHANNELKEY		"475"

# define ERR_CHANNELISFULL_MSG		":Cannot join channel (+l)"
# define ERR_INVITEONLYCHAN_MSG		":Cannot join channel (+i)"
# define ERR_BADCHANNELKEY_MSG		":Cannot join channel (+k)"

// Messaging errors
# define ERR_NORECIPIENT		"411"
# define ERR_NOTEXTTOSEND		"412"

# define ERR_NORECIPIENT_MSG	":No recipient given"
# define ERR_NOTEXTTOSEND_MSG	":No text to send"

// ========================================== //

void parseCommand(const std::string& command, Client &client, Server &server, size_t &pollIndex);
std::vector<std::string> split(const std::string &s, char delimiter);
void sendWelcome(Server &server, Client &client);
void sendNames(Server &server, int clientFd, Channel &channel);

extern bool g_signal;
void signalHandler(int signum);

#endif
