# Scope Stack & Static Link Trace

### Sample PL/0 Program
```pascal
var x, y;               (* Level 0: x @ -16, y @ -24 *)

procedure outer;        (* Level 0 symbol; body is Level 1 *)
  var y, z;             (* Level 1: y @ -16 (shadows global y!), z @ -24 *)

  procedure inner;      (* Level 1 symbol; body is Level 2 *)
    begin
      x := y + z;       (* x -> Level 0, y -> Level 1, z -> Level 1 *)
      call outer        (* outer -> Level 0 *)
    end;

  begin
    call inner          (* inner -> Level 1 *)
  end;

begin
  call outer            (* outer -> Level 0 *)
end.
```

### Compile-Time Scope Stack (Tracing inside `inner` at `current_level = 2`)

```text
CURRENT LEVEL = 2 (Inside `inner`)

  +------------------------------------------+

  | Scope Level 2 (inner)                    |  <-- Top of Stack (Search starts here)
  |  (empty - no local const/var/proc)       |
  +--------------------+---------------------+
                       | parent pointer
                       v
  +------------------------------------------+

  | Scope Level 1 (outer)                    |
  |  * y     : VAR,   L=1, offset=-16        |  <-- Finds `y` here! (dL = 2 - 1 = 1)
  |  * z     : VAR,   L=1, offset=-24        |  <-- Finds `z` here! (dL = 2 - 1 = 1)
  |  * inner : PROC,  L=1, label="proc_inner"|
  +--------------------+---------------------+
                       | parent pointer
                       v
  +------------------------------------------+

  | Scope Level 0 (main program)             |  <-- Bottom of Stack (Global)
  |  * x     : VAR,   L=0, offset=-16        |  <-- Finds `x` here! (dL = 2 - 0 = 2)
  |  * y     : VAR,   L=0, offset=-24        |  (Shadowed by Level 1 `y`)
  |  * outer : PROC,  L=0, label="proc_outer"|  <-- Finds `outer` here! (dL = 2 - 0 = 2)
  +------------------------------------------+
```

### Static Link Resolution Formula
For every identifier reference (`AssignStmt`, `IdentExpr`, `ReadStmt`, `CallStmt`):

$$\Delta L = \text{current\_level} - \text{symbol.level}$$

| Reference in `inner` (`L=2`) | Target Symbol | `symbol.level` | `ΔL` | Runtime ASM Static Link Action |
| :--- | :--- | :---: | :---: | :--- |
| `y` / `z` | `outer`'s `y` / `z` | `1` | `1` | Follow `[RBP - 8]` **once** to get `outer`'s `RBP`, then access `-16` / `-24`. |
| `x` | `main`'s `x` | `0` | `2` | Follow `[RBP - 8]` **twice** to get `main`'s `RBP`, then access `-16`. |
| `call outer` | `outer` | `0` | `2` | Follow `[RBP - 8]` **twice** to get `main`'s `RBP`, pass in `R10` as `outer`'s Static Link. |
