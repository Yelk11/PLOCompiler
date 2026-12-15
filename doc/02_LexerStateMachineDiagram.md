
| Current State | Input Character | Next State | Token Emitted |
| :--- | :--- | :--- | :--- |
| `Start` | whitespace (`\s`, `\t`, `\n`) | `Start` | Ignore / skip |
| `Start` | `EOF` | *(Halt)* | Emit `EOF` |
| `Start` | letter (`a-z`, `A-Z`) | `InIdent` | Buffer char |
| `Start` | digit (`0-9`) | `InNumber` | Buffer char |
| `Start` | single-char (`+ - * / = . , ; ( ) #`) | `Start` | Emit single-char token |
| `Start` | `:` | `SawColon` | Advance |
| `Start` | `<` | `SawLess` | Advance |
| `Start` | `>` | `SawGreater` | Advance |
| `Start` | other / unknown | `Start` | Report lexical error |
| `InIdent` | letter or digit | `InIdent` | Buffer char |
| `InIdent` | other | `Start` | Retract; emit `KEYWORD` or `IDENT` |
| `InNumber` | digit (`0-9`) | `InNumber` | Buffer char |
| `InNumber` | other | `Start` | Retract; emit `NUMBER` |
| `SawColon` | `=` | `Start` | Emit `:=` (`ASSIGN`) |
| `SawColon` | other | `Start` | Retract; report invalid `:` error |
| `SawLess` | `=` | `Start` | Emit `<=` (`LEQ`) |
| `SawLess` | `>` | `Start` | Emit `<>` (`NEQ`) |
| `SawLess` | other | `Start` | Retract; emit `<` (`LSS`) |
| `SawGreater` | `=` | `Start` | Emit `>=` (`GEQ`) |
| `SawGreater` | other | `Start` | Retract; emit `>` (`GTR`) |
