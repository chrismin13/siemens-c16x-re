// RefsTo.java <hex addr> [<hex end>] : print references into [addr, end]
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.symbol.*;
public class RefsTo extends GhidraScript {
  public void run() throws Exception {
    String[] a = getScriptArgs();
    for (int k = 0; k < a.length; k++) {
      String[] p = a[k].split("-");
      long s = Long.parseLong(p[0],16), e = p.length>1 ? Long.parseLong(p[1],16) : s;
      for (long x = s; x <= e; x++) {
        for (Reference r : getReferencesTo(toAddr(x))) {
          var f = getFunctionContaining(r.getFromAddress());
          println(String.format("%05x <- %s %s (%s)", x, r.getFromAddress(), r.getReferenceType(), f==null?"-":f.getName()));
        }
      }
    }
  }
}
