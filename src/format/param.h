#pragma once

#include <bok/program.h>
#include <bok/instance.h>
#include <map>
#include <string>

bok::Decl declFromParam(const bok::Program &prgm, const std::map<std::string, std::string> &params, std::string prefix, int modIdx);
void declToParam(std::map<std::string, std::string> &params, const bok::Program &prgm, const bok::Decl &decl, std::string prefix="");
std::map<std::string, std::string> declToParams(const bok::Program &prgm, const bok::Decl &decl, std::string prefix="");

bok::Prototype protoFromParam(const std::map<std::string, std::string> &params, std::string prefix="");
void protoToParam(std::map<std::string, std::string> &params, const bok::Prototype &proto, std::string prefix="");
std::map<std::string, std::string> protoToParams(const bok::Prototype &proto, std::string prefix="");
