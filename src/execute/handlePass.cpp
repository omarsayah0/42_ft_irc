#include "Includes.hpp"

void handlePass(Server& server, Client& client, const Command& cmd)
{
	if (client.isAuthenticated())
	{
		server.sendReply(client.getFd(), ERR_ALREADYREGISTERED, "", ERR_ALREADYREGISTERED_MSG);
		return;
	}
	if (cmd.params.empty())
	{
		server.sendReply(client.getFd(), ERR_NEEDMOREPARAMS, "PASS", ERR_NEEDMOREPARAMS_MSG);
		return;
	}
	std::string password = cmd.params[0];
	if (password == server.getPassword())
		client.setAuthenticated(true);
	else
		server.sendReply(client.getFd(), ERR_PASSWDMISMATCH, "", ERR_PASSWDMISMATCH_MSG);
}
