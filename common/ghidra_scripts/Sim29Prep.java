// Seed disassembly of the Ford SIM29 image (7M51BBC.bin loaded at 0x80000..0xFFFFF):
// adds RAM blocks in unmapped gaps below 0x80000 (preserving built-in C166 SFR blocks),
// sets DPP0=0x3C (cal 0xF0000), DPP1=0x24 (prog page0 0x90000),
// DPP2=0x3F (cal page3 / VID overlay 0xFC000), DPP3=0x03 (RAM/SFR 0x0C000),
// and seeds CALLS targets in segments 9..E.
import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.program.model.address.*;
import ghidra.program.model.mem.*;
import java.util.*;

public class Sim29Prep extends GhidraScript {
  public void run() throws Exception {
    Memory mem = currentProgram.getMemory();
    AddressSet want = new AddressSet(toAddr(0x00000), toAddr(0x7FFFF));
    AddressSet free = want.subtract(mem);
    int bi = 0;
    for (AddressRange r : free) {
      MemoryBlock blk = mem.createUninitializedBlock("RAM_" + (bi++), r.getMinAddress(), r.getLength(), false);
      blk.setRead(true); blk.setWrite(true); blk.setExecute(false);
    }
    println("Sim29Prep: added " + bi + " RAM blocks");
    AddressSet all = new AddressSet(toAddr(0x0), toAddr(0xFFFFF));
    long[] dpp = {0x3C, 0x24, 0x3F, 0x03};
    for (int i = 0; i < 4; i++) {
      ghidra.program.model.lang.Register r = currentProgram.getRegister("DPP" + i);
      currentProgram.getProgramContext().setValue(
          r, all.getMinAddress(), all.getMaxAddress(), java.math.BigInteger.valueOf(dpp[i]));
    }
    Map<Long,Integer> cnt = new HashMap<>();
    for (long a = 0x90000; a < 0xF0000 - 4; a += 2) {
      int op = mem.getByte(toAddr(a)) & 0xff;
      if (op != 0xDA) continue;
      int seg = mem.getByte(toAddr(a+1)) & 0xff;
      if (seg < 9 || seg > 0xE) continue;
      int lo = mem.getByte(toAddr(a+2)) & 0xff, hi = mem.getByte(toAddr(a+3)) & 0xff;
      long t = ((long)seg << 16) | (hi << 8) | lo;
      if ((t & 1) != 0) continue;
      cnt.merge(t, 1, Integer::sum);
    }
    int n = 0;
    for (Map.Entry<Long,Integer> e : cnt.entrySet()) {
      Address t = toAddr(e.getKey());
      if ((mem.getByte(t) & 0xff) == 0xff && (mem.getByte(t.add(1)) & 0xff) == 0xff) continue;
      new DisassembleCommand(t, null, true).applyTo(currentProgram, monitor);
      if (getFunctionAt(t) == null) createFunction(t, null);
      n++;
    }
    println("Sim29Prep: seeded " + n + " CALLS targets");
    // Disable Decompiler Switch Analysis so C166 JMPI ISR tables (e.g. 0ebbf6) do not stall auto-analysis
    setAnalysisOption(currentProgram, "Decompiler Switch Analysis", "false");
  }
}
