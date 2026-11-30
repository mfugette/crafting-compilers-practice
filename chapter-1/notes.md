## A Map of the Territory Notes

## Scanning

- **Scanning**, also known as **lexing** or **lexical analysis**, is the first step in designing a programming language.
    - A **scanner** (or **lexer**) takes in the linear stream of characters and chunks them together into a series of **tokens**.
    - Tokens may be single characters such as *(* and *,*, or several characters long as is the case for numbers like *123* or string literals such as *"Hello, world!"* or identifiers such as *min*.
    - When the scanner encounters meaningless characters (whitespace, comments, etc) it usually discards them, leaving a clean sequence of meaningful tokens.

## Parsing

- **Parsing** is where our syntax gets a **grammar**, or the ability to compose larger expressions and statements out of smaller parts.
- A **parser** takes the flat sequence of tokens and builds a tree structure that mirrors the nested nature of the grammar.
    - These trees have a couple different names; **parse tree** or **abstract syntax tree** for instance.
- Many techniques used today to parse programming languages were initially used to parse *human* languages by AI researchers in an effort to get computers to talk to us.
- The parser also is what reports **syntax errors**.

## Static analysis

- The first bit of analysis that most languages do is called **binding** or **resolution**.
    - For each **identifier**, find out where that name is defined and wire the two together.
    - **Scope**: The region of source code where a certain name can be used to refer to a certain declaration.
- For statically typed languages, this is where we type check.
- First, find out where a given name is declared. Then, we can figure out its type.
    - Take the expression `a + b`. Once we know where `a` and `b` are declared, we can figure out their types.
    - If the types do not support being added to each other, we then report a **type error**.

**Where is this stuff stored?**

- Often, right back in the **attributes** on the syntax tree itself.
- Other times, in a **symbol table** where the keys to the table are identifiers (names of variables and declarations), and the values associated with each key tell us what the given identifier refers to.
- The most powerful bookkeeping tool is to transform the tree into an entirely new data structure that more directly expresses the semantics of the code.

- Everything up to this point is considered the **front end** of the implementation.

## Intermediate representations

...to be continued