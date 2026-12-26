// Gives the current program the structs, functions and globals collected by tools/ghidra_types.py, so that
// the decompiler shows our names. Run it with -readOnly before ExportDecompiled.java: nothing is saved.
// Usage (headless): -postScript ImportTypes.java <module>.types.txt
// @category Vietcong

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;

import java.nio.file.*;
import java.util.*;

public class ImportTypes extends GhidraScript {
    private final Map<String, Structure> structs = new HashMap<>();
    private DataTypeManager dtm;

    private DataType type(String c) {
        if (c.startsWith("*")) {
            DataType t = type(c.substring(1));
            return new PointerDataType(t == null ? VoidDataType.dataType : t, 4, dtm);
        }
        if (c.startsWith("[")) {
            int i = c.indexOf(']'), n = Integer.parseInt(c.substring(1, i));
            DataType t = type(c.substring(i + 1));
            return n < 1 || t == null || t.getLength() < 1 ? null : new ArrayDataType(t, n, t.getLength(), dtm);
        }
        if (c.startsWith("@")) return structs.get(c.substring(1));
        if (c.startsWith("?")) return Undefined.getUndefinedDataType(Integer.parseInt(c.substring(1)));
        switch (c) {
            case "v": return VoidDataType.dataType;
            case "i1": return CharDataType.dataType;
            case "u1": return ByteDataType.dataType;
            case "i2": return ShortDataType.dataType;
            case "u2": return UnsignedShortDataType.dataType;
            case "u4": return UnsignedIntegerDataType.dataType;
            case "i8": return LongLongDataType.dataType;
            case "f4": return FloatDataType.dataType;
            case "f8": return DoubleDataType.dataType;
            default: return IntegerDataType.dataType;
        }
    }

    @Override
    protected void run() throws Exception {
        List<String> lines = Files.readAllLines(Paths.get(getScriptArgs()[0]));
        dtm = currentProgram.getDataTypeManager();
        for (String l : lines) {
            String[] p = l.split("\\|", -1);
            if (p[0].equals("S"))
                structs.put(p[1], (Structure) dtm.addDataType(new StructureDataType(p[1], Integer.parseInt(p[2]), dtm), DataTypeConflictHandler.REPLACE_HANDLER));
        }
        Structure s = null, vt = null;
        String sname = "";
        int bad = 0, fields = 0, funcs = 0, globals = 0;
        Map<Structure, Structure> tables = new HashMap<>();
        for (String l : lines) {                                    // virtual tables first
            String[] p = l.split("\\|", -1);
            if (p[0].equals("S")) { s = structs.get(p[1]); sname = p[1]; vt = null; }
            else if (p[0].equals("V")) {
                int off = Integer.parseInt(p[1]);
                if (vt == null) {
                    vt = (Structure) dtm.addDataType(new StructureDataType(sname + "_vt", 0, dtm), DataTypeConflictHandler.REPLACE_HANDLER);
                    tables.put(s, vt);
                }
                if (vt.isZeroLength() || vt.getLength() < off + 4) vt.growStructure(off + 4 - (vt.isZeroLength() ? 0 : vt.getLength()));
                vt.replaceAtOffset(off, new PointerDataType(VoidDataType.dataType, 4, dtm), 4, p[2], null);
            }
        }
        for (String l : lines) {
            String[] p = l.split("\\|", -1);
            try {
                if (p[0].equals("S")) s = structs.get(p[1]);
                else if (p[0].equals("F")) {
                    int size = Integer.parseInt(p[3]);
                    DataType t = p[2].equals("vt") ? new PointerDataType(tables.get(s) == null ? VoidDataType.dataType : tables.get(s), 4, dtm) : type(p[2]);
                    if (t == null || t.getLength() != size) t = Undefined.getUndefinedDataType(1).getLength() == size ? Undefined1DataType.dataType
                        : new ArrayDataType(Undefined1DataType.dataType, size, 1, dtm);
                    s.replaceAtOffset(Integer.parseInt(p[1]), t, size, p[4], null);
                    fields++;
                } else if (p[0].equals("P")) {
                    if (function(p)) funcs++; else bad++;
                } else if (p[0].equals("G")) {
                    Address a = toAddr(Long.parseLong(p[1], 16));
                    DataType t = type(p[2]);
                    if (!p[3].isEmpty()) createLabel(a, p[3], true, SourceType.USER_DEFINED);
                    if (t != null && t.getLength() > 0) {
                        clearListing(a, a.add(t.getLength() - 1));
                        createData(a, t);
                        globals++;
                    }
                }
            } catch (Exception e) {
                if (bad++ < 15) println(l + ": " + e);
            }
        }
        println("ImportTypes: " + structs.size() + " structs, " + fields + " fields, " + funcs + " functions, " + globals + " globals, " + bad + " failed");
    }

    private boolean function(String[] p) throws Exception {
        Address a = toAddr(Long.parseLong(p[1], 16));
        Function f = getFunctionAt(a);
        if (f == null) f = createFunction(a, null);
        if (f == null) return false;
        SymbolTable st = currentProgram.getSymbolTable();
        Namespace ns = currentProgram.getGlobalNamespace();
        if (!p[3].isEmpty()) {
            ns = st.getNamespace(p[3], ns);
            if (ns == null) ns = st.createClass(currentProgram.getGlobalNamespace(), p[3], SourceType.USER_DEFINED);
            else if (!(ns instanceof GhidraClass) && ns.getSymbol().getSymbolType() == SymbolType.NAMESPACE) ns = st.convertNamespaceToClass(ns);
        }
        f.setParentNamespace(ns);
        boolean alias = false;                                      // several exports share the address
        for (Symbol y : st.getSymbols(a)) alias |= y.getName().equals(p[4]);
        if (!alias) f.setName(p[4], SourceType.USER_DEFINED);
        List<Variable> args = new ArrayList<>();
        Set<String> used = new HashSet<>(Arrays.asList("this"));
        if (!p[7].isEmpty()) for (String x : p[7].split(",")) {
            int i = x.indexOf(' ');
            DataType t = type(x.substring(0, i));
            String n = x.substring(i + 1);
            while (!used.add(n)) n += "_";
            args.add(new ParameterImpl(n, t == null || t.getLength() < 1 ? Undefined4DataType.dataType : t, currentProgram));
        }
        DataType r = type(p[5]);
        f.updateFunction("__" + p[2], new ReturnParameterImpl(r == null ? Undefined4DataType.dataType : r, currentProgram), args,
            Function.FunctionUpdateType.DYNAMIC_STORAGE_FORMAL_PARAMS, true, SourceType.USER_DEFINED);
        f.setVarArgs(p[6].equals("1") || p[6].equals("True"));
        return true;
    }
}
