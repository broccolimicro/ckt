#pragma once

#include <bok/project.h>

void readCog(bok::Project &proj, bok::Source &source, string buffer);
std::vector<bok::TermId> loadCog(bok::Project &proj, bok::Program &prgm, const bok::Source &source);
std::vector<bok::TermId> loadCogw(bok::Project &proj, bok::Program &prgm, const bok::Source &source);
std::any factoryCog(const bok::Decl &decl, const parse::syntax *syntax, tokenizer *tokens);
std::any factoryCogw(const bok::Decl &decl, const parse::syntax *syntax, tokenizer *tokens);

