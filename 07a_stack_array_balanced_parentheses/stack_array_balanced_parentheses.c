#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Check whether an opening bracket matches a closing bracket. */
int matching_open(char closing, char opening) {
    if (closing == ')') {
        return opening == '(';
    }
    if (closing == '}') {
        return opening == '{';
    }
    if (closing == ']') {
        return opening == '[';
    }
    return 0;
}

int is_opening(char c) {
    return c == '(' || c == '{' || c == '[';
}

int is_closing(char c) {
    return c == ')' || c == '}' || c == ']';
}

/*
 * Stack-based scan. Characters other than (), {}, and [] are ignored.
 * Returns 1 only if every opening bracket has a correctly ordered match.
 */
int is_balanced(const char *expression) {
    size_t length = strlen(expression);
    char *stack = (char *)malloc((length + 1) * sizeof(char));
    if (stack == NULL) {
        return -1;  /* Distinguish allocation failure from unbalanced input. */
    }

    int top = -1;

    for (size_t i = 0; expression[i] != '\0'; i++) {
        char c = expression[i];

        if (is_opening(c)) {
            stack[++top] = c;  /* Push opening bracket. */
        } else if (is_closing(c)) {
            if (top == -1 || !matching_open(c, stack[top])) {
                free(stack);
                return 0;  /* Closing bracket has no correct matching opener. */
            }
            top--;  /* Pop matching opening bracket. */
        }
    }

    int balanced = (top == -1);  /* No opening brackets may remain. */
    free(stack);
    return balanced;
}

int main(void) {
    char expression[1024];

    printf("Enter expression: ");
    if (fgets(expression, sizeof(expression), stdin) == NULL) {
        printf("Invalid input.\n");
        return 1;
    }

    /* Remove the trailing newline added by fgets, if present. */
    size_t length = strlen(expression);
    if (length > 0 && expression[length - 1] == '\n') {
        expression[length - 1] = '\0';
        length--;
    }
    if (length > 0 && expression[length - 1] == '\r') {
        expression[length - 1] = '\0';
    }

    int result = is_balanced(expression);
    if (result < 0) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    printf("%s\n", result ? "Balanced" : "Not Balanced");
    return 0;
}
