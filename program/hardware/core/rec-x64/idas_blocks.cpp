// IDAS_PC: decodes one block without running it, for front/translate.cpp and the processor in front/cpu.cpp
#include "types.h"
#include <xxhash.h>
#include "hw/sh4/dyna/blockmanager.h"
#include "hw/sh4/dyna/ngen.h"
#include "hw/sh4/dyna/decoder.h"
#include "hw/sh4/sh4_sched.h"
#include "hw/sh4/sh4_opcode_list.h"
#include "hw/sh4/sh4_mem.h"
void AnalyseBlock(RuntimeBlockInfo* blk);
// One number for everything a decoded block does: its steps, where it goes on and the time it takes. Equal numbers = the same C++
u64 idasMeaning(const RuntimeBlockInfo* b)
{
	static std::vector<u32> w; w.clear();
	w.insert(w.end(), { b->guest_cycles, (u32)b->BlockType, b->has_jcond, b->BranchBlock, b->NextBlock });
	for (const shil_opcode& o : b->oplist)
	{
		w.push_back(o.op == shop_cvt_i2f_z ? shop_cvt_i2f_n : o.op); w.push_back(o.op == shop_readm || o.op == shop_writem ? o.size : 0);
		for (const shil_param* p : { &o.rd, &o.rd2, &o.rs1, &o.rs2, &o.rs3 }) { w.push_back(p->type); w.push_back(p->is_null() ? 0 : p->_imm); }
	}
	return XXH3_64bits(w.data(), w.size() * 4);
}
bool idasDecode(RuntimeBlockInfo* b, u32 pc, u32 mode, bool guarded)
{
	b->addr = b->vaddr = pc; b->host_code_size = 0; b->guest_cycles = b->guest_opcodes = b->host_opcodes = 0; b->sh4_code_size = 0;
	b->pBranchBlock = b->pNextBlock = nullptr; b->code = nullptr; b->has_jcond = false; b->BranchBlock = b->NextBlock = NullAddress;
	b->BlockType = BET_SCL_Intr; b->has_fpu_op = b->temp_block = false; b->read_only = guarded; b->fpu_cfg.full = 0x40001 | mode << 19; b->oplist.clear();
	try { if (!dec_DecodeBlock(b, SH4_TIMESLICE / 2)) return false; } catch (...) { return false; }
	AnalyseBlock(b);
	return true;
}
