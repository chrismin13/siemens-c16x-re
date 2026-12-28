// ApplySymbols.java <tsv>...: kind addr name comment confidence. func -> rename/create function + plate comment; others -> label + pre comment
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.nio.file.*;
public class ApplySymbols extends GhidraScript {
  public void run() throws Exception {
    int n = 0, bad = 0;
    for (String file : getScriptArgs()) for (String line : Files.readAllLines(Paths.get(file))) {
      String[] c = line.split("\t", -1);
      if (c.length < 3 || c[0].equals("kind") || c[0].startsWith("#") || c[2].isEmpty() || c[2].startsWith("sys_notcode_")) continue;
      try {
        Address a = toAddr(Long.parseLong(c[1].trim(), 16));
        String cm = c.length > 3 ? c[3] : "";
        if (c[0].equals("func")) {
          Function f = getFunctionAt(a);
          if (f == null) f = createFunction(a, null);
          if (f == null) { bad++; println("no func " + c[1]); continue; }
          f.setName(c[2].trim(), SourceType.USER_DEFINED);
          if (!cm.isEmpty()) f.setComment(cm);
        } else {
          for (Symbol s : currentProgram.getSymbolTable().getSymbols(a)) if (s.getSource() == SourceType.USER_DEFINED && !s.getName().equals(c[2].trim())) s.delete();
          createLabel(a, c[2].trim(), true, SourceType.USER_DEFINED);
          if (!cm.isEmpty()) setPreComment(a, cm);
        }
        n++;
      } catch (Exception e) { bad++; println("fail " + line + ": " + e.getMessage()); }
    }
    println("applied " + n + ", failed " + bad);
  }
}
