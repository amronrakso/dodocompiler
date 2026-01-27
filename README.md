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
