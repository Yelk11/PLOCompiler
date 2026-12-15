




# Data Flow Diagram



```mermaid
flowchart TD
    Source(["PL/0 Source (.pl0)"]) --> Lexer["Lexer / Scanner"]
    Lexer -->|Token Stream| Parser["Recursive Descent Parser"]
    Parser -->|Raw AST| SemAnalyzer["Semantic Analyzer"]
    
    Parser -.->|Builds / Populates| SymTable[("Symbol Table<br/>(Scopes, Lexical Levels & Stack Offsets)")]
    SymTable <-->|Validates & Resolves| SemAnalyzer
    
    SemAnalyzer -->|Annotated AST| CodeGen["Assembly Code Generator"]

    CodeGen -->|Emits Text| AsmFile(["Assembly File (.s / .asm)"])
    AsmFile --> Toolchain["Assembler & Linker<br/>(gcc, clang, or nasm + ld)"]
    Toolchain --> Executable(["Native Executable"])

    %% Styling
    classDef file fill:#e1f5fe,stroke:#0288d1,stroke-width:2px,color:#000
    classDef process fill:#f3e5f5,stroke:#7b1fa2,stroke-width:2px,color:#000
    classDef storage fill:#fff3e0,stroke:#f57c00,stroke-width:2px,color:#000

    class Source,AsmFile,Executable file
    class Lexer,Parser,SemAnalyzer,IR,CodeGen,Toolchain process
    class SymTable storage

```
