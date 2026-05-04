#include "Includes.hpp"

void handleKick(Server &server, int clientFd, const Command &cmd)
{
	Client &client = server.getClient(clientFd);

	if (cmd.params.size() < 2)
	{
		server.sendReply(clientFd, ERR_NEEDMOREPARAMS, "KICK", ERR_NEEDMOREPARAMS_MSG);
		return;
	}

	std::string channelName = cmd.params[0];
	std::vector<std::string> usersToKick = split(cmd.params[1], ',');

	if (!server.hasChannel(channelName))
	{
		server.sendReply(clientFd, ERR_NOSUCHCHANNEL, channelName, ERR_NOSUCHCHANNEL_MSG);
		return;
	}

	Channel &channel = server.getChannel(channelName);
	if (!channel.hasClient(clientFd))
	{
		server.sendReply(clientFd, ERR_NOTONCHANNEL, channelName, ERR_NOTONCHANNEL_MSG);
		return;
	}

	if (!channel.isOperator(clientFd))
	{
		server.sendReply(clientFd, ERR_CHANOPRIVSNEEDED, channelName, ERR_CHANOPRIVSNEEDED_MSG);
		return;
	}

	for (size_t i = 0; i < usersToKick.size(); i++)
	{
		std::string targetNick = usersToKick[i];
		int targetFd = server.getClientFd(targetNick);

		if (targetFd == -1 || !channel.hasClient(targetFd))
		{
			server.sendReply(clientFd, ERR_USERNOTINCHANNEL, targetNick + " " + channelName, ERR_USERNOTINCHANNEL_MSG);
			continue;
		}

		std::string reason = cmd.trailing.empty() ? client.getNickname() : cmd.trailing;
		std::string kickMsg = client.getPrefix() + " KICK " + channelName + " " + targetNick + " :" + reason + "\r\n";
		
		server.broadcastToChannel(-1, kickMsg, channel);
		channel.removeMember(targetFd);
		channel.removeOperator(targetFd);
	}
}