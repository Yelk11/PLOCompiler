## 3. Annotated AST Transformation ("Before & After")

The Semantic Analyzer walks the raw AST produced by the parser, validates semantic rules, and attaches resolved `Symbol` pointers and `ΔL` (level difference) metadata directly onto the AST nodes. This decouples the ASM generator from the symbol table.

### Example Statement: `x := y + 5` (Inside `inner` at `Level = 2`)

```text
PARSER OUTPUT (Raw AST)                    SA OUTPUT (Decorated AST)
-----------------------                    -------------------------
AssignStmt                                 AssignStmt
 ├── target_name: "x"                       ├── target_name: "x"
 └── value: BinaryExpr(+)                   ├── target_sym:  *Symbol(x, VAR, L=0, M=-16)
      ├── left: IdentExpr("y")              ├── level_diff:  2
      └── right: NumberExpr(5)              └── value: BinaryExpr(+)
                                                 ├── left: IdentExpr("y")
                                                 │    ├── sym:        *Symbol(y, VAR, L=1, M=-16)
                                                 │    └── level_diff: 1
                                                 └── right: NumberExpr(5)
```

### Required AST Node Annotations (Contract for ASM Generator)

| AST Node | New Fields Added by SA | Semantic Validation Rules Enforced |
| :--- | :--- | :--- |
| **`Block`** | `var_count` (int)<br>`level` (int) | • No duplicate identifiers (`const`, `var`, or `procedure`) within the same block. |
| **`ProcDecl`** | `sym` (`*Symbol` with unique ASM label) | • Procedure name must be unique in its enclosing block.<br>• Unique label generated (e.g., `proc_<name>_<id>`) to avoid collisions between same-named nested procs. |
| **`AssignStmt`** | `target_sym` (`*Symbol`)<br>`level_diff` (`ΔL`) | • Identifier must exist in scope.<br>• `target_sym.kind` **must** be `VAR` (cannot assign to `CONST` or `PROC`). |
| **`CallStmt`** | `proc_sym` (`*Symbol`)<br>`level_diff` (`ΔL`) | • Identifier must exist in scope.<br>• `proc_sym.kind` **must** be `PROC` (cannot call `CONST` or `VAR`). |
| **`ReadStmt` (`?`)** | `target_sym` (`*Symbol`)<br>`level_diff` (`ΔL`) | • Identifier must exist in scope.<br>• `target_sym.kind` **must** be `VAR`. |
| **`IdentExpr`** | `sym` (`*Symbol`)<br>`level_diff` (`ΔL`) | • Identifier must exist in scope.<br>• `sym.kind` **must** be `VAR` or `CONST` (cannot use `PROC` in expressions). |

---

