#pragma once

#include <bok/project.h>

void writeVerilog(fs::path path, bok::Project &proj, const bok::Filetype &lang, const bok::Program &prgm, bok::TermId id);

