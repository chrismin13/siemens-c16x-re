// Grep.java <regex>...: print instructions whose text matches
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import java.util.regex.*;
public class Grep extends GhidraScript {
  public void run() throws Exception {
    for (String a : getScriptArgs()) {
      Pattern p = Pattern.compile(a);
      InstructionIterator it = currentProgram.getListing().getInstructions(true);
      while (it.hasNext()) { Instruction in = it.next(); String s = in.toString();
        if (p.matcher(s).find()) { Function f = getFunctionContaining(in.getAddress());
          println(in.getAddress() + "  " + s + "   [" + (f==null?"-":f.getName()) + "]"); } }
    }
  }
}
