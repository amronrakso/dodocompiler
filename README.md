cat > README.md << 'EOF'
# DoDo Language — v0.1 Compiler Prototype

DoDo is a dual-form language for embedded and safety-critical systems:

- **DoDo-Markup**: HTML-like zones (`<brut>`, `<bad>`, `<well>`, `<corrected>`) capturing intent, hazards, and canonical patterns.
- **DoDo-C**: a safe, ownership-based core language executed only from `<corrected>`.

This repository contains a v0.1 prototype compiler in C:

- parses DoDo-Markup
- parses DoDo-C
- runs an ownership/safety checker
- regenerates `<corrected>` from `<well>` when needed
- interprets the final DoDo-C program

## Build

```sh
make
./dodo# DoDo-compiler
StrictErrorsFreeCompiler,utopianGoal...
## Credits

The DoDo language and the DoDo‑C compiler were created through a collaborative process between:

- **Edouardo** — architect, designer, and creator of the DoDo language, its philosophy, its markup system, its ownership model, and the entire conceptual framework.
- **Microsoft Copilot** — assisted in translating the design into a working C implementation, including:
  - the DoDo‑Markup parser
  - the DoDo‑C lexer
  - the DoDo‑C parser
  - the ownership and safety checker
  - the regeneration engine
  - the interpreter
  - the full compiler pipeline

All code was written interactively based on Edouardo’s specifications, constraints, and architectural decisions.  
Copilot served as a technical instrument to express the language exactly as designed.

This repository represents the first operational version of the DoDo compiler (v0.1).
We hope you find this project as fun to explore as we found it to create.
