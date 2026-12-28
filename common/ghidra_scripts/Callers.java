// Callers.java <hex>...: walk the call graph upward (3 levels) from a function
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.util.*;
public class Callers extends GhidraScript {
  void up(Function f, int depth, String ind, Set<Function> seen) {
    if (depth == 0 || !seen.add(f)) return;
    for (Reference r : getReferencesTo(f.getEntryPoint())) {
      Function c = getFunctionContaining(r.getFromAddress());
      println(ind + f.getName() + " <- " + r.getFromAddress() + " " + r.getReferenceType() + " in " + (c == null ? "-" : c.getName()));
      if (c != null) up(c, depth - 1, ind + "  ", seen);
    }
  }
  public void run() throws Exception {
    for (String s : getScriptArgs()) up(getFunctionContaining(toAddr(Long.parseLong(s, 16))), 5, "", new HashSet<>());
  }
}
