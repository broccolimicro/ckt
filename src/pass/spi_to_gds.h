#pragma once

#include "../bok/builder.h"
#include <bok/program.h>
#include <bok/term.h>

bool mapCells(Build &builder, bok::Program &prgm, bok::TermId id);
bool spiToGds(Build &builder, bok::Program &prgm, bok::TermId id);
//bool placeCells(const Build &builder, bok::Program &prgm, bok::TermId id);

