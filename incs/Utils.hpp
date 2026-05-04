#ifndef UTILS_HPP
#define UTILS_HPP

#include <iostream>
#include <csignal>
#include <cstdlib>
#include <fcntl.h>
#include <string>

void initSignals();
void printError(const std::string& msg);
bool isValidArgs(int argc, char** argv);
bool setNonBlocking(int fd);

#endif