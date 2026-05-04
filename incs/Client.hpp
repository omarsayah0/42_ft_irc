#ifndef CLIENT_HPP
# define CLIENT_HPP

#include <string>

class Client {
private:
	int clientFd;
	std::string buffer;
	std::string nickname;
	std::string username;
	bool registered;
	bool authenticated;

public:
	Client();
	Client(int fd);
	Client(const Client& src);
	Client& operator=(const Client& rhs);
	~Client();

	// Getters
	int getFd() const;
	const std::string& getNickname() const;
	const std::string& getUsername() const;
	std::string getPrefix() const;
	bool isRegistered() const;
	bool isAuthenticated() const;
	const std::string& getBuffer() const;
	std::string& getBufferRef();

	// Setters
	void setFd(int fd);
	void setNickname(const std::string& nick);
	void setUsername(const std::string& user);
	void setRegistered(bool status);
	void setAuthenticated(bool status);
	void setBuffer(const std::string& buf);

	// Buffer helpers
	void appendBuffer(const char* buf, size_t bytesRead);
	void clearBuffer();
};

#endif