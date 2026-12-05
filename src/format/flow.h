#pragma once

#include <bok/project.h>
#include <flow/func.h>

bok::Prototype protoFromInstance(const bok::Program &prgm, const flow::Instance &inst, bool qualify=false);
