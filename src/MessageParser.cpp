#include "Includes.hpp"

static std::string trim(const std::string& str)
{
	size_t start = 0;
	while (start < str.size() && std::isspace(str[start]))
		start++;
	size_t end = str.size();
	while (end > start && std::isspace(str[end - 1]))
		end--;
	return str.substr(start, end - start);
}

static Command parseLine(const std::string& rawLine)
{
	Command cmd;
	std::string line = trim(rawLine);

	if (line.empty())
	{
		cmd.valid = false;
		return cmd;
	}
	if (line[0] == ':')
	{
		size_t spacePos = line.find(' ');
		if (spacePos == std::string::npos)
		{
			cmd.valid = false;
			return cmd;
		}
		line = trim(line.substr(spacePos + 1));
	}
	size_t colonPos = line.find(" :");
	if (colonPos != std::string::npos)
	{
		cmd.trailing = line.substr(colonPos + 2);
		line = line.substr(0, colonPos);
	}
	size_t start = 0;
	while (start < line.size())
	{
		while (start < line.size() && line[start] == ' ')
			start++;
		if (start >= line.size())
			break;

		size_t end = line.find(' ', start);
		std::string token = line.substr(start, end - start);
		
		if (cmd.name.empty())
		{
			for (size_t i = 0; i < token.size(); i++)
				token[i] = std::toupper(token[i]);
			cmd.name = token;
		}
		else
		{
			cmd.params.push_back(token);
		}

		if (end == std::string::npos)
			break;
		start = end + 1;
	}

	return cmd;
}

void parseCommand(const std::string& command, Client &client, Server &server, size_t &pollIndex)
{
	Command cmd = parseLine(command);
	if (cmd.valid)
	{
		CommandExecutor executor(server);
		executor.execute(client, cmd, pollIndex);
	}
}