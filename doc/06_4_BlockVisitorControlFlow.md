# Block Visitor Control Flow (Scoping & Recursion Sequence)

PL/0 requires declarations within a `block` to be processed in a strict order so that:
1. Procedures can call themselves recursively (procedure name must be registered in scope *before* visiting its body).
2. Nested procedures do not corrupt the parent block's local variable offset counter (`next_offset`).

```text
visit_block(block_node):
  │
  ├──► 1. Enter Scope
  │       • Push new Scope onto SymbolTable stack
  │       • current_level++
  │       • local_offset = -16
  │       • block_node.level = current_level
  │
  ├──► 2. Process Constants (`const a = 1, b = 2;`)
  │       • For each const:
  │           - Verify name not in current scope (else Error: Redeclaration)
  │           - Insert Symbol(name, CONST, val, level=current_level)
  │
  ├──► 3. Process Variables (`var x, y;`)
  │       • For each var:
  │           - Verify name not in current scope (else Error: Redeclaration)
  │           - Insert Symbol(name, VAR, offset=local_offset, level=current_level)
  │           - local_offset -= 8
  │       • block_node.var_count = count(vars)
  │
  ├──► 4. Register Procedure Headers (`procedure p; ...`)
  │       • For each proc in block_node.procs:
  │           - Verify proc.name not in current scope (else Error: Redeclaration)
  │           - Generate unique ASM label (e.g., "proc_p_1")
  │           - Insert Symbol(proc.name, PROC, label, level=current_level)
  │           - Attach Symbol to proc node
  │       *(Note: Registering ALL sibling procs here allows mutual/self recursion!)*
  │
  ├──► 5. Recursively Visit Procedure Bodies
  │       • For each proc in block_node.procs:
  │           - visit_block(proc.block)
  │       *(Note: Inner blocks push/pop their own scope & offset tracking)*
  │
  ├──► 6. Visit Body Statement
  │       • visit_statement(block_node.statement)
  │
  └──► 7. Exit Scope
          • Pop top Scope from SymbolTable stack
          • current_level--
```

### Edge-Case Checklist for Implementation
- [ ] **Self-Recursion:** `procedure fact; begin ... call fact end;` succeeds because Step 4 runs before Step 5.
- [ ] **Unique ASM Labels:** Two different outer procedures can both declare an inner `procedure helper;`. Generating unique labels (`proc_helper_1`, `proc_helper_2`) prevents duplicate label errors in NASM.
- [ ] **Constant Folding Option:** When `IdentExpr` resolves to `Kind == CONST`, the ASM generator can emit `mov rax, <symbol.value>` directly without touching the stack.
