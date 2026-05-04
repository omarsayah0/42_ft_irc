#include "Includes.hpp"

void handleQuit(Server &server, int clientFd, const Command &cmd, size_t &pollIndex)
{
	std::string reason = cmd.trailing.empty() ? "Leaving" : cmd.trailing;
	server.removeClient(clientFd, pollIndex, reason);
}
