# PL/0 Decorated AST Specification

This AST is designed for **assembly code generation**. A semantic resolution pass enriches the raw syntax tree with lexical scope depth differences (`levelDiff`), stack frame offsets (`offset`), and unique procedure labels (`asmLabel`) so the code emitter can generate assembly without querying a symbol table.

## Node Definitions

```ts
// Resolved reference to a variable or constant
type SymbolRef =
  | { kind: "Var"; name: string; levelDiff: number; offset: number }
  | { kind: "Const"; name: string; value: number }

type Program = { block: Block }

type ConstDecl = { name: string; value: number }

type ProcDecl = {
  name: string
  asmLabel: string         // Unique assembly label (e.g., "proc_compute_1")
  block: Block
}

type Block = {
  consts: ConstDecl[]
  vars: string[]
  procs: ProcDecl[]
  frameSize: number        // Local variable slots to allocate on stack
  body: Stmt
}

type Stmt =
  | { kind: "Assign"; target: SymbolRef; value: Expr }
  | { kind: "Call"; proc: string; levelDiff: number; asmLabel: string }
  | { kind: "Seq"; stmts: Stmt[] }
  | { kind: "If"; cond: Cond; then: Stmt }
  | { kind: "While"; cond: Cond; body: Stmt }
  | { kind: "Read"; target: SymbolRef }
  | { kind: "Write"; value: Expr }

type Cond =
  | { kind: "Odd"; expr: Expr }

  | { kind: "RelOp"; op: "=" | "#" | "<" | "<=" | ">" | ">="; left: Expr; right: Expr }

type Expr =

  | { kind: "BinOp"; op: "+" | "-" | "*" | "/"; left: Expr; right: Expr }
  | { kind: "UnaryOp"; op: "+" | "-"; expr: Expr }
  | { kind: "Ident"; ref: SymbolRef }
  | { kind: "Number"; value: number }
```

## Example PL/0 Program

```pascal
const limit = 10;
var n, res;

procedure compute;
var temp;
begin
  temp := -n;
  if odd n then
    res := res + (temp * 2)
end;

begin
  ? n;
  res := 0;
  while n <= limit do
  begin
    call compute;
    n := n + 1
  end;
  ! res
end.
```

## Generated Decorated AST

```lisp
(Program
  (Block (frameSize 2)
    (Consts
      (Const limit 10))
    (Vars (n @0) (res @1))
    (Procs
      (Proc compute (label "proc_compute_1")
        (Block (frameSize 1)
          (Vars (temp @0))
          (Seq
            (Assign (Var temp :diff 0 :off 0)
              (UnaryOp - (Ident (Var n :diff 1 :off 0))))
            (If (Odd (Ident (Var n :diff 1 :off 0)))
              (Assign (Var res :diff 1 :off 1)
                (BinOp +
                  (Ident (Var res :diff 1 :off 1))
                  (BinOp *
                    (Ident (Var temp :diff 0 :off 0))
                    (Number 2)))))))))
    (Seq
      (Read (Var n :diff 0 :off 0))
      (Assign (Var res :diff 0 :off 1) (Number 0))
      (While (RelOp <= (Ident (Var n :diff 0 :off 0)) (Ident (Const limit 10)))
        (Seq
          (Call compute :diff 0 :label "proc_compute_1")
          (Assign (Var n :diff 0 :off 0)
            (BinOp + (Ident (Var n :diff 0 :off 0)) (Number 1)))))
      (Write (Ident (Var res :diff 0 :off 1))))))
```
