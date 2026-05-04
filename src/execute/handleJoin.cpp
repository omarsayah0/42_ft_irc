#include "Includes.hpp"

void handleJoin(Server& server, int clientFd, const Command& cmd)
{
	Client& client = server.getClient(clientFd);
	std::string prefix = client.getPrefix();

	if (cmd.params.empty())
	{
		server.sendReply(clientFd, ERR_NEEDMOREPARAMS, "JOIN", ERR_NEEDMOREPARAMS_MSG);
		return;
	}

	std::vector<std::string> channels = split(cmd.params[0], ',');
	std::vector<std::string> keys = (cmd.params.size() > 1) ? split(cmd.params[1], ',') : std::vector<std::string>();

	for (size_t i = 0; i < channels.size(); i++)
	{
		std::string channelName = channels[i];
		std::string key = (i < keys.size()) ? keys[i] : "";

		if (channelName.empty() || channelName[0] != '#')
		{
			server.sendReply(clientFd, ERR_NOSUCHCHANNEL, channelName, ERR_NOSUCHCHANNEL_MSG);
			continue;
		}

		if (!server.hasChannel(channelName))
			server.addChannel(channelName);

		Channel& channel = server.getChannel(channelName);

		if (channel.hasClient(clientFd))
			continue;

		// +i invite-only check
		if (channel.isInviteOnly() && !channel.isInvited(clientFd))
		{
			server.sendReply(clientFd, ERR_INVITEONLYCHAN, channelName, ERR_INVITEONLYCHAN_MSG);
			continue;
		}

		// +k channel key check
		if (!channel.getKey().empty() && key != channel.getKey())
		{
			server.sendReply(clientFd, ERR_BADCHANNELKEY, channelName, ERR_BADCHANNELKEY_MSG);
			continue;
		}

		// +l user limit check
		if (channel.getUserLimit() > 0 && channel.getClients().size() >= channel.getUserLimit())
		{
			server.sendReply(clientFd, ERR_CHANNELISFULL, channelName, ERR_CHANNELISFULL_MSG);
			continue;
		}

		bool first_user = channel.isEmpty();
		if (first_user)
			channel.addOperator(clientFd);
		channel.addMember(clientFd);
		channel.removeInvited(clientFd);

		std::string joinMsg = prefix + " JOIN " + channelName + "\r\n";
		server.broadcastToChannel(-1, joinMsg, channel);

		// RPL_TOPIC
		if (!channel.getTopic().empty())
			server.sendReply(clientFd, RPL_TOPIC, channelName, ":" + channel.getTopic());
		else
			server.sendReply(clientFd, RPL_NOTOPIC, channelName, RPL_NOTOPIC_MSG);

		// RPL_NAMREPLY & RPL_ENDOFNAMES
		sendNames(server, clientFd, channel);
	}
}