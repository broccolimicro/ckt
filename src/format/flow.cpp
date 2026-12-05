#include "flow.h"
#include "param.h"

#include <parse/parse.h>
#include <parse/default/block_comment.h>
#include <parse/default/line_comment.h>
#include <parse/default/new_line.h>

#include <flow/func.h>

#include <bok/params.h>

bok::Prototype protoFromInstance(const bok::Program &prgm, const flow::Instance &inst, bool qualify) {
	std::map<std::string, std::string> params = bok::readParams({inst.comment});
	bok::Prototype proto = protoFromParam(params);
	if (not proto.empty()) {
		return proto;
	}

	proto = bok::Prototype::fromMangled(inst.type);

	if (qualify) {
		proto.qualified = true;
		for (auto j : inst.ports) {
			proto.args.push_back(bok::Typename("chan"));
		}
		proto.argsHash = bok::getHash(proto.args);
	}
	return proto;
}

