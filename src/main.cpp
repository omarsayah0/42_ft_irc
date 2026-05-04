#include "Server.hpp"
#include "Utils.hpp"

int main(int argc, char** argv)
{
	if (!isValidArgs(argc, argv))
		return 1;
	initSignals();
	Server server(atoi(argv[1]), argv[2]);
	server.init();
	if (server.getServerErr() == -1)
		return -1;
	server.run();
	if (server.getServerErr() == -1)
		return -1;
	return 0;
}