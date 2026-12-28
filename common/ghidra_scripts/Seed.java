// Seed.java <file with hex addresses>: disassemble and create functions at each address
import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.program.model.address.*;
public class Seed extends GhidraScript {
  public void run() throws Exception {
    String s = new String(java.nio.file.Files.readAllBytes(java.nio.file.Paths.get(getScriptArgs()[0]))).trim();
    int n = 0;
    for (String h : s.split("\\s+")) {
      Address t = toAddr(Long.parseLong(h, 16));
      if (getFunctionAt(t) != null) continue;
      if (getInstructionAt(t) == null) new DisassembleCommand(t, null, true).applyTo(currentProgram, monitor);
      if (getFunctionAt(t) == null && createFunction(t, null) != null) n++;
    }
    println("created " + n);
  }
}
