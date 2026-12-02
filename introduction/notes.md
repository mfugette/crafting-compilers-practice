## Introduction Notes

- The term "little languages" refers to domain-specific languages such as YAML, SWIG, JSON, CSS, HTML, etc.
- "Self-hosting" refers to a compiler that operates via the language it itself is compiling.
- "Bootstrapping" refers to when you have a compiler for the language you are creating written in another language, and use it once to compile a compiler written in your own language, thus creating a self-hosted compiler.
    - e.g. I am creating language X, so I write a compiler for language X in language X, then use a compiler for language X written in language Y to compile it, resulting in a compiler for language X written in language X.

## Hello, world! - Java Edition

- This was as basic as basic gets, so I'll just show my code:

**Steps I ran:**

1. Install the JDK (in my case, JDK 25)
2. Write the class and main function
3. Enter parent folder via terminal
4. Run `javac [filename].java`\*; this compiles into `[filename].class` in the current directory
5. Run `java [filename]`
6. Hello, world!

\* In the case of this file, `filename` is `CraftingInterpretersJavaIntro`.

```java
public class CraftingInterpretersJavaIntro {
    public static void main() {
        System.out.println("Hello, world!");
    }
}
```

## C

- This made me realize that things aren't so bad in the world of web-dev. It also made me see that I'm nowhere near the programmer I should be.

### Pointers

I did not realize how rusty my knowledge of pointers had become (it's been nearly 8 years since I last had a reason to use them), so needless to say most of my time doing the challenge questions was spent re-learning this basic concept.

The following is a list of things I wrote down, not necessarily because I didn't already know them, but because I deal with them so infrequently that I thought it worthwhile to put onto paper to better etch into my brain.

**What I knew:**

- Pointer variables are simply variables that store a location in memory.

**What I forgot:**

- If memory addresses are to be thought of as numbers, they would be in the range of 0 to n-1.
- Executable programs consist of code (machine instructions corresponding to statements in the original C program) and data (variables in the original program).
- A variable may occupy one or more bytes of memory, so the address of the first byte is said to be the address of that variable.

**Why pointers?**

- Addresses might be represented by numbers, but their range of values may differ from that of integers, thus necessitating the use of pointer variables.
- Pointers are defined like any variable, except for the fact that they are preceded by an asterisk, such as in `int *p;`.
- `int *p` -> points to objects of type `int`
- `p` may, in some cases, point to a memory location that does not belong to a variable, hence the use of the term "object" (not to be confused with the OOP understanding).
- Pointers can point to other pointers, but they are typed; an `int *` should point to an `int`, an `int **` to an `int *`, and so on (`void *` being the exception).

### The Address Operator

- `&` is used to find the address of a variable.
- `&x` -> the address of `x` in memory

```c
int i, *p;
p = &i; // always assign p before use
```

- You can also initialize on declaration:

  ```c
  int i;
  int *p = &i;
  // or even
  int i, *p = &i;
  ```

- As long as `p` points to `i`, `*p` is an alias for `i`; changing one's value changes the other's as well.

### Working Through a Doubly Linked List
 
The challenge asks for a doubly linked list of *heap-allocated strings*, so each node owns its own copy of its string on the heap.
 
#### Defining a Node
 
```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
 
typedef struct Node
{
    char *data; // points to a heap-allocated string
    struct Node *next;
    struct Node *prev;
} Node;
```
 
> I originally had `char data[1]` here. That only has room for the `'\0'` terminator, so copying even `"A"` into it (two bytes: `'A'` + `'\0'`) overflowed the array. It only seemed to work because the padding the compiler adds before `next` absorbed the extra byte.
 
#### Creating a Node
 
Two allocations: one for the node itself, and one for its string.
 
```c
Node *new_node(char value[])
{
    Node *node = malloc(sizeof(Node));
    char *data = malloc(strlen(value) + 1); // +1 for the '\0'
    if (node == NULL || data == NULL)
    {
        fprintf(stderr, "Error: malloc failed in new_node()\n");
        exit(EXIT_FAILURE);
    }
    strcpy(data, value);
    node->data = data;
    node->next = NULL;
    node->prev = NULL;
    return node;
}
```
 
#### Printing the List
 
```c
void print_list(Node *head)
{
    Node *temp = head;
    while (temp != NULL)
    {
        printf("%s", temp->data);
        printf(temp->next != NULL ? " <-> " : "\n");
        temp = temp->next;
    }
}
```
 
> Always print data through `"%s"`. Passing it straight in as `printf(temp->data)` makes it the format string, so any `%` in the data gets read as a format specifier.
 
#### Building the List
 
Now that we know what a Node is and how to create one, let's begin building our doubly linked list:
 
```c
// Creating the first Node
Node *head = new_node("A"); // head holds the memory address of our first node
```
 
```c
// Linking the second Node
head->next = new_node("B");
head->next->prev = head;
```
 
Here's what memory looks like now, in a JSON-esque format with fake addresses:
 
```c
head = 0x001
 
0x001: { data: "A", prev: NULL,  next: 0x002 }
0x002: { data: "B", prev: 0x001, next: NULL  }
```
 
(`data` is also a pointer to its own string on the heap; I'm showing the string itself for readability.)
 
> I first drew this nested, with each node written *inside* the previous node's `next`. That's misleading: nodes don't live inside each other. Each one is its own `malloc`'d block, and `next`/`prev` just hold addresses. The nested drawing also falls apart the moment you expand `prev` the same way, because A → B → A → B → … never ends.
 
Let's go even further:
 
```c
// Linking the third Node to the second Node
head->next->next = new_node("C");
head->next->next->prev = head->next;
```
 
```c
head = 0x001
 
0x001: { data: "A", prev: NULL,  next: 0x002 }
0x002: { data: "B", prev: 0x001, next: 0x003 }
0x003: { data: "C", prev: 0x002, next: NULL  }
```
 
By this point a pattern is emerging: each node only knows about its immediate neighbors. `next` holds the address of the node after it, `prev` holds the address of the node before it, and that's all. The rest of the chain isn't stored in either one; it's reachable by following those pointers one hop at a time.
 
One more time (for now):
 
```c
// Linking the fourth Node to the third Node
head->next->next->next = new_node("D");
head->next->next->next->prev = head->next->next;
```
 
```c
head = 0x001
 
0x001: { data: "A", prev: NULL,  next: 0x002 }
0x002: { data: "B", prev: 0x001, next: 0x003 }
0x003: { data: "C", prev: 0x002, next: 0x004 }
0x004: { data: "D", prev: 0x003, next: NULL  }
```
 
We now have a doubly linked list containing four Nodes:
 
```
A <-> B <-> C <-> D
```
 
#### Inserting at the Start
 
Inserting at the start of the list is a fairly straightforward concept. First, we create a function that takes the list and the value of the new Node:
 
```c
Node *insert_at_start(Node *head, char value[]);
```
 
Then, create the new node:
 
```c
Node *n = new_node(value);
```
 
Point `n`'s `next` to the current head, and the current head's `prev` back to `n`. If the list is empty, `head` is `NULL` and there's no `prev` to set, so check first:
 
```c
n->next = head;
if (head != NULL)
    head->prev = n;
```
 
> My first version had `n->next->prev = n->next;`. Since `n->next` *is* `head`, that set `head->prev = head`, a node pointing back at itself, instead of at `n`.
 
Finally, returning `n` concludes the function:
 
```c
Node *insert_at_start(Node *head, char value[])
{
    Node *n = new_node(value);
 
    n->next = head;
    if (head != NULL)
        head->prev = n;
 
    return n;
}
```
 
Since `n` is the new head, the caller has to reassign `head` with what comes back:
 
```c
head = insert_at_start(head, "Z"); // Z <-> A <-> B <-> C <-> D
```