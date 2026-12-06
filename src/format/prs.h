#pragma once

#include <bok/project.h>

void readPrs(bok::Project &proj, bok::Source &source, string buffer);
std::vector<bok::TermId> loadPrs(bok::Project &proj, bok::Program &prgm, const bok::Source &source);
void writePrs(fs::path path, bok::Project &proj, const bok::Filetype &lang, const bok::Program &prgm, bok::TermId id);
std::any factoryPrs(const bok::Decl &decl, const parse::syntax *syntax, tokenizer *tokens);

