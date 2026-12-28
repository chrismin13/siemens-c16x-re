// Seed disassembly of the Simtec 75 image: CALLS (DA seg addr16) targets in segments 9..E.
import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.program.model.address.*;
import ghidra.program.model.mem.*;
import java.util.*;
public class SimPrep extends GhidraScript {
  public void run() throws Exception {
    Memory mem = currentProgram.getMemory();
    AddressSet all = new AddressSet(toAddr(0x0), toAddr(0xFFFFF));
    long[] dpp = {0x1C, 0x1, 0x24, 0x3};
    for (int i = 0; i < 4; i++) {
      ghidra.program.model.lang.Register r = currentProgram.getRegister("DPP" + i);
      currentProgram.getProgramContext().setValue(r, all.getMinAddress(), all.getMaxAddress(), java.math.BigInteger.valueOf(dpp[i]));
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
      if (e.getValue() < 1) continue;           // keep targets called at least twice
      Address t = toAddr(e.getKey());
      if ((mem.getByte(t) & 0xff) == 0xff && (mem.getByte(t.add(1)) & 0xff) == 0xff) continue;
      new DisassembleCommand(t, null, true).applyTo(currentProgram, monitor);
      if (getFunctionAt(t) == null) createFunction(t, null);
      n++;
    }
    println("seeded " + n + " CALLS targets");
  }
}
