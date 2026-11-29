// Ghidra headless script: decompile functions at the given addresses, creating them first when the
// analysis did not (code reached only through tables). Meant for a read-only run: the functions
// created are not saved.
// Usage: -postScript DecompileNew.java <out_file> <hex address>...
//@category SW2EPC
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;

import java.io.File;
import java.io.PrintWriter;

public class DecompileNew extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        for (int i = 1; i < args.length; i++) {
            Address a = toAddr(Long.decode(args[i]));
            if (getFunctionAt(a) == null) {
                disassemble(a);
                createFunction(a, null);
            }
        }
        DecompInterface dec = new DecompInterface();
        dec.openProgram(currentProgram);
        try (PrintWriter w = new PrintWriter(new File(args[0]))) {
            for (int i = 1; i < args.length; i++) {
                Function f = getFunctionAt(toAddr(Long.decode(args[i])));
                if (f == null) {
                    w.printf("// no function at %s%n%n", args[i]);
                    continue;
                }
                DecompileResults res = dec.decompileFunction(f, 120, monitor);
                w.printf("// ==== %s at 0x%08x, %d bytes ====%n", f.getName(),
                         f.getEntryPoint().getOffset(), f.getBody().getNumAddresses());
                w.println(res.decompileCompleted() ? res.getDecompiledFunction().getC()
                                                   : "// failed: " + res.getErrorMessage());
            }
        }
    }
}
