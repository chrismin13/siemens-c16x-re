// DisL.java (one println per line, so ghq.sh keeps every line) <start hex> <end hex>: disassemble (if needed) and print listing
import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
public class DisL extends GhidraScript {
  public void run() throws Exception {
    String[] a = getScriptArgs();
    for (int k = 0; k + 1 < a.length; k += 2) {
      Address s = toAddr(Long.parseLong(a[k], 16)), e = toAddr(Long.parseLong(a[k+1], 16));
      new DisassembleCommand(new AddressSet(s, e), null, true).applyTo(currentProgram, monitor);
      println("=== " + s + " .. " + e);
      StringBuilder sb = new StringBuilder();
      InstructionIterator it = currentProgram.getListing().getInstructions(new AddressSet(s, e), true);
      while (it.hasNext()) {
        Instruction in = it.next();
        Function f = getFunctionContaining(in.getAddress());
        String lab = currentProgram.getSymbolTable().getPrimarySymbol(in.getAddress()) != null ? currentProgram.getSymbolTable().getPrimarySymbol(in.getAddress()).getName() + ":" : "";
        println(String.format("%s %-10s %s", in.getAddress(), lab, in.toString()));
      }
      println(sb.toString());
    }
  }
}
