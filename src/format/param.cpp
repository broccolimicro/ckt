#include "param.h"

#include <parse/parse.h>
#include <parse/tokenizer.h>
#include <parse_bok/function_decl.h>
#include <interpret_bok/import.h>
#include <interpret_bok/export.h>

bok::Decl declFromParam(const bok::Program &prgm, const std::map<std::string, std::string> &params, std::string prefix, int modIdx) {
	auto pos = params.find(prefix + "decl");
	if (pos != params.end()) {
		tokenizer tokens;
		parse_bok::function_decl::register_syntax(tokens);
		tokens.insert("", pos->second);
		tokens.increment(true);
		tokens.expect<parse_bok::function_decl>();
		if (tokens.decrement(__FILE__, __LINE__)) {
			parse_bok::function_decl syntax(tokens);
			return parse_bok::import_decl(prgm, modIdx, syntax, &tokens);
		}
	}
	return bok::Decl();
}

void declToParam(std::map<std::string, std::string> &params, const bok::Program &prgm, const bok::Decl &decl, std::string prefix) {
	params.insert({prefix+"decl", parse_bok::export_decl(prgm, decl).to_string()});
}

std::map<std::string, std::string> declToParams(const bok::Program &prgm, const bok::Decl &decl, std::string prefix) {
	std::map<std::string, std::string> result;
	declToParam(result, prgm, decl, prefix);
	return result;
}



bok::Prototype protoFromParam(const std::map<std::string, std::string> &params, std::string prefix) {
	auto pos = params.find(prefix + "proto");
	if (pos != params.end()) {
		return bok::Prototype(pos->second);
	}
	return bok::Prototype();
}

void protoToParam(std::map<std::string, std::string> &params, const bok::Prototype &proto, std::string prefix) {
	params.insert({prefix+"proto", proto.to_string()});
}

std::map<std::string, std::string> protoToParams(const bok::Prototype &proto, std::string prefix) {
	std::map<std::string, std::string> result;
	protoToParam(result, proto, prefix);
	return result;
}
