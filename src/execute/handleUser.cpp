#include "Includes.hpp"


void handleUser(Server& server, Client& client, const Command& cmd)
{
	if (!client.isAuthenticated())
	{
		server.sendReply(client.getFd(), ERR_NOTREGISTERED, "", ERR_NOTREGISTERED_MSG);
		return;
	}
	if (client.isRegistered())
	{
		server.sendReply(client.getFd(), ERR_ALREADYREGISTERED, "", ERR_ALREADYREGISTERED_MSG);
		return;
	}
	if (cmd.params.empty())
	{
		server.sendReply(client.getFd(), ERR_NEEDMOREPARAMS, "USER", ERR_NEEDMOREPARAMS_MSG);
		return;
	}
	client.setUsername(cmd.params[0]);
	if (!client.getNickname().empty())
	{
		client.setRegistered(true);
		sendWelcome(server, client);
	}
}