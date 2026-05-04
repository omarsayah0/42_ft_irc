#ifndef CHANNEL_HPP
# define CHANNEL_HPP

#include <set>
#include <string>

class Channel
{
	private:
		std::string			name;
		std::set<int>		clients;
		std::set<int>		operators;
		std::set<int>		invitedUsers;

		// Mode fields
		std::string			topic;
		std::string			key;
		size_t				userLimit;
		bool				inviteOnly;
		bool				topicRestricted;

	public:
		Channel();
		Channel(const std::string& name);
		Channel(const Channel& src);
		Channel& operator=(const Channel& rhs);
		~Channel();

		// Name
		const std::string&	getName() const;

		// Members
		void				addMember(int clientFd);
		void				removeMember(int clientFd);
		bool				hasClient(int clientFd) const;
		bool				isEmpty() const;
		const std::set<int>& getClients() const;

		// Operators
		void				addOperator(int clientFd);
		void				removeOperator(int clientFd);
		bool				isOperator(int clientFd) const;

		// Invite
		void				addInvited(int clientFd);
		void				removeInvited(int clientFd);
		bool				isInvited(int clientFd) const;

		// Topic
		const std::string&	getTopic() const;
		void				setTopic(const std::string& t);

		// Key
		const std::string&	getKey() const;
		void				setKey(const std::string& k);

		// User limit (0 = no limit)
		size_t				getUserLimit() const;
		void				setUserLimit(size_t limit);

		// Modes
		bool				isInviteOnly() const;
		void				setInviteOnly(bool val);
		bool				isTopicRestricted() const;
		void				setTopicRestricted(bool val);
};

#endif