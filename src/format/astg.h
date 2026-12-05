#pragma once

#include <bok/project.h>

void readAstg(bok::Project &proj, bok::Source &source, string buffer);
std::vector<bok::TermId> loadAstg(bok::Project &proj, bok::Program &prgm, const bok::Source &source);
std::vector<bok::TermId> loadAstgw(bok::Project &proj, bok::Program &prgm, const bok::Source &source);
void writeAstg(fs::path path, bok::Project &proj, const bok::Filetype &lang, const bok::Program &prgm, bok::TermId id);
void writeAstgw(fs::path path, bok::Project &proj, const bok::Filetype &lang, const bok::Program &prgm, bok::TermId id);

