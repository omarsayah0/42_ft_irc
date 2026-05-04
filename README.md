*This project has been created as part of the 42 curriculum by oaletham, felayan, aalquraa.*

---

## Description

**ft_irc** is an Internet Relay Chat (IRC) server written in C++98. It implements the core IRC protocol, allowing multiple clients to connect simultaneously, authenticate with a password, set nicknames and usernames, join channels, exchange private messages, and use channel operator commands.

The server is built on top of a single non-blocking `poll()` loop that handles all I/O — listening, accepting, reading, and writing — without forking or threading. It is designed to be tested with a standard IRC client such as HexChat.

Key features:
- Multi-client support with no blocking
- Password-protected server connection
- Channel creation and management
- Channel modes: `+i` (invite-only), `+t` (topic restriction), `+k` (key), `+o` (operator), `+l` (user limit)
- Channel operator commands: `KICK`, `INVITE`, `TOPIC`, `MODE`
- Private messaging between users
- Partial packet reassembly (handles split TCP sends correctly)

---

## Instructions

### Compilation

```bash
make
```

Compiles with `c++ -Wall -Wextra -Werror -std=c++98`. The binary is named `ircserv`.

Other Makefile rules:

```bash
make clean    # Remove object files
make fclean   # Remove object files and binary
make re       # Full recompile from scratch
```

### Running the Server

```bash
./ircserv <port> <password>
```

- `port` — the TCP port to listen on (1–65535)
- `password` — the connection password that IRC clients must supply

Example:

```bash
./ircserv 6667 mypassword
```

### Connecting with HexChat

1. Open HexChat → Network List → Add a new network.
2. Set the server address to `127.0.0.1/6667`.
3. Under the network's settings, enter the server password (`mypassword`).
4. Connect. HexChat will send `PASS`, `NICK`, and `USER` automatically.

### Connecting with nc (raw protocol testing)

```bash
nc -C 127.0.0.1 6667
```

Then type IRC commands manually, ending each with Enter (`\r\n`):

```
PASS mypassword
NICK mynick
USER myuser 0 * :My Real Name
JOIN #general
PRIVMSG #general :Hello!
```

### Stopping the Server

Press `Ctrl+C` or send `SIGQUIT`. The server cleans up all connections and exits gracefully.

---

## Resources

### IRC Protocol References

- [RFC 1459 — Internet Relay Chat Protocol](https://datatracker.ietf.org/doc/html/rfc1459)
- [RFC 2812 — IRC Client Protocol](https://datatracker.ietf.org/doc/html/rfc2812)
- [Modern IRC Client Protocol (ircdocs.horse)](https://modern.ircdocs.horse/)
- [IRC Numerics Reference (ircdocs.horse)](https://modern.ircdocs.horse/index.html#numerics)
- [Beej's Guide to Network Programming](https://beej.us/guide/bgnet/)

### Tools Used

- [HexChat](https://hexchat.github.io/) — reference IRC client used for testing
- `nc` (netcat) — used for raw protocol testing and partial-send simulation

### AI Usage

AI was used in the following parts of this project:

- **Code review and compliance checking** — verifying that the implementation matched all mandatory subject requirements, identifying missing features and protocol violations.
- **Test suite generation** — generating a comprehensive list of test cases covering compilation, registration, channel operations, modes, edge cases, and stress tests.
- **Bug identification** — spotting specific issues such as the missing NICK-change broadcast and the self-collision edge case in nick handling.

All AI-generated suggestions were reviewed, understood, and validated by the team before being integrated. No code was blindly copy-pasted without understanding.
