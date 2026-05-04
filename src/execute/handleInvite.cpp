#include "Includes.hpp"

void handleInvite(Server &server, int clientFd, const Command &cmd)
{
	Client &client = server.getClient(clientFd);

	if (cmd.params.size() < 2)
	{
		server.sendReply(clientFd, ERR_NEEDMOREPARAMS, "INVITE", ERR_NEEDMOREPARAMS_MSG);
		return;
	}

	std::string targetNick = cmd.params[0];
	std::string channelName = cmd.params[1];

	int targetFd = server.getClientFd(targetNick);
	if (targetFd == -1)
	{
		server.sendReply(clientFd, ERR_NOSUCHNICK, targetNick, ERR_NOSUCHNICK_MSG);
		return;
	}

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

	if (channel.hasClient(targetFd))
	{
		server.sendReply(clientFd, ERR_USERONCHANNEL, targetNick + " " + channelName, ERR_USERONCHANNEL_MSG);
		return;
	}

	if (channel.isInviteOnly() && !channel.isOperator(clientFd))
	{
		server.sendReply(clientFd, ERR_CHANOPRIVSNEEDED, channelName, ERR_CHANOPRIVSNEEDED_MSG);
		return;
	}

	channel.addInvited(targetFd);
	server.sendReply(clientFd, RPL_INVITING, targetNick, channelName);
	
	std::string inviteMsg = client.getPrefix() + " INVITE " + targetNick + " :" + channelName + "\r\n";
	server.sendToClient(targetFd, inviteMsg);
}
