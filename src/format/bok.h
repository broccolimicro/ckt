#pragma once

#include <bok/project.h>

void readWv(bok::Project &proj, bok::Source &source, string buffer);
std::vector<bok::TermId> loadWv(bok::Project &proj, bok::Program &prgm, const bok::Source &source);
