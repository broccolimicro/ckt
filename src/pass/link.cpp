#include "link.h"

bool link(Build &builder, bok::Program &prgm, bok::TermId id) {
	if (not id.hasVar()) {
		return false;
	}
	prgm.varAt(id).meta.set("bok.link");
	builder.push(prgm, id);

	std::string dialect = prgm.varAt(id).meta.dialect;
	bok::Dialect *ref = builder.proj.getDialect(dialect);
	if (ref != nullptr and ref->link != nullptr) {
		for (const auto &proto : ref->link(builder.proj, prgm, id)) {
			std::vector<bok::TermId> ids = prgm.findTerms(proto, id.mod);
			if (ids.empty()) {
				//prgm.print();
				error("", "term not defined '" + proto.to_string() + "'", __FILE__, __LINE__);
				continue;
			}
			for (bok::TermId j : ids) {
				builder.push(prgm, j);
			}
		}
	}
	
	return true;
}
