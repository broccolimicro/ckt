#pragma once

#include "../bok/builder.h"
#include <bok/program.h>
#include <bok/term.h>

bool bubble(const Build &builder, bok::Program &prgm, bok::TermId id);
bool keepers(const Build &builder, bok::Program &prgm, bok::TermId id);
bool sizing(const Build &builder, bok::Program &prgm, bok::TermId id);
bool prsToSpi(Build &builder, bok::Program &prgm, bok::TermId id);

