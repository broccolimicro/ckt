#pragma once

#include <bok/project.h>

std::vector<bok::TermId> loadGds(bok::Project &proj, bok::Program &prgm, const bok::Source &source);
void writeGds(fs::path path, bok::Project &proj, const bok::Filetype &lang, const bok::Program &prgm, bok::TermId id);

