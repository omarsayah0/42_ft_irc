#ifndef SERVER_HPP
# define SERVER_HPP

#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <poll.h>
#include <iostream>
#include <cstring>
#include <string>
#include <vector>
#include <cerrno>
#include <map>
#include "Includes.hpp"

#define BUFFER_SIZE 512
#define LISTEN_MAX 100

class Server
{
private:
	// Network State
	int					serverErr;
	int					serverFd;
	unsigned short		port;
	std::string			passwd;
	struct sockaddr_in	sockAI;

	// Multiplexing
	std::vector<struct pollfd>	pollFds;

	// Data Storage
	std::map<int, Client>			clients;
	std::map<std::string, Channel>	channels;

	// Internal Initialization
	bool	createSocket();
	bool	configSocket();
	bool	bindAndListen();
	void	handleInitError(const std::string& msg);

	// Event Handling helpers
	void	acceptClient();
	void	handleClientData(size_t &pollIndex);

	// Disable copy/assignment
	Server(const Server&);
	Server& operator=(const Server&);

public:
	Server();
	~Server();
	Server(unsigned short port, std::string passwd);

	// Lifecycle
	void	init();
	void	run();
	void	cleanup();

	// Communication
	void	sendToClient(int fd, const std::string& msg);
	void	sendReply(int fd, const std::string& code, const std::string& args, const std::string& msg);
	void	broadcastToChannel(int exceptFd, const std::string& msg, const Channel& channel);
	void	removeClient(int fd, size_t &pollIndex, const std::string& reason);

	// Data Accessors (Getters)
	const std::string& getPassword() const;
	unsigned short getPort() const;
	int getServerFd() const;
	int getServerErr() const;

	// Client Management
	Client& getClient(int fd);
	int getClientFd(const std::string& nickname) const;
	bool hasClient(const std::string& nickname) const;
	void addClient(const std::string& nickname, int clientFd);

	// Channel Management
	std::map<std::string, Channel>& getChannels();
	Channel& getChannel(const std::string& name);
	bool hasChannel(const std::string& name) const;
	void addChannel(const std::string& name);
	void removeChannel(const std::string& name);
};

#endif