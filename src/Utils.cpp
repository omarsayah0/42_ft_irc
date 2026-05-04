#include "Utils.hpp"

bool g_signal = false;

static bool isValidPort(const std::string& port)
{
	if (port.empty())
		return false;
	for (size_t i = 0; i < port.size(); i++)
	{
		if (!std::isdigit(port[i]))
			return false;
	}
	int portNum = std::atoi(port.c_str());
	if (portNum < 1 || portNum > 65535)
		return false;
	return true;
}

bool setNonBlocking(int fd)
{
	if (fcntl(fd, F_SETFL, O_NONBLOCK) == -1)
		return false;
	return true;
}

static bool isValidPassword(const std::string& password)
{
	return !password.empty();
}


static void signalHandler(int signum)
{
	(void)signum;
	std::cout << "\n[SERVER] Signal received. Cleaning up and shutting down..." << std::endl;
	g_signal = true;
}

void initSignals()
{
	signal(SIGINT, signalHandler);
	signal(SIGQUIT, signalHandler);
}

void printError(const std::string& msg)
{
	std::cerr << msg;
}

bool isValidArgs(int argc, char** argv)
{
	if (argc != 3)
	{
		printError("Usage: ./ircserv <port> <password>\n");
		return false;
	}
	if (!isValidPort(argv[1]))
	{
		printError("Port: Invalid Port\n");
		return false;
	}
	if (!isValidPassword(argv[2]))
	{
		printError("Password: Invalid Password\n");
		return false;
	}
	return true;
}