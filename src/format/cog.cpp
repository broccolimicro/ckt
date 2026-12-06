#include "cog.h"

#include <parse/parse.h>
#include <parse/default/block_comment.h>
#include <parse/default/line_comment.h>
#include <parse/default/new_line.h>

#include <parse_astg/factory.h>
#include <parse_cog/factory.h>
#include <parse_chp/factory.h>
#include <chp/graph.h>
#include <hse/graph.h>

#include <parse_bok/type_name.h>

#include <interpret_chp/import.h>
#include <interpret_hse/import.h>

void readCog(bok::Project &proj, bok::Source &source, string buffer) {
	source.tokens->register_token<parse::block_comment>(false);
	source.tokens->register_token<parse::line_comment>(false);
	parse_cog::composition::register_syntax(*source.tokens);
	source.tokens->insert(source.path.string(), buffer);

	source.tokens->increment(false);
	source.tokens->expect<parse_cog::composition>();
	if (source.tokens->decrement(__FILE__, __LINE__)) {
		source.syntax = shared_ptr<parse::syntax>(new parse_cog::composition(*source.tokens, 0));
	}
}

std::vector<bok::TermId> loadCog(bok::Project &proj, bok::Program &prgm, const bok::Source &source) {
	string name = source.path.stem().string();
	bok::Prototype proto = bok::Prototype::fromMangled(name, source.modName);
	int mod = prgm.getModule(proto.mod);

	bok::TermId id = prgm.getTerm(proto, mod);

	chp::graph g = std::any_cast<chp::graph>(factoryCog(prgm.termAt(id).decl, source.syntax.get(), source.tokens.get()));

	id.var = prgm.termAt(id).createVariant(bok::Variant("func", g));
	prgm.varAt(id).fromSource = true;
	return {id};
}

std::vector<bok::TermId> loadCogw(bok::Project &proj, bok::Program &prgm, const bok::Source &source) {
	string name = source.path.stem().string();
	bok::Prototype proto = bok::Prototype::fromMangled(name, source.modName);
	int mod = prgm.getModule(proto.mod);

	bok::TermId id = prgm.getTerm(proto, mod);

	hse::graph g = std::any_cast<hse::graph>(factoryCogw(prgm.termAt(id).decl, source.syntax.get(), source.tokens.get()));

	id.var   = prgm.termAt(id).createVariant(bok::Variant("proto", g));
	prgm.varAt(id).fromSource = true;
	return {id};
}

std::any factoryCog(const bok::Decl &decl, const parse::syntax *syntax, tokenizer *tokens) {
	chp::graph g;
	g.name = decl.name;
	for (const auto &inst : decl.args) {
		g.create(chp::Symbol(arithmetic::InstanceTemplate(inst.name), 0));
	}

	if (syntax != nullptr) {
		chp::import_chp(g, *(const parse_cog::composition *)syntax, tokens);
		g.post_process(true);
	}
	return g;
}

std::any factoryCogw(const bok::Decl &decl, const parse::syntax *syntax, tokenizer *tokens) {
	hse::graph g;
	g.name = decl.name;
	for (const auto &inst : decl.args) {
		g.create(hse::net(inst.name, 0));
	}

	if (syntax != nullptr) {
		hse::import_hse(g, *(const parse_cog::composition *)syntax, tokens);
		g.post_process(true);
		g.check_variables();
	}
	return g;
}
