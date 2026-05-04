#include "Channel.hpp"

Channel::Channel() : name(""), userLimit(0), inviteOnly(false), topicRestricted(false) {}

Channel::Channel(const std::string& _name) : name(_name), userLimit(0), inviteOnly(false), topicRestricted(false) {}

Channel::Channel(const Channel& src) {
	*this = src;
}

Channel& Channel::operator=(const Channel& rhs) {
	if (this != &rhs) {
		this->name             = rhs.name;
		this->clients          = rhs.clients;
		this->operators        = rhs.operators;
		this->invitedUsers     = rhs.invitedUsers;
		this->topic            = rhs.topic;
		this->key              = rhs.key;
		this->userLimit        = rhs.userLimit;
		this->inviteOnly       = rhs.inviteOnly;
		this->topicRestricted  = rhs.topicRestricted;
	}
	return *this;
}

Channel::~Channel() {}

// --- Clients ---

bool Channel::isEmpty() const
{
	return clients.empty();
}

void Channel::addMember(int clientFd)
{
	clients.insert(clientFd);
}

void Channel::removeMember(int clientFd)
{
	clients.erase(clientFd);
}

bool Channel::hasClient(int clientFd) const
{
	return clients.find(clientFd) != clients.end();
}

const std::set<int>& Channel::getClients() const
{
	return clients;
}

// --- Operators ---

void Channel::addOperator(int clientFd)
{
	operators.insert(clientFd);
}

void Channel::removeOperator(int clientFd)
{
	operators.erase(clientFd);
}

bool Channel::isOperator(int clientFd) const
{
	return operators.find(clientFd) != operators.end();
}

// --- Invited ---

void Channel::addInvited(int clientFd)
{
	invitedUsers.insert(clientFd);
}

void Channel::removeInvited(int clientFd)
{
	invitedUsers.erase(clientFd);
}

bool Channel::isInvited(int clientFd) const
{
	return invitedUsers.find(clientFd) != invitedUsers.end();
}

// --- Name ---

const std::string& Channel::getName() const
{
	return name;
}

// --- Topic ---

const std::string& Channel::getTopic() const
{
	return topic;
}

void Channel::setTopic(const std::string& t)
{
	topic = t;
}

// --- Key ---

const std::string& Channel::getKey() const
{
	return key;
}

void Channel::setKey(const std::string& k)
{
	key = k;
}

// --- User Limit ---

size_t Channel::getUserLimit() const
{
	return userLimit;
}

void Channel::setUserLimit(size_t limit)
{
	userLimit = limit;
}

// --- Modes ---

bool Channel::isInviteOnly() const
{
	return inviteOnly;
}

void Channel::setInviteOnly(bool val)
{
	inviteOnly = val;
}

bool Channel::isTopicRestricted() const
{
	return topicRestricted;
}

void Channel::setTopicRestricted(bool val)
{
	topicRestricted = val;
}