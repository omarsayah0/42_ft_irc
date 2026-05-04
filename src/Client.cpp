#include "Client.hpp"

Client::Client() : clientFd(-1), buffer(""), registered(false), authenticated(false) {}
Client::Client(int fd) : clientFd(fd), buffer(""), registered(false), authenticated(false) {}

Client::Client(const Client& src) {
	*this = src;
}

Client& Client::operator=(const Client& rhs) {
	if (this != &rhs) {
		this->clientFd = rhs.clientFd;
		this->buffer = rhs.buffer;
		this->nickname = rhs.nickname;
		this->username = rhs.username;
		this->registered = rhs.registered;
		this->authenticated = rhs.authenticated;
	}
	return *this;
}

Client::~Client() {}

int Client::getFd() const { return clientFd; }
void Client::setFd(int fd) { clientFd = fd; }

const std::string& Client::getNickname() const { return nickname; }
void Client::setNickname(const std::string& nick) { nickname = nick; }

const std::string& Client::getUsername() const { return username; }
void Client::setUsername(const std::string& user) { username = user; }

std::string Client::getPrefix() const {
	return ":" + nickname + "!" + username + "@localhost";
}

bool Client::isRegistered() const { return registered; }
void Client::setRegistered(bool status) { registered = status; }

bool Client::isAuthenticated() const { return authenticated; }
void Client::setAuthenticated(bool status) { authenticated = status; }

const std::string& Client::getBuffer() const { return buffer; }
std::string& Client::getBufferRef() { return buffer; }
void Client::setBuffer(const std::string& buf) { buffer = buf; }
void Client::appendBuffer(const char* buf, size_t bytesRead) { buffer.append(buf, bytesRead); }
void Client::clearBuffer() { buffer.clear(); }