#include "Includes.hpp"

void handlePing(Server &server, int clientFd, const Command &cmd)
{
	std::string token = "";
	if (!cmd.params.empty())
		token = cmd.params[0];
	else if (!cmd.trailing.empty())
		token = cmd.trailing;

	if (token.empty())
	{
		server.sendReply(clientFd, ERR_NEEDMOREPARAMS, "PING", ERR_NEEDMOREPARAMS_MSG);
		return;
	}

	// Minimal PONG format is most compatible: PONG <server_name> :<token>
	server.sendToClient(clientFd, "PONG ircserv :" + token + "\r\n");
}
