# Question 7A — Stack Using Array: Balanced Parentheses

## Explanation

This program implements an **array-backed character stack** to check whether an expression has balanced parentheses. The only bracket pairs considered are:

```text
( )    { }    [ ]
```

The scan performs these steps:

1. Push every opening bracket `(`, `{`, or `[`.
2. On a closing bracket, check that the stack is not empty and that its top contains the matching opener.
3. Pop the matching opener.
4. Ignore every other character, including spaces, letters, digits, and operators.
5. At end-of-input, accept only if no opening brackets remain.

Correct nesting is checked, not merely equal counts. `[(])`, `((]`, `(]`, and `[}` are not balanced. A trailing newline read by `fgets` is removed.

## Sample input

```text
a + (b * {c + [d / e]}) + f
```

## Sample output

```text
Enter expression: Balanced
```

Other examples:

```text
[(])  -> Not Balanced
{[()]} -> Balanced
((a)  -> Not Balanced
a + b -> Balanced
```

## Time complexity

- **Time:** `O(n)`, where `n` is expression length
- **Space:** `O(n)` worst case for the stack, `O(1)` for an expression with no opening brackets
- **Expression buffer:** `1024` characters including the terminating `\0`; piped input must include a newline or EOF after shorter expressions when using interactive `fgets` input

## Compile and run

```sh
gcc -std=c11 -Wall -Wextra stack_array_balanced_parentheses.c -o stack_array_balanced_parentheses
./stack_array_balanced_parentheses
```
