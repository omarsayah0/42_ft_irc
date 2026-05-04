#include "Includes.hpp"

void handlePart(Server &server, int clientFd, const Command &cmd)
{
	if (cmd.params.empty())
	{
		server.sendReply(clientFd, ERR_NEEDMOREPARAMS, "PART", ERR_NEEDMOREPARAMS_MSG);
		return;
	}

	std::vector<std::string> channelsToPart = split(cmd.params[0], ',');
	std::string reason = cmd.trailing.empty() ? "Leaving" : cmd.trailing;
	Client &client = server.getClient(clientFd);

	for (size_t i = 0; i < channelsToPart.size(); i++)
	{
		std::string channelName = channelsToPart[i];
		
		if (!server.hasChannel(channelName))
		{
			server.sendReply(clientFd, ERR_NOSUCHCHANNEL, channelName, ERR_NOSUCHCHANNEL_MSG);
			continue;
		}

		Channel &channel = server.getChannel(channelName);
		if (!channel.hasClient(clientFd))
		{
			server.sendReply(clientFd, ERR_NOTONCHANNEL, channelName, ERR_NOTONCHANNEL_MSG);
			continue;
		}

		std::string partMsg = client.getPrefix() + " PART " + channelName + " :" + reason + "\r\n";
		server.broadcastToChannel(-1, partMsg, channel);

		channel.removeMember(clientFd);
		channel.removeOperator(clientFd);

		if (channel.isEmpty())
			server.removeChannel(channelName);
	}
}
