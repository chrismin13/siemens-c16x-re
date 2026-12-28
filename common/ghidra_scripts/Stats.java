import ghidra.app.script.GhidraScript;
public class Stats extends GhidraScript {
  public void run() throws Exception {
    println("functions=" + currentProgram.getFunctionManager().getFunctionCount());
    println("instructions=" + currentProgram.getListing().getNumInstructions());
    println("lang=" + currentProgram.getLanguageID());
  }
}
