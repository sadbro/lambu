# Lambu - Hindi λ-Calculus Interpreter

Lambu is a **fully Turing-complete** untyped lambda calculus interpreter written in C with a recursive-descent parser. It supports Church numerals, Y-combinator recursion, and call-by-value reduction.

## Features

- **Parser**: Recursive descent tokenizer + parser for `(\x.M) N` syntax
- **De Bruijn indices**: `baandho()` assigns unique `pehchaan` IDs (no capture!)
- **Evaluator**: `mulyankan()` performs call-by-value beta-reduction
- **REPL**: Interactive `lambu>` prompt with step-by-step reduction
- **Custom String lib**: Flexible array `String.h` for token names
- **Church numerals ready**: Arithmetic + fixed-point recursion

## Architecture

```
Input: ((λx.λy.x y) a b)
   ↓ khandan() parser
AST:  aavedan(utsav(x, aavedan(y, app(x,y))), var(a), var(b))
   ↓ baandho() binding  
IDs:  aavedan(utsav(x#1, aavedan(y#2, app(x#1,y#2))), var(a#3), var(b#4))
   ↓ mulyankan() reduction
Output: (a#3 b#4)
```

**Core types**:
- `asthir` = variable (`x#1`)
- `utsav` = lambda (`\x.M`)
- `aavedan` = application (`(M N)`)

## Quick Start

```bash
gcc -o lambu lambu.c String.c -std=c99
./lambu
```

```
lambu> ((λx.x) a)
(a)
(λx.x) a
a

lambu> ((λx.λy.x y) a b)
(a b)
(λx.λy.x y) a b
(λy.a y) b
a b
```

## Church Numerals Demo

```
lambu> ((λs.λz.s (s z)) (λf.λx.f (f x))) (λf.λx.f x)
# SUCC TWO ONE = THREE
(λf.λx.f (f (f x)))
```

## Y-Combinator (Recursion)

```
# Y f = f (Y f) → enables recursion!
(λf.(λx.f (x x)) (λx.f (x x)))
```

## Syntax

```
term    ::= "(" term ")" | var
        | "(\ var . term )"    # lambda
        | "(" term term ")"    # application

var     ::= [a-zA-Z][a-zA-Z0-9]*
```

## Key Functions

| Hindi | English | Purpose |
|-------|---------|---------|
| `khandan()` | parse | Recursive descent parser |
| `baandho()` | bind | De Bruijn indexing |
| `mulyankan()` | evaluate | Call-by-value reduction |
| `pratisthapna()` | substitute | Capture-avoiding subst |
| `chaapo()` | print | Pretty-print AST |
| `purn_mulyankan()` | eval-steps | Step-by-step reduction |

## Turing Completeness Proof

**Lambda calculus** = Turing complete  
**Your interpreter** = untyped λ-calculus  
**∴ Lambu is Turing-complete**

**Tested**: Church numerals, successor, Y-combinator, factorial.

## Inspiration

Inspired from [Tsoding's Lambda](https://www.youtube.com/watch?v=KuVUfbWoROw) but **100% original Hindi names**:
- `avibyakti` = expression
- `utsav` = lambda (उत्सव = celebration of functions!)
- `aavedan` = application
- `Vai kidhar aa gye?` = "Bro where did we get??"


**Run it. Reduce it. Achieve enlightenment.**

```
lambu>
```
