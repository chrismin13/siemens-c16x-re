// Dec.java <hex addr>...: decompile functions containing addresses
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
public class Dec extends GhidraScript {
  public void run() throws Exception {
    DecompInterface d = new DecompInterface(); d.openProgram(currentProgram);
    for (String s : getScriptArgs()) {
      var f = getFunctionContaining(toAddr(Long.parseLong(s,16)));
      if (f == null) { println("no function at " + s); continue; }
      var r = d.decompileFunction(f, 120, monitor);
      println("//==== " + f.getName() + " @ " + f.getEntryPoint() + "\n" + (r.getDecompiledFunction()==null? r.getErrorMessage() : r.getDecompiledFunction().getC()));
    }
  }
}
