#include <stdio.h>
#include <ctype.h>
#include <string.h>

/* NAME: Rishit Agarwal
   REG NO: AP25110070245
   COURSE: CSE 102 - Data Structures Lab
   LAB TASK 5
*/

int stack[100];
int top = -1;

void display() {
    if (top == -1) {
        printf("Stack is empty.\n");
        return;
    }
    printf("Stack status (LIFO): ");
    for (int i = 0; i <= top; i++) {
        if (stack[i] > 32 && stack[i] < 127)
            printf("%c ", (char)stack[i]);
        else
            printf("%d ", stack[i]);
    }
    printf("\n");
}

void push(int val) {
    stack[++top] = val;
}

int pop() {
    if (top == -1) return -1;
    return stack[top--];
}

int peek() {
    if (top == -1) return -1;
    return stack[top];
}

int get_prec(char ch) {
    if(ch == '+' || ch == '-') return 1;
    if(ch == '*' || ch == '/') return 2;
    if(ch == '^') return 3;
    return 0;
}

// QUESTION A: STACK IMPLEMENTATION USING ARRAY
void questionA() {
    top = -1; 
    printf("\nQuestion A: Basic Stack Implementation\n");
    push(10);
    push(20);
    push(30);
    display();
    printf("Popped element: %d\n", pop());
    display();
}

// QUESTION B: INFIX TO POSTFIX CONVERSION
void questionB() {
    char infix[100], postfix[100];
    int k = 0;
    top = -1;
    printf("\nQuestion B: Infix to Postfix Conversion\n");
    printf("Enter infix: ");
    scanf("%s", infix);

    for(int i = 0; infix[i] != '\0'; i++) {
        char ch = infix[i];
        if(isalnum(ch)) {
            postfix[k++] = ch;
        } else if(ch == '(') {
            push(ch);
        } else if(ch == ')') {
            while(top != -1 && peek() != '(') postfix[k++] = pop();
            pop(); 
        } else {
            while(top != -1 && get_prec(peek()) >= get_prec(ch)) {
                postfix[k++] = pop();
            }
            push(ch);
        }
    }
    while(top != -1) postfix[k++] = pop();
    postfix[k] = '\0';
    printf("Postfix Result: %s\n", postfix);
}

// QUESTION C: IDE VALIDATION + INFIX TO POSTFIX
void questionC() {
    char infix[100], postfix[100];
    int k = 0, balanced = 1;
    top = -1;
    printf("\nQuestion C: IDE Validation and Conversion\n");
    printf("Enter infix expression: ");
    scanf("%s", infix);

    for(int i = 0; infix[i] != '\0'; i++) {
        char ch = infix[i];
        if(isalnum(ch)) {
            postfix[k++] = ch;
        } else if(ch == '(') {
            push(ch);
        } else if(ch == ')') {
            if (top == -1) {
                balanced = 0;
                break;
            }
            while(top != -1 && peek() != '(') postfix[k++] = pop();
            if (top == -1) { 
                balanced = 0;
                break;
            }
            pop(); 
        } else {
            while(top != -1 && get_prec(peek()) >= get_prec(ch)) {
                postfix[k++] = pop();
            }
            push(ch);
        }
    }
    while(top != -1) {
        if(peek() == '(') balanced = 0;
        postfix[k++] = pop();
    }
    postfix[k] = '\0';

    if(!balanced) printf("Error: Mismatched Parentheses detected!\n");
    else printf("Success. Postfix: %s\n", postfix);
}

// QUESTION D: POSTFIX EVALUATION
void questionD() {
    char exp[100];
    top = -1;
    printf("\nQuestion D: Postfix Evaluation\n");
    printf("Enter postfix: ");
    scanf("%s", exp);

    for(int i = 0; exp[i] != '\0'; i++) {
        if(isdigit(exp[i])) {
            push(exp[i] - '0');
        } else {
            int v2 = pop();
            int v1 = pop();
            switch(exp[i]) {
                case '+': push(v1 + v2); break;
                case '-': push(v1 - v2); break;
                case '*': push(v1 * v2); break;
                case '/': push(v1 / v2); break;
            }
        }
        display();
    }
    printf("Final Result: %d\n", pop());
}

int main() {
    questionA();
    questionB();
    questionC();
    questionD();
    return 0;
}