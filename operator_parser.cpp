
#include <bits/stdc++.h>
using namespace std;

#define MAX 100

// 1 = >, 0 = <, 2 = Accept, -1 = Invalid
int op_table[8][8] = {
    //  i   +   -   *   /   (   )   $
    { -1,  1,  1,  1,  1,  -1,  1,  1 }, // i
    {  0,  1,  1,  0,  0,  0,  1,  1 }, // +
    {  0,  1,  1,  0,  0,  0,  1,  1 }, // -
    {  0,  1,  1,  1,  1,  0,  1,  1 }, // *
    {  0,  1,  1,  1,  1,  0,  1,  1 }, // /
    {  0,  0,  0,  0,  0,  0,  2, -1 }, // (
    { -1,  1,  1,  1,  1, -1,  1,  1 }, // )
    {  0,  0,  0,  0,  0,  0, -1,  2 }  // $
};

int assign_op_num(char x){
    if (x == 'i') return 0;
    if (x == '+') return 1;
    if (x == '-') return 2;
    if (x == '*') return 3;
    if (x == '/') return 4;
    if (x == '(') return 5;
    if (x == ')') return 6;
    if (x == '$') return 7;

    return -1;
}

int operator_compare(char x, char y){
    int a = assign_op_num(x);
    int b = assign_op_num(y);

    if (a == -1 || b == -1)
        return -1;

    return op_table[a][b];
}

char top_terminal(char stack[], int top){
    for (int i = top; i >= 0; i--){
        if (stack[i] == 'i' || stack[i] == '+' ||
            stack[i] == '-' || stack[i] == '*' ||
            stack[i] == '/' || stack[i] == '(' ||
            stack[i] == ')' || stack[i] == '$')
            return stack[i];
    }

    return '$';
}

int reduce(char stack[], int *top){

    // E -> i
    if (stack[*top] == 'i'){
        stack[*top] = 'E';
        return 1;
    }

    // E -> (E)
    if (*top >= 2 &&
        stack[*top] == ')' &&
        stack[*top - 1] == 'E' &&
        stack[*top - 2] == '('){

        *top -= 2;
        stack[*top] = 'E';
        return 1;
    }

    // E -> E op E
    if (*top >= 2 &&
        stack[*top] == 'E' &&
        (stack[*top - 1] == '+' ||
         stack[*top - 1] == '-' ||
         stack[*top - 1] == '*' ||
         stack[*top - 1] == '/') &&
        stack[*top - 2] == 'E'){

        *top -= 2;
        stack[*top] = 'E';
        return 1;
    }

    return 0;
}

void display_stack(char stack[], int top){
    for (int i = 0; i <= top; i++)
        cout << stack[i];
}

int main(){

    char input[MAX];
    char stack[MAX];

    int top = 0;
    int ip = 1;
    int step = 1;

    cout << "Enter expression enclosed between $ and use i for operand:\n";
    cout << "Expression: ";
    cin >> input;

    int len = strlen(input);

    if (input[0] != '$' || input[len - 1] != '$'){
        cout << "\nInvalid expression format.\n";
        cout << "Expression must start and end with '$'.\n";
        return 0;
    }

    stack[0] = '$';

    cout << "\nOperator Precedence Table:\n\n";

    cout << "       i   +   -   *   /   (   )   $\n";

    char terminals[] = {'i','+','-','*','/','(',')','$'};

    for (int i = 0; i < 8; i++){
        cout << terminals[i] << "     ";

        for (int j = 0; j < 8; j++)
            cout << op_table[i][j] << "    ";

        cout << endl;
    }

    cout << "\nParsing Steps:\n\n";

    cout << "Step   Stack           Input           Action\n";
    cout << "------------------------------------------------\n";

    while (1){

        char terminal = top_terminal(stack, top);
        char current = input[ip];

        int relation = operator_compare(terminal, current);

        cout << step++ << "      ";

        display_stack(stack, top);

        cout << "\t\t" << input + ip << "\t\t";

        if (relation == 2){
            cout << "ACCEPT\n";
            break;
        }

        if (relation == 0){

            stack[++top] = current;
            ip++;

            cout << "SHIFT\n";
        }
        else if (relation == 1){

            if (reduce(stack, &top))
                cout << "REDUCE\n";
            else{
                cout << "REJECT\n";
                break;
            }
        }
        else{
            cout << "REJECT\n";
            break;
        }
    }

    return 0;
}