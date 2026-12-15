# PL/0 Semantic Analyzer Design (Target: Windows x64)

## 1. Activation Record (Stack Frame Layout)

Every procedure and the main program block share this exact stack frame layout.
- **Word Size:** 64-bit (8 bytes)
- **Static Link:** Passed by caller in `R10`, saved by callee at `[RBP - 8]`
- **Local Variables:** Allocated starting at `[RBP - 16]`, stepping by `-8`

```text
High Addresses
+---------------------------------------+

| Caller's Stack Frame                  |
+---------------------------------------+

| Return Address                        |  [RBP + 8]  (Pushed by `call`)
+---------------------------------------+

| Saved Old RBP (Dynamic Link)          |  [RBP + 0]  <-- Current RBP
+---------------------------------------+

| Static Link (Enclosing Scope's RBP)   |  [RBP - 8]  (Passed in R10 by caller)
+---------------------------------------+

| Local Variable 1                      |  [RBP - 16] <-- SA assigns offset = -16
+---------------------------------------+

| Local Variable 2                      |  [RBP - 24] <-- SA assigns offset = -24
+---------------------------------------+

| ...                                   |  [RBP - 8*(k+1)]
+---------------------------------------+

| [8-byte Alignment Padding if needed]  |  Keeps stack 16-byte aligned
+---------------------------------------+

| Windows x64 Shadow Space (32 bytes)   |  Reserved at bottom for printf/scanf
+---------------------------------------+
Low Addresses (RSP)
```

### Offset Calculation Rules (Semantic Analyzer)
1. On `enter_scope()`: reset `next_offset = -16`.
2. For each `var` declaration: assign `symbol.offset = next_offset`, then `next_offset -= 8`.
3. Record `var_count` on the `Block` AST node so ASM generation can calculate total frame size (`align16((var_count + 1) * 8) + 32`).

---

