// DumpAll.java <outdir> [entry...]: decompile every function (or only the given entries) to <outdir>/<entry>.c (with disassembly appended)
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import java.io.*;
public class DumpAll extends GhidraScript {
  public void run() throws Exception {
    File out = new File(getScriptArgs()[0]); out.mkdirs();
    DecompInterface d = new DecompInterface(); d.openProgram(currentProgram);
    var only = new java.util.HashSet<String>(java.util.Arrays.asList(getScriptArgs()).subList(1, getScriptArgs().length));
    int n = 0;
    for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
      if (!only.isEmpty() && !only.contains(String.format("%06x", f.getEntryPoint().getOffset()))) continue;
      PrintWriter w = new PrintWriter(new FileWriter(new File(out, String.format("%06x.c", f.getEntryPoint().getOffset()))));
      var r = d.decompileFunction(f, 180, monitor);
      w.println("// " + f.getName() + " @ " + f.getEntryPoint() + "  (" + f.getBody().getNumAddresses() + " bytes)");
      w.println(r.getDecompiledFunction() == null ? "// decompile failed: " + r.getErrorMessage() : r.getDecompiledFunction().getC());
      w.println("/* ---- disassembly ----");
      for (Instruction i : currentProgram.getListing().getInstructions(f.getBody(), true)) {
        String lbl = ""; var s = currentProgram.getSymbolTable().getPrimarySymbol(i.getAddress());
        if (s != null && i.getAddress().compareTo(f.getEntryPoint()) != 0) lbl = s.getName() + ": ";
        w.println(String.format("%s  %s%s", i.getAddress(), lbl, i.toString()));
      }
      w.println("*/"); w.close(); n++;
    }
    println("dumped " + n);
  }
}
