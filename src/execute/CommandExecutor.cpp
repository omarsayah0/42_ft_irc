#include "Includes.hpp"

CommandExecutor::CommandExecutor(Server &server) : server(server) {}

CommandExecutor::~CommandExecutor() {}

void CommandExecutor::execute(Client &client, const Command &cmd, size_t &pollIndex) {

	if (!cmd.valid)
		return;
	if (cmd.name == "CAP")
		return;
	else if (cmd.name == "PASS")
		handlePass(server, client, cmd);
	else if (cmd.name == "NICK")
		handleNick(server, client, cmd);
	else if (cmd.name == "USER")
		handleUser(server, client, cmd);
	else if (!client.isRegistered())
	{
		server.sendReply(client.getFd(), ERR_NOTREGISTERED, "", ERR_NOTREGISTERED_MSG);
		return;
	}
	else if (cmd.name == "JOIN")
		handleJoin(server, client.getFd(), cmd);
	else if (cmd.name == "PRIVMSG")
		handlePrivmsg(server, client.getFd(), cmd);
	else if (cmd.name == "KICK")
		handleKick(server, client.getFd(), cmd);
	else if (cmd.name == "INVITE")
		handleInvite(server, client.getFd(), cmd);
	else if (cmd.name == "TOPIC")
		handleTopic(server, client.getFd(), cmd);
	else if (cmd.name == "MODE")
		handleMode(server, client.getFd(), cmd);
	else if (cmd.name == "PART")
		handlePart(server, client.getFd(), cmd);
	else if (cmd.name == "NAMES")
		handleNames(server, client.getFd(), cmd);
	else if (cmd.name == "PING")
		handlePing(server, client.getFd(), cmd);
	else if (cmd.name == "QUIT")
		handleQuit(server, client.getFd(), cmd, pollIndex);
	else
		server.sendReply(client.getFd(), ERR_UNKNOWNCOMMAND, cmd.name, ERR_UNKNOWNCOMMAND_MSG);
}