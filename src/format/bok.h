#pragma once

#include <bok/project.h>

void readBok(bok::Project &proj, bok::Source &source, string buffer);
std::vector<bok::TermId> loadBok(bok::Project &proj, bok::Program &prgm, const bok::Source &source);
