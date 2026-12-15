# Symbol Table

## Entry Fields (`Symbol`)
* **`name`** (`string`) — Identifier text from the source code.
* **`kind`** (`enum`) — Category of the identifier (`CONST`, `VAR`, or `PROC`).
* **`val` / `level`** (`int`)
  * `CONST`: Literal integer value.
  * `VAR` / `PROC`: Static lexical nesting depth (`0` = Global, `1, 2, 3...`).
* **`addr`** (`int`) — Memory or code location:
  * `CONST`: Unused (`0`).
  * `VAR`: Stack frame offset (starts at `3`).
  * `PROC`: Starting instruction index (`cx`).

## Table State Variables
* **`table`** (`Symbol[]`) — Contiguous array of symbol records.
* **`tx`** (`int`) — Top-of-stack index pointer.

## Operations
* **`init()`** — Initializes the table (`tx = 0`).
* **`push(symbol)`** — Increments `tx` and adds a new symbol entry to the top of the stack.
* **`pop(tx0)`** — Resets `tx = tx0` to discard local symbols upon exiting a scope.
* **`position(name)`** — Searches backward from `tx` to `1` to resolve an identifier (returns index or `0` if not found).
* **`exists_in_scope(name, tx0)`** — Checks from `tx` down to `tx0 + 1` to detect duplicate declarations in the current scope.
