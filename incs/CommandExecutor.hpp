#ifndef COMMAND_EXECUTOR_HPP
# define COMMAND_EXECUTOR_HPP

#include "Command.hpp"
#include "Client.hpp"

class Server;

class CommandExecutor
{
	private:
		Server& server;

	public:
		CommandExecutor(Server& server);
		~CommandExecutor();
		void execute(Client& client, const Command& cmd, size_t &pollIndex);
};

void	handlePrivmsg(Server& server, int clientFd, const Command& cmd);
void	handlePass(Server& server, Client& client, const Command& cmd);
void	handleNick(Server& server, Client& client, const Command& cmd);
void	handleUser(Server& server, Client& client, const Command& cmd);
void	handleInvite(Server& server, int clientFd, const Command& cmd);
void	handleTopic(Server& server, int clientFd, const Command& cmd);
void	handleJoin(Server& server, int clientFd, const Command& cmd);
void	handleKick(Server& server, int clientFd, const Command& cmd);
void	handleMode(Server& server, int clientFd, const Command& cmd);
void	handlePart(Server& server, int clientFd, const Command& cmd);
void	handleNames(Server& server, int clientFd, const Command& cmd);
void	handlePing(Server& server, int clientFd, const Command& cmd);
void	handleQuit(Server& server, int clientFd, const Command& cmd, size_t &pollIndex);

#endif