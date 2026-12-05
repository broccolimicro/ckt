#include "verilog.h"

#include <parse/parse.h>
#include <parse/default/block_comment.h>
#include <parse/default/line_comment.h>
#include <parse/default/new_line.h>

#include <interpret_verilog/export_verilog.h>

void writeVerilog(fs::path path, bok::Project &proj, const bok::Filetype &lang, const bok::Program &prgm, bok::TermId id) {
	string pathstr = path.string();
	ofstream fout(pathstr.c_str(), ios::out);
	if (not fout.is_open()) {
		printf("error: unable to write to file '%s'\n", pathstr.c_str());
		return;
	}

	const clocked::Module &mod = prgm.varAt(id).as<clocked::Module>();
	string buffer = parse_verilog::export_module(mod).to_string();
	fout.write(buffer.c_str(), buffer.size());
	fout.close();
}

