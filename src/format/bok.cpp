#include "bok.h"

#include <parse/parse.h>
#include <parse/default/block_comment.h>
#include <parse/default/line_comment.h>
#include <parse/default/new_line.h>

#include <parse_bok/source.h>

#include <interpret_bok/import.h>

void readBok(bok::Project &proj, bok::Source &source, string buffer) {
	source.tokens->register_token<parse::block_comment>(false);
	source.tokens->register_token<parse::line_comment>(false);
	parse_bok::source::register_syntax(*source.tokens, &proj);
	source.tokens->insert(source.path.string(), buffer, &proj);

	source.tokens->increment(true);
	source.tokens->expect<parse_bok::source>((const parse::registry*)&proj);
	if (source.tokens->decrement(__FILE__, __LINE__)) {
		source.syntax = shared_ptr<parse::syntax>(new parse_bok::source(*source.tokens, (const parse::registry*)&proj));
	}

	parse_bok::source &syntax = *(parse_bok::source*)source.syntax.get();
	syntax.name = source.modName;

	for (auto j = syntax.incl.begin(); j != syntax.incl.end(); j++) {
		for (auto k = j->path.begin(); k != j->path.end(); k++) {
			string modPath = k->second.substr(1, k->second.size()-2);
			proj.incl(modPath);
		}
	}
}

std::vector<bok::TermId> loadBok(bok::Project &proj, bok::Program &prgm, const bok::Source &source) {
	int index = prgm.getModule(source.modName);
	// load symbols to break dependency chains
	import_symbols(prgm, index, *(parse_bok::source*)source.syntax.get(), source.tokens.get());
	// link up all of the dependencies
	return import_module(proj, prgm, index, *(parse_bok::source*)source.syntax.get(), source.tokens.get());
}
