// Exports Ghidra's decompiler output for every function of the current program
// into one text file (reference material for hand decompilation).
// Usage (headless): -postScript ExportDecompiled.java <output-file>
// @category Vietcong

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;

import java.io.PrintWriter;
import java.util.ArrayList;
import java.util.List;
import java.util.concurrent.atomic.AtomicInteger;

public class ExportDecompiled extends GhidraScript {
    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        String out = args.length > 0 ? args[0] : currentProgram.getName() + ".decomp.c";
        List<Function> todo = new ArrayList<>();
        for (Function f : currentProgram.getFunctionManager().getFunctions(true))
            if (!f.isThunk() && !f.isExternal()) todo.add(f);
        String[] text = new String[todo.size()];
        AtomicInteger next = new AtomicInteger();
        Thread[] pool = new Thread[8];                  // every thread has its own decompiler process
        for (int k = 0; k < pool.length; k++) {
            pool[k] = new Thread(() -> {
                DecompInterface ifc = new DecompInterface();
                ifc.openProgram(currentProgram);
                for (int i; (i = next.getAndIncrement()) < text.length && !monitor.isCancelled();) {
                    DecompileResults r = ifc.decompileFunction(todo.get(i), 60, monitor);
                    text[i] = r != null && r.decompileCompleted() ? r.getDecompiledFunction().getC() : "// decompilation failed";
                }
                ifc.dispose();
            });
            pool[k].start();
        }
        for (Thread t : pool) t.join();
        try (PrintWriter w = new PrintWriter(out, "UTF-8")) {
            for (int i = 0; i < text.length; i++) {
                Function f = todo.get(i);
                w.printf("// ===== %s @ 0x%s size=%d =====%n", f.getName(true),
                         f.getEntryPoint(), f.getBody().getNumAddresses());
                w.println(text[i]);
            }
        }
        println("wrote " + out);
    }
}
