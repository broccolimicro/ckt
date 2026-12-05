#pragma once

#include <bok/project.h>
#include <sch/Subckt.h>

bok::Decl declFromSubckt(const bok::Program &prgm, const sch::Subckt &ckt, std::string name="");
bok::Prototype protoFromInstance(const bok::Program &prgm, const sch::Instance &inst, bool qualify=false);

void readSpice(bok::Project &proj, bok::Source &source, string buffer);
std::vector<bok::TermId> loadSpice(bok::Project &proj, bok::Program &prgm, const bok::Source &source);
void writeSpice(fs::path path, bok::Project &proj, const bok::Filetype &lang, const bok::Program &prgm, bok::TermId id);
std::vector<bok::Prototype> linkSpice(const bok::Project &proj, const bok::Program &prgm, bok::TermId id);
