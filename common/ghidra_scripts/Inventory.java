// Inventory.java <out.tsv>: one line per function: entry, name, bytes, ninstr, callees, callers, datarefs(addr:R/W/D)
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;
public class Inventory extends GhidraScript {
  public void run() throws Exception {
    PrintWriter w = new PrintWriter(new FileWriter(getScriptArgs()[0]));
    w.println("entry\tname\tbytes\tninstr\tcallees\tcallers\tdata");
    Listing L = currentProgram.getListing();
    for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
      TreeSet<String> callees = new TreeSet<>(), callers = new TreeSet<>(), data = new TreeSet<>();
      int n = 0;
      for (Instruction ins : L.getInstructions(f.getBody(), true)) {
        n++;
        for (Reference r : ins.getReferencesFrom()) {
          RefType t = r.getReferenceType();
          long a = r.getToAddress().getOffset();
          if (t.isCall()) callees.add(String.format("%06x", a));
          else if (t.isData()) data.add(String.format("%05x:%s", a, t.isWrite() ? "W" : t.isRead() ? "R" : "D"));
        }
      }
      for (Reference r : getReferencesTo(f.getEntryPoint())) {
        Function c = getFunctionContaining(r.getFromAddress());
        callers.add(c == null ? "?" + r.getFromAddress() : String.format("%06x", c.getEntryPoint().getOffset()));
      }
      w.println(String.format("%06x\t%s\t%d\t%d\t%s\t%s\t%s", f.getEntryPoint().getOffset(), f.getName(), f.getBody().getNumAddresses(), n,
        String.join(",", callees), String.join(",", callers), String.join(",", data)));
    }
    w.close();
  }
}
