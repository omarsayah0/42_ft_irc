#include "Includes.hpp"

void handlePrivmsg(Server& server, int clientFd, const Command& cmd)
{
	Client& client = server.getClient(clientFd);
	std::string prefix = client.getPrefix();

	if (cmd.params.empty())
	{
		server.sendReply(clientFd, ERR_NORECIPIENT, "", std::string(ERR_NORECIPIENT_MSG) + " (PRIVMSG)");
		return;
	}

	std::string target = cmd.params[0];

	if (cmd.trailing.empty())
	{
		server.sendReply(clientFd, ERR_NOTEXTTOSEND, "", ERR_NOTEXTTOSEND_MSG);
		return;
	}

	std::string message = cmd.trailing;
	std::string fullMsg = prefix + " PRIVMSG " + target + " :" + message + "\r\n";

	if (target[0] == '#')
	{
		if (!server.hasChannel(target))
		{
			server.sendReply(clientFd, ERR_NOSUCHNICK, target, ERR_NOSUCHNICK_MSG);
			return;
		}
		Channel& channel = server.getChannel(target);

		if (!channel.hasClient(clientFd))
		{
			server.sendReply(clientFd, ERR_CANNOTSENDTOCHAN, target, ERR_CANNOTSENDTOCHAN_MSG);
			return;
		}

		server.broadcastToChannel(clientFd, fullMsg, channel);
	}
	else
	{
		if (!server.hasClient(target))
		{
			server.sendReply(clientFd, ERR_NOSUCHNICK, target, ERR_NOSUCHNICK_MSG);
			return;
		}
		int targetFd = server.getClientFd(target);
		server.sendToClient(targetFd, fullMsg);
	}
}
