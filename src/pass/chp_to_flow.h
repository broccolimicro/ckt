#pragma once

#include "../bok/builder.h"
#include <bok/program.h>
#include <bok/term.h>

bool flatten(const Build &builder, bok::Program &prgm, bok::TermId id);
bool decompose(Build &builder, bok::Program &prgm, bok::TermId id);
bool chpToFlow(Build &builder, bok::Program &prgm, bok::TermId id);

