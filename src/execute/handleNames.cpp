#include "Includes.hpp"

void sendNames(Server &server, int clientFd, Channel &channel)
{
	std::string channelName = channel.getName();
	
	std::string namesList;
	const std::set<int>& members = channel.getClients();
	for (std::set<int>::const_iterator it = members.begin(); it != members.end(); ++it)
	{
		if (!namesList.empty()) namesList += " ";
		if (channel.isOperator(*it)) namesList += "@";
		namesList += server.getClient(*it).getNickname();
	}
	
	server.sendReply(clientFd, RPL_NAMREPLY, "= " + channelName, ":" + namesList);
	server.sendReply(clientFd, RPL_ENDOFNAMES, channelName, RPL_ENDOFNAMES_MSG);
}

void handleNames(Server &server, int clientFd, const Command &cmd)
{
	if (cmd.params.empty())
		return; // We only support channel-specific NAMES for now

	std::vector<std::string> channels = split(cmd.params[0], ',');
	for (size_t i = 0; i < channels.size(); i++)
	{
		if (server.hasChannel(channels[i]))
			sendNames(server, clientFd, server.getChannel(channels[i]));
	}
}
