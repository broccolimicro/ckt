#pragma once

#include "../bok/builder.h"
#include <bok/program.h>
#include <bok/term.h>

bool elaborate(const Build &builder, bok::Program &prgm, bok::TermId id);
bool conflicts(const Build &builder, bok::Program &prgm, bok::TermId id);
bool encode(const Build &builder, bok::Program &prgm, bok::TermId id);
bool hseToPrs(Build &builder, bok::Program &prgm, bok::TermId id);
