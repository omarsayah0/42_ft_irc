#include "Includes.hpp"

void handleTopic(Server &server, int clientFd, const Command &cmd)
{
	Client &client = server.getClient(clientFd);

	if (cmd.params.empty())
	{
		server.sendReply(clientFd, ERR_NEEDMOREPARAMS, "TOPIC", ERR_NEEDMOREPARAMS_MSG);
		return;
	}

	std::string channelName = cmd.params[0];
	if (!server.hasChannel(channelName))
	{
		server.sendReply(clientFd, ERR_NOSUCHCHANNEL, channelName, ERR_NOSUCHCHANNEL_MSG);
		return;
	}

	Channel &channel = server.getChannel(channelName);

	// Case 1: Viewing topic
	if (cmd.trailing.empty() && cmd.params.size() == 1)
	{
		if (channel.getTopic().empty())
			server.sendReply(clientFd, RPL_NOTOPIC, channelName, RPL_NOTOPIC_MSG);
		else
			server.sendReply(clientFd, RPL_TOPIC, channelName, ":" + channel.getTopic());
		return;
	}

	// Case 2: Setting topic
	if (!channel.hasClient(clientFd))
	{
		server.sendReply(clientFd, ERR_NOTONCHANNEL, channelName, ERR_NOTONCHANNEL_MSG);
		return;
	}

	if (channel.isTopicRestricted() && !channel.isOperator(clientFd))
	{
		server.sendReply(clientFd, ERR_CHANOPRIVSNEEDED, channelName, ERR_CHANOPRIVSNEEDED_MSG);
		return;
	}

	channel.setTopic(cmd.trailing);
	std::string topicMsg = client.getPrefix() + " TOPIC " + channelName + " :" + cmd.trailing + "\r\n";
	server.broadcastToChannel(-1, topicMsg, channel);
}
