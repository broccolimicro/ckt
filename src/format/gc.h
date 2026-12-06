#pragma once

#include <bok/project.h>

void readGc(bok::Project &proj, bok::Source &source, string buffer);
std::vector<bok::TermId> loadGc(bok::Project &proj, bok::Program &prgm, const bok::Source &source);
void writeGc(fs::path path, bok::Project &proj, const bok::Filetype &lang, const bok::Program &prgm, bok::TermId id);
std::any factoryGc(const bok::Decl &decl, const parse::syntax *syntax, tokenizer *tokens);

