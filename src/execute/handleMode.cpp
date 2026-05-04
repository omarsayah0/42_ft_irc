#include "Includes.hpp"
#include <sstream>

void handleMode(Server &server, int clientFd, const Command &cmd)
{
	Client &client = server.getClient(clientFd);

	if (cmd.params.empty())
	{
		server.sendReply(clientFd, ERR_NEEDMOREPARAMS, "MODE", ERR_NEEDMOREPARAMS_MSG);
		return;
	}

	std::string target = cmd.params[0];
	if (target[0] != '#' && target[0] != '&')
		return; // We only handle channel modes

	if (!server.hasChannel(target))
	{
		server.sendReply(clientFd, ERR_NOSUCHCHANNEL, target, ERR_NOSUCHCHANNEL_MSG);
		return;
	}

	Channel &channel = server.getChannel(target);

	// Viewing modes
	if (cmd.params.size() == 1)
	{
		std::string modes = "+";
		if (channel.isInviteOnly()) modes += "i";
		if (channel.isTopicRestricted()) modes += "t";
		if (!channel.getKey().empty()) modes += "k";
		if (channel.getUserLimit() > 0) modes += "l";
		server.sendReply(clientFd, RPL_CHANNELMODEIS, target, modes);
		return;
	}

	// Setting modes
	if (!channel.isOperator(clientFd))
	{
		server.sendReply(clientFd, ERR_CHANOPRIVSNEEDED, target, ERR_CHANOPRIVSNEEDED_MSG);
		return;
	}

	std::string modeString = cmd.params[1];
	size_t paramIdx = 2;
	bool adding = true;
	std::string appliedModes = "";
	std::string appliedParams = "";

	for (size_t i = 0; i < modeString.length(); i++)
	{
		char c = modeString[i];
		if (c == '+') { adding = true; appliedModes += "+"; continue; }
		if (c == '-') { adding = false; appliedModes += "-"; continue; }

		if (c == 'i')
		{
			channel.setInviteOnly(adding);
			appliedModes += "i";
		}
		else if (c == 't')
		{
			channel.setTopicRestricted(adding);
			appliedModes += "t";
		}
		else if (c == 'k')
		{
			if (adding && paramIdx < cmd.params.size())
			{
				channel.setKey(cmd.params[paramIdx]);
				appliedModes += "k";
				appliedParams += " " + cmd.params[paramIdx];
				paramIdx++;
			}
			else if (!adding)
			{
				channel.setKey("");
				appliedModes += "k";
			}
		}
		else if (c == 'l')
		{
			if (adding && paramIdx < cmd.params.size())
			{
				channel.setUserLimit(atoi(cmd.params[paramIdx].c_str()));
				appliedModes += "l";
				appliedParams += " " + cmd.params[paramIdx];
				paramIdx++;
			}
			else if (!adding)
			{
				channel.setUserLimit(0);
				appliedModes += "l";
			}
		}
		else if (c == 'o')
		{
			if (paramIdx < cmd.params.size())
			{
				std::string targetNick = cmd.params[paramIdx];
				int targetFd = server.getClientFd(targetNick);
				if (targetFd != -1 && channel.hasClient(targetFd))
				{
					if (adding) channel.addOperator(targetFd);
					else channel.removeOperator(targetFd);
					appliedModes += "o";
					appliedParams += " " + targetNick;
				}
				paramIdx++;
			}
		}
	}

	if (!appliedModes.empty())
	{
		std::string modeMsg = client.getPrefix() + " MODE " + target + " " + appliedModes + appliedParams + "\r\n";
		server.broadcastToChannel(-1, modeMsg, channel);
	}
}
