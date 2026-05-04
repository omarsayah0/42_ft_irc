#include "Server.hpp"
#include "Utils.hpp"

// ========================================== //
//          Lifecycle Management              //
// ========================================== //

Server::Server() : serverErr(0), serverFd(-1), port(0), passwd("") {}

Server::Server(unsigned short port, std::string passwd) : serverErr(0), serverFd(-1), port(port), passwd(passwd) {}

Server::~Server() { cleanup(); }

void Server::init(void)
{
	if (!createSocket() || !configSocket() || !bindAndListen())
		return;
	std::cout << "[SERVER] Listening on port: " << port << std::endl;
}

void Server::run(void)
{
	struct pollfd	master;
	master.fd = serverFd;
	master.events = POLLIN;
	master.revents = 0;
	pollFds.push_back(master);

	while (!g_signal)
	{
		if (poll(&pollFds[0], pollFds.size(), -1) == -1)
		{
			if (g_signal) break;
			std::cerr << "[ERROR] Polling failed." << std::endl;
			serverErr = -1;
			return;
		}

		for (size_t pollIndex = 0; pollIndex < pollFds.size(); pollIndex++)
		{
			if (pollFds[pollIndex].revents & POLLIN)
			{
				if (pollFds[pollIndex].fd == serverFd)
					acceptClient();
				else
					handleClientData(pollIndex);
			}
		}
	}
}

void Server::cleanup()
{
	for (std::map<int, Client>::iterator it = clients.begin(); it != clients.end(); ++it)
		close(it->first);
	clients.clear();
	channels.clear();
	pollFds.clear();
	if (serverFd != -1)
	{
		close(serverFd);
		serverFd = -1;
	}
}

// ========================================== //
//          Internal Socket Setup             //
// ========================================== //

bool Server::createSocket()
{
	serverFd = socket(AF_INET, SOCK_STREAM, 0);
	if (serverFd == -1)
	{
		handleInitError("Server: Socket creation failed\n");
		return false;
	}
	sockAI.sin_family = AF_INET;
	sockAI.sin_port = htons(port);
	sockAI.sin_addr.s_addr = INADDR_ANY;
	return true;
}

bool Server::configSocket()
{
	int	optval = 1;
	if (!setNonBlocking(serverFd))
	{
		handleInitError("Server: setNonBlocking failed\n");
		return false;
	}
	if (setsockopt(serverFd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(int)) == -1)
	{
		handleInitError("Server: Setting socket options failed\n");
		return false;
	}
	return true;
}

bool Server::bindAndListen()
{
	if (bind(serverFd, reinterpret_cast<const struct sockaddr *>(&sockAI), sizeof(sockAI)) == -1)
	{
		handleInitError("Server: Binding failed\n");
		return false;
	}
	if (listen(serverFd, LISTEN_MAX) == -1)
	{
		handleInitError("Server: Listening failed\n");
		return false;
	}
	return true;
}

void Server::handleInitError(const std::string& msg)
{
	serverErr = -1;
	printError(msg);
}

// ========================================== //
//            Connection Handling             //
// ========================================== //

void Server::acceptClient()
{
	int					clientFd;
	struct sockaddr_in	clientAI;
	struct pollfd		clientPoll;
	socklen_t			AISize = sizeof(clientAI);

	clientFd = accept(serverFd, reinterpret_cast<struct sockaddr *>(&clientAI), &AISize);
	if (clientFd == -1)
	{
		std::cerr << "[ERROR] Accepting failed." << std::endl;
		return;
	}
	if (!setNonBlocking(clientFd))
	{
		std::cerr << "[ERROR] setNonBlocking failed on client " << clientFd << std::endl;
		close(clientFd);
		return;
	}
	clientPoll.fd = clientFd;
	clientPoll.events = POLLIN;
	clientPoll.revents = 0;
	pollFds.push_back(clientPoll);
	clients[clientFd] = Client(clientFd);
	std::cout << "[SERVER] Client connected [FD: " << clientFd << "]" << std::endl;
}

void Server::handleClientData(size_t &pollIndex)
{
	int fd = pollFds[pollIndex].fd;
	Client &client = clients[fd];
	char	buffer[BUFFER_SIZE];
	int bytesRead = recv(fd, buffer, BUFFER_SIZE, 0);

	if (bytesRead <= 0)
	{
		if (bytesRead < 0)
		{
			if (errno == EAGAIN || errno == EWOULDBLOCK)
				return;
			std::cerr << "[ERROR] Recv failed on FD " << fd << std::endl;
		}
		removeClient(fd, pollIndex, "Remote host closed the connection");
		return;
	}

	size_t pos;
	client.appendBuffer(buffer, bytesRead);
	std::string &buf = client.getBufferRef();
	while ((pos = buf.find("\r\n")) != std::string::npos)
	{
		std::string command = buf.substr(0, pos);
		buf.erase(0, pos + 2);
		std::cout << "[DEBUG] Received from [FD: " << fd << "]: " << command << std::endl;
		parseCommand(command, client, *this, pollIndex);
		if (clients.find(fd) == clients.end())
			break;
	}
}

void Server::removeClient(int fd, size_t &pollIndex, const std::string &reason)
{
	Client &client = clients[fd];
	std::string quitMsg = client.getPrefix() + " QUIT :" + reason + "\r\n";
	
	std::vector<std::string> toRemove;
	for (std::map<std::string, Channel>::iterator it = channels.begin(); it != channels.end(); ++it)
	{
		if (it->second.hasClient(fd))
		{
			broadcastToChannel(fd, quitMsg, it->second);
			it->second.removeMember(fd);
			it->second.removeOperator(fd);
			if (it->second.isEmpty())
				toRemove.push_back(it->first);
		}
	}

	for (size_t j = 0; j < toRemove.size(); ++j)
		channels.erase(toRemove[j]);

	close(fd);
	clients.erase(fd);
	pollFds.erase(pollFds.begin() + pollIndex);
	std::cout << "[SERVER] Client disconnected [FD: " << fd << "]" << std::endl;
	pollIndex--;
}

// ========================================== //
//            Messaging & Broadcast           //
// ========================================== //

void Server::sendToClient(int fd, const std::string& msg)
{
	if (send(fd, msg.c_str(), msg.length(), MSG_NOSIGNAL) == -1)
		std::cerr << "[ERROR] Send failed to FD " << fd << std::endl;
	else
		std::cout << "[DEBUG] Sent to [FD: " << fd << "]: " << msg;
}

void Server::sendReply(int fd, const std::string& code, const std::string& args, const std::string& msg)
{
	std::string nick = clients[fd].getNickname();
	if (nick.empty()) nick = "*";
	std::string reply = ":ircserv " + code + " " + nick;
	if (!args.empty()) reply += " " + args;
	reply += " " + msg + "\r\n";
	sendToClient(fd, reply);
}

void Server::broadcastToChannel(int exceptFd, const std::string& msg, const Channel& channel)
{
	const std::set<int>& members = channel.getClients();
	for (std::set<int>::const_iterator it = members.begin(); it != members.end(); ++it)
	{
		if (*it != exceptFd)
			sendToClient(*it, msg);
	}
}

// ========================================== //
//             Data Getters/Setters           //
// ========================================== //

const std::string& Server::getPassword() const { return passwd; }
unsigned short Server::getPort() const { return port; }
int Server::getServerFd() const { return serverFd; }
int Server::getServerErr() const { return serverErr; }

Client& Server::getClient(int fd) { return clients[fd]; }
std::map<std::string, Channel>& Server::getChannels() { return channels; }
Channel& Server::getChannel(const std::string& name) { return channels[name]; }

bool Server::hasChannel(const std::string& name) const {
	return channels.find(name) != channels.end();
}

void Server::addChannel(const std::string& name) {
	if (!hasChannel(name))
		channels.insert(std::make_pair(name, Channel(name)));
}

void Server::removeChannel(const std::string& name) {
	channels.erase(name);
}

int Server::getClientFd(const std::string& nickname) const {
	for (std::map<int, Client>::const_iterator it = clients.begin(); it != clients.end(); ++it)
	{
		if (it->second.getNickname() == nickname)
			return it->first;
	}
	return -1;
}

bool Server::hasClient(const std::string& nickname) const {
	return getClientFd(nickname) != -1;
}

void Server::addClient(const std::string& nickname, int fd) {
	if (clients.find(fd) == clients.end())
		clients[fd] = Client(fd);
	clients[fd].setNickname(nickname);
}
