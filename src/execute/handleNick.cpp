#include "Includes.hpp"
#include <cctype>

bool isValidNick(const std::string &nick) {
	if (nick.empty() || std::isdigit(nick[0]))
		return false;
	for (size_t i = 0; i < nick.length(); ++i) {
		if (!std::isalnum(nick[i]) && nick[i] != '_' && nick[i] != '-')
			return false;
	}
	return true;
}

void handleNick(Server &server, Client &client, const Command &cmd) {
	if (!client.isAuthenticated())
	{
		server.sendReply(client.getFd(), ERR_NOTREGISTERED, "", ERR_NOTREGISTERED_MSG);
		return;
	}
	if (cmd.params.empty() || cmd.params[0].empty())
	{
		server.sendReply(client.getFd(), ERR_NONICKNAMEGIVEN, "", ERR_NONICKNAMEGIVEN_MSG);
		return;
	}
	std::string newNick = cmd.params[0];
	if (!isValidNick(newNick))
	{
		server.sendReply(client.getFd(), ERR_ERRONEUSNICKNAME, newNick, ERR_ERRONEUSNICKNAME_MSG);
		return;
	}
	if (client.getNickname() == newNick)
		return;
	if (server.hasClient(newNick))
	{
		server.sendReply(client.getFd(), ERR_NICKNAMEINUSE, newNick, ERR_NICKNAMEINUSE_MSG);
		return;
	}
	if (client.isRegistered())
	{
		std::string nickMsg = client.getPrefix() + " NICK :" + newNick + "\r\n";
		server.sendToClient(client.getFd(), nickMsg);
		std::map<std::string, Channel>& channels = server.getChannels();
		for (std::map<std::string, Channel>::iterator it = channels.begin(); it != channels.end(); ++it)
		{
			if (it->second.hasClient(client.getFd()))
				server.broadcastToChannel(client.getFd(), nickMsg, it->second);
		}
	}
	client.setNickname(newNick);
	if (!client.isRegistered() && !client.getUsername().empty())
	{
		client.setRegistered(true);
		sendWelcome(server, client);
	}
}