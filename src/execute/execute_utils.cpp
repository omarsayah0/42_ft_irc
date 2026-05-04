#include "Includes.hpp"

std::vector<std::string> split(const std::string &s, char delimiter)
{
	std::vector<std::string> tokens;
	size_t start = 0;
	size_t end;
	while ((end = s.find(delimiter, start)) != std::string::npos)
	{
		std::string token = s.substr(start, end - start);
		if (!token.empty())
			tokens.push_back(token);
		start = end + 1;
	}
	std::string last = s.substr(start);
	if (!last.empty())
		tokens.push_back(last);
	return tokens;
}

void sendWelcome(Server &server, Client &client)
{
	int fd = client.getFd();
	
	server.sendReply(fd, RPL_WELCOME, "", ":Welcome to the IRC Network " + client.getNickname() + "!" + client.getUsername() + "@localhost");
	server.sendReply(fd, RPL_YOURHOST, "", ":Your host is ircserv, running version 1.0");
	server.sendReply(fd, RPL_CREATED, "", ":This server was created today");
	server.sendReply(fd, RPL_MYINFO, "ircserv 1.0 o itkol", "");
}
