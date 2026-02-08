#include <bits/stdc++.h>
#include <graphics.h>
#include <iostream>
#include <string>
#include <vector>
#include <stack>
#include <unordered_set>
#include <cmath>
#include "winbgim.h"

using namespace std;


struct Node
{
    string value;
    Node* left;
    Node* right;

    Node(string val) : value(val), left(nullptr), right(nullptr) {}
    Node(string val, Node* l, Node* r) : value(val), left(l), right(r) {}
};

int gcd(int a, int b)
{
    while (b != 0)
    {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return abs(a); // Returnăm mereu valoarea pozitivă
}
// Funcția pentru verificarea dacă un caracter este operator
bool isOperator(char c)
{
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}
bool isLeftAssociative(char op)
{
    // Operatorii `+`, `-`, `*`, `/` și `%` sunt asociativi la stânga
    return op == '+' || op == '-' || op == '*' || op == '/' || op == '%';
}

// Funcția pentru verificarea funcțiilor matematice
bool isFunction(const string& s)
{
    return s == "sin" || s == "cos" || s == "tan" || s == "cot" ||
           s == "ln" || s == "log" || s == "arcsin" || s == "arccos" ||
           s == "arctan" || s == "arccot" || s == "-sin" || s == "-cos" ||
           s == "-tan" || s == "-cot" || s == "-ln" || s == "-log" ||
           s == "-arcsin" || s == "-arccos" || s == "-arctan" || s == "-arccot" || s == "sqrt" || s== "-sqrt";
}

// Funcția pentru prioritatea operatorilor
int precedence(char op)
{
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    if (op == '^') return 3;
    return 0;
}

// Conversie din infix în postfix
vector<string> infixToPostfix(const string& expr)
{
    stack<string> operators;
    vector<string> postfix;
    string token;

    for (size_t i = 0; i < expr.length(); i++)
    {
        char c = expr[i];

        if (isspace(c)) continue;

        if (isdigit(c) || c == 'x' || c == 'e' || (c == '-' && !isalpha(expr[i + 1]) && (i == 0 || expr[i - 1] == '(' || isOperator(expr[i - 1]))))
        {

            token += c;

            while (i + 1 < expr.length() && (isdigit(expr[i + 1]) || expr[i + 1] == '.'))
            {
                //aici numere cum ar fi 22x32 vor fi luate in considerare => de modificat pe viitor :)
                token += expr[++i];
            }

            postfix.push_back(token);
            token.clear();
        }
        else if(isalpha(c) || (c == '-' && (i == 0 || expr[i - 1] == '(' || isOperator(expr[i - 1]) && isalpha(expr[i + 1]))))
        {

            token += c;

            while (i + 1 < expr.length() && isalpha(expr[i + 1]))
            {
                token += expr[++i];
            }


            //Pt cand avem logaritm cu baza o functie ex: log_x^2(4)  SAU log_sin(x)(4)
            if(token=="log" || token == "-log")
            {
                cout<<"aici" << endl;
                string temp;
                i++;
                while(isalpha(expr[i+1]) || isdigit(expr[i+1]) || isOperator(expr[i+1]) || expr[i+1] == ')'
                        || ( expr[i+1] == '(' && (isalpha(expr[i]) || isOperator(expr[i]))) )
                {
                    temp += expr[++i];
                }

                vector<string> logTemp;
                logTemp = infixToPostfix(temp);

                for (const string& x : logTemp)
                    postfix.push_back(x);


            }
            if(token =="-e")
            {
                postfix.push_back(token);
            }
            if(token =="-x")
            {
                postfix.push_back(token);
            }
            else
                operators.push(token);

            token.clear();

        }
        else if (c == '(')
        {
            operators.push(string(1, c));
        }
        else if (c == ')')
        {
            while (!operators.empty() && operators.top() != "(")
            {
                postfix.push_back(operators.top());
                operators.pop();
            }
            operators.pop();
            if (!operators.empty() && isFunction(operators.top()))
            {
                postfix.push_back(operators.top());
                operators.pop();
            }
        }
        else if (isOperator(c))
        {
            while (!operators.empty() &&
                    (precedence(operators.top()[0]) > precedence(c) ||
                     (precedence(operators.top()[0]) == precedence(c) && isLeftAssociative(c))))
            {
                postfix.push_back(operators.top());
                operators.pop();
            }
            operators.push(string(1, c));
        }
    }


    while (!operators.empty())
    {
        postfix.push_back(operators.top());
        operators.pop();
    }
    for (const string& token : postfix)
    {
        cout << token << " ";
    }
    cout << endl << endl;
    return postfix;
}

// Construirea arborelui din expresia postfixată
Node* buildExpressionTree(const vector<string>& postfix)
{

    stack<Node*> stk;


    for (const string& token : postfix)
    {
        cout << "tokenul e    " << token << endl;
        if (isOperator(token[0]) && !isdigit(token[1]) && !isalpha(token[1]) || isFunction(token))
        {
            Node* node = new Node(token);
            cout << "am facut nod pt  " << token << endl;
            if (isFunction(token) && token!="log" && token!="-log")
            {
                cout << "am facut in jos cu  " << stk.top()->value << endl;
                node->left = stk.top();
                stk.pop();
            }
            else
            {
                cout << "am facut nod in dreapta cu  " << stk.top()->value << endl;
                node->right = stk.top();
                stk.pop();
                cout << "am facut nod in stanga cu  " << stk.top()->value << endl;
                node->left = stk.top();
                stk.pop();
            }
            stk.push(node);
        }
        else
        {
            stk.push(new Node(token));
        }
    }
    cout << "radacina este  " << stk.top()->value << endl << endl << endl << endl << endl;
    return stk.top();
}

// Derivarea arborelui de expresii
Node* differentiate(Node* root)
{
    if (!root) return nullptr;

    // Cazuri pentru termeni care nu au copii
    if (!root->left && !root->right)
    {
        if (root->value == "x") return new Node("1");
        if (root->value == "-x") return new Node("-1");
        else return new Node("0");
    }


    // Derivarea operatorilor binari
    if (root->value == "+")
    {
        return new Node("+", differentiate(root->left), differentiate(root->right));
    }
    if (root->value == "-")
    {
        return new Node("-",
                        differentiate(root->left),
                        differentiate(root->right));
    }
    if (root->value == "*")
    {
        return new Node("+",
                        new Node("*", differentiate(root->left), root->right),
                        new Node("*", root->left, differentiate(root->right)));
    }
    if (root->value == "/")
    {
        return new Node("/",
                        new Node("-",
                                 new Node("*", differentiate(root->left), root->right),
                                 new Node("*", root->left, differentiate(root->right))),
                        new Node("*", root->right, root->right));
    }




    if (root->value == "^")
    {

        // Cazul ambii operanzi sunt numere constante
        if (all_of(root->left->value.begin(), root->left->value.end(), ::isdigit) &&
                all_of(root->right->value.begin(), root->right->value.end(), ::isdigit))
        {

            return new Node("0"); // Derivata unei constante este 0

        }

        // Regula pentru derivata a^x: a^x * ln(a)
        if (all_of(root->left->value.begin(), root->left->value.end(), ::isdigit))
        {
            cout << "cazul a^x "<< endl;
            return new Node("*", root,
                            new Node("*", new Node("ln", root->left,nullptr), differentiate(root->right))); //  a^x * ln(a) * u(x)'
        }

        // Regula pentru x^n (n numeric constant)
        if (all_of(root->right->value.begin(), root->right->value.end(), ::isdigit))
        {
            cout << "cazul x^n "<< endl;
            int exponent = stoi(root->right->value);

            if(root->left->value == "x" || root->left->value == "-x")
                return new Node("*",
                                new Node(to_string(exponent)),
                                new Node("^", root->left, new Node(to_string(exponent - 1))));

            else
                return new Node("*", root->right,                                                       // n
                                new Node("*",
                                         new Node("^", root->left, new Node(to_string(exponent-1))), // x^n-1
                                         differentiate(root->left)));                                // u(x)'

        }

        // Regula pentru e^x
        if(root->left->value == "e")
            return new Node("*", root, differentiate(root->right));

        if( isFunction(root->left->value) || root->left->value == "x" || root->left->value == "-x"
                || root->left->value == "+" || root->left->value == "-" || root->left->value == "*"  || root->left->value == "/"
                || root->left->value == "^")
        {

            return differentiate( new Node("^", new Node("e"),
                                           new Node("*", new Node("ln", root->left, nullptr),
                                                    root->right) ) );
        }

    }

    // Derivarea funcțiilor radical
    if (root->value == "sqrt")
    {
        return new Node("/", differentiate(root->left),
                        new Node("*", new Node("2"),
                                 new Node("sqrt", root->left, nullptr)));
    }
    if (root->value == "-sqrt")
    {
        return new Node("*", new Node("-1"),
                        new Node("/", differentiate(root->left),
                                 new Node("*", new Node("2"),
                                          new Node("sqrt", root->left, nullptr))));
    }



    // Derivarea funcțiilor trigonometrice
    if (root->value == "sin")
    {
        return new Node("*", new Node("cos", root->left, nullptr), differentiate(root->left));
    }
    if (root->value == "cos")
    {
        return new Node("*", new Node("-1"),
                        new Node("*", new Node("sin", root->left, nullptr), differentiate(root->left)));
    }

    if (root->value == "tan")
    {
        return new Node("*",
                        new Node("/", new Node("1"), new Node("^", new Node("cos", root->left, nullptr), new Node("2"))),
                        differentiate(root->left));
    }
    if (root->value == "cot")
    {
        return new Node("*",
                        differentiate(root->left),
                        new Node("/", new Node("-1"), new Node("^", new Node("sin", root->left, nullptr), new Node("2"))));
    }

    if (root->value == "arcsin")
    {
        return new Node("/",
                        differentiate(root->left),
                        new Node("sqrt", new Node("-", new Node("1"), new Node("^", root->left, new Node("2"))), nullptr));
    }

    if (root->value == "arccos")
    {
        return new Node("/",new Node("*", new Node("-1"),
                                     differentiate(root->left)),
                        new Node("sqrt", new Node("-", new Node("1"), new Node("^", root->left, new Node("2"))), nullptr));
    }

    if (root->value == "arctan")
    {
        return new Node("/",
                        differentiate(root->left),
                        new Node("+", new Node("1"), new Node("^", root->left, new Node("2"))));
    }

    if (root->value == "arccot")
    {
        return new Node("/", new Node("*", new Node("-1"), differentiate(root->left)),
                        new Node("+", new Node("1"), new Node("^", root->left, new Node("2"))));
    }

    if (root->value == "ln")
    {
        return new Node("/", differentiate(root->left), root->left);
    }
    if (root->value == "log")
    {
        // Derivata log_a(x) este 1 / (x * ln(a))
        Node* base = root->left;  // Baza logaritmului (a)
        Node* argument = root->right;  // Argumentul logaritmului (x)

        if(base->value == argument->value)
            return new Node("0");

        //char operand = root->left->value.c_str();    || isOperator(operand)

        if( isFunction(root->left->value) || root->left->value == "x" || root->left->value == "-x"  || root->left->value == "+"
                || root->left->value == "-" || root->left->value == "*"  || root->left->value == "/" || root->left->value == "^" )
        {

            /// Node* schimbareDeBaza = new Node("/", new Node("ln", argument, nullptr), new Node("ln", base, nullptr));
            return differentiate(  new Node("/", new Node("ln", argument, nullptr), new Node("ln", base, nullptr)) );

        }


        // ln(a)
        Node* lnBase = new Node("ln", base, nullptr);

        // Calculăm 1 / (x * ln(a))

        return new Node("/", differentiate(argument), new Node("*", argument, lnBase));  // 1 / (x * ln(a)) * u(x)'

    }

    if (root->value == "-sin")
    {
        return new Node("*", new Node("-cos", root->left, nullptr), differentiate(root->left));
    }
    if (root->value == "-cos")
    {
        return new Node("*", new Node("sin", root->left, nullptr), differentiate(root->left));
    }

    if (root->value == "-tan")
    {
        return new Node("*",
                        new Node("/", new Node("-1"), new Node("^", new Node("cos", root->left, nullptr), new Node("2"))),
                        differentiate(root->left));
    }
    if (root->value == "-cot")
    {
        return new Node("*",
                        differentiate(root->left),
                        new Node("/", new Node("1"), new Node("^", new Node("sin", root->left, nullptr), new Node("2"))));
    }
    if (root->value == "-arcsin")
    {
        return new Node("/",new Node("*", new Node("-1"),
                                     differentiate(root->left)),
                        new Node("sqrt", new Node("-", new Node("1"), new Node("^", root->left, new Node("2"))), nullptr));
    }

    if (root->value == "-arccos")
    {
        return new Node("/",
                        differentiate(root->left),
                        new Node("sqrt", new Node("-", new Node("1"), new Node("^", root->left, new Node("2"))), nullptr));
    }

    if (root->value == "-arctan")
    {
        return new Node("/", new Node("*", new Node("-1"), differentiate(root->left)),
                        new Node("+", new Node("1"), new Node("^", root->left, new Node("2"))));
    }

    if (root->value == "-arccot")
    {
        return new Node("/",
                        differentiate(root->left),
                        new Node("+", new Node("1"), new Node("^", root->left, new Node("2"))));
    }


    if (root->value == "-ln")
    {
        return new Node("/", new Node("*", new Node("-1"), differentiate(root->left)), root->left);
    }
    if (root->value == "-log")
    {
        Node* base = root->left;  // Baza logaritmului (a)
        Node* argument = root->right;  // Argumentul logaritmului (x)

        // ln(base) = natural logaritm al bazei
        Node* lnBase = new Node("ln", base, nullptr);

        if( isFunction(root->left->value) || root->left->value == "x" || root->left->value == "-x"  || root->left->value == "+"
                || root->left->value == "-" || root->left->value == "*"  || root->left->value == "/" || root->left->value == "^" )
        {


            return differentiate( new Node("*", new Node("-1"), new Node("/", new Node("ln", argument, nullptr), new Node("ln", base, nullptr))) );

        }

        return new Node("/", new Node("*", new Node("-1"), differentiate(argument)), new Node("*", argument, lnBase)); // 1 * u(x)' / (u(x) * ln(a))

    }

    return nullptr;
}

// Convertim arborele într-o expresie infixată
void treeToInfix(Node* root, string& result, int parentPrecedence = 0, bool isRoot = true)
{
    if (!root) return;

    // Dacă este o funcție matematică (e.g., sin, cos, ln)
    if (isFunction(root->value))
    {
        if (root->value == "log" || root->value == "-log")
        {
            result += root->value + "_";
            treeToInfix(root->left, result, 0, false);
            result += "(";
            treeToInfix(root->right, result, 0, false);
            result += ")";
            return;
        }
        else
        {
            result += root->value + "("; // Adaugă numele funcției și paranteza deschisă
            treeToInfix(root->left, result, 0, false); // Procesăm argumentul funcției
            result += ")"; // Adaugă paranteza închisă
            return;
        }
    }

    // Dacă este un operator, putem avea nevoie de paranteze
    if (isOperator(root->value[0]))
    {
        char currentOp = root->value[0]; // Presupunem că operatorul este un singur caracter
        int currentPrecedence = precedence(currentOp);

        // Determinăm dacă operatorul curent necesită paranteze
        bool needParens = !isRoot && (currentPrecedence < parentPrecedence ||
                                      (currentOp == '/' && root->right && isOperator(root->right->value[0])));

        if (needParens) result += "(";

        // Procesăm operandul stâng
        treeToInfix(root->left, result, currentPrecedence, false);

        // Adăugăm operatorul
        result += root->value;

        // Procesăm operandul drept
        treeToInfix(root->right, result, (currentOp == '/' ? currentPrecedence + 1 : currentPrecedence), false);

        if (needParens) result += ")";
    }
    else
    {
        // Dacă nu este operator și nu este funcție, adăugăm valoarea
        result += root->value;
    }
}

// Structură pentru stiva
struct Stack
{
    vector<char> elements;

    void push(char c)
    {
        elements.push_back(c);
    }
    void pop()
    {
        if (!elements.empty()) elements.pop_back();
    }
    char top() const
    {
        return elements.empty() ? '\0' : elements.back();
    }
    bool isEmpty() const
    {
        return elements.empty();
    }
};

// Funcția pentru verificarea validității unei expresii matematice
bool isValidFunction(const string &expr)
{
    Stack parentheses; // Stivă pentru verificarea parantezelor
    unordered_set<string> allowedFunctions =
    {
        "sin", "cos", "tan", "cot", "arcsin", "arccos",
        "arctan", "arccot", "log", "ln", "sqrt", "-sin", "-cos",
        "-tan", "-cot", "-arcsin", "-arccos", "-arctan", "-arccot", "-log", "-ln", "-sqrt"
    };

    size_t i = 0;
    while (i < expr.length())
    {
        char c = expr[i];

        if (isspace(c))   // Ignoră spațiile
        {
            i++;
            continue;
        }

        if (isdigit(c))   // Validare cifre
        {
            while (i < expr.length() && (isdigit(expr[i]) || expr[i] == '.')) i++;
            // Verificăm dacă există "x" după un număr (de ex. 32x sau x32)
            if (i < expr.length() && expr[i] == 'x') return false;
            continue;
        }

        if (c == 'x')   // Validare variabila x
        {
            if ((i > 0 && isdigit(expr[i - 1])) || (i + 1 < expr.length() && isdigit(expr[i + 1])))
            {
                return false; // Respinge cazuri ca 32x sau x32
            }
            i++;
            continue;
        }

        if (c == '(')   // Paranteze deschise
        {
            parentheses.push('(');
            i++;
            continue;
        }

        if (c == ')')   // Paranteze închise
        {
            if (parentheses.isEmpty()) return false; // Paranteză închisă fără să fie deschisă
            parentheses.pop();
            i++;
            continue;
        }

        if (c == '-')   // Detectare minus unar
        {
            if (i == 0 || expr[i - 1] == '(' || isOperator(expr[i - 1]))
            {
                i++;
                if (i < expr.length() && (isdigit(expr[i]) || expr[i] == 'x' || isalpha(expr[i])))
                {
                    continue; // Minus unar valid urmat de un număr, variabilă sau funcție
                }
                return false; // Minus urmat de ceva invalid
            }
            else
            {
                if (i == expr.length() - 1 || isOperator(expr[i + 1]) || expr[i + 1] == ')')
                {
                    return false; // Minus binar invalid
                }
                i++;
                continue;
            }
        }

        if (isOperator(c))   // Validare operatori
        {
            // Operator la începutul expresiei sau după un alt operator/ paranteză închisă
            if (i == 0 || i == expr.length() - 1 || isOperator(expr[i + 1]) || expr[i + 1] == ')')
            {
                return false; // Operator invalid
            }
            // Verificăm dacă operatorul este urmat de un operand valid
            if (i + 1 < expr.length() && !isdigit(expr[i + 1]) && expr[i + 1] != 'x' && !isalpha(expr[i + 1]) && expr[i + 1] != '(')
            {
                return false; // Operator urmat de ceva invalid
            }
            i++;
            continue;
        }

        if (isalpha(c))   // Validare funcții matematice
        {
            size_t start = i;
            while (i < expr.length() && isalpha(expr[i])) i++;
            string func = expr.substr(start, i - start);
            if (func == "log")
            {
                // Verifică sintaxa "log_" urmată de baza între paranteze
                if (i < expr.length() && expr[i] == '_')
                {
                    i++; // Sărim peste "_"
                    size_t baseStart = i;

                    // Găsim sfârșitul bazei, care poate fi o expresie între paranteze
                    if (i < expr.length() && expr[i] == '(')
                    {
                        i++; // Sărim peste '('
                        size_t parenCount = 1;

                        while (i < expr.length() && parenCount > 0)
                        {
                            if (expr[i] == '(') parenCount++;
                            if (expr[i] == ')') parenCount--;
                            i++;
                        }

                        if (parenCount != 0) return false; // Parantezele din baza logaritmului nu sunt corecte
                    }
                    else
                    {
                        // Dacă baza nu începe cu o paranteză, căutăm până la următoarea paranteză deschisă
                        while (i < expr.length() && expr[i] != '(') i++;
                    }

                    string baseExpr = expr.substr(baseStart, i - baseStart);

                    // Validăm baza ca o expresie completă
                    if (baseExpr.empty() || !isValidFunction(baseExpr))
                    {
                        return false; // Baza este invalidă
                    }
                }

                // După baza specificată trebuie să urmeze '(' pentru argumentul logaritmului
                if (i >= expr.length() || expr[i] != '(') return false;

                size_t openParenIndex = i;
                i++;
                size_t parenCount = 1;
                bool hasContent = false;

                // Verificăm conținutul între paranteze
                while (i < expr.length() && parenCount > 0)
                {
                    if (expr[i] == '(') parenCount++;
                    if (expr[i] == ')') parenCount--;
                    if (parenCount > 0 && !isspace(expr[i])) hasContent = true;
                    i++;
                }

                if (!hasContent || parenCount != 0) return false; // Paranteze goale sau lipsă închidere
                continue;
            }
            if (func == "e")
            {
                if (i < expr.length() && expr[i] == '^')
                {
                    // Validare pentru e^x
                    i++;
                    if (i < expr.length() && (isdigit(expr[i]) || expr[i] == 'x' || expr[i] == '('))
                    {
                        continue; // Valid dacă e urmat de ^x sau altă expresie validă
                    }
                    return false; // Dacă nu urmează un caracter valid după ^
                }
                continue; // Permite simplul "e" fără exponențială
            }
            if (allowedFunctions.find(func) != allowedFunctions.end())
            {
                // O funcție validă trebuie să fie urmată de '('
                if (i < expr.length() && expr[i] == '(')
                {
                    continue;
                }
                // Dacă nu este ln sau log, funcția poate fi aplicată direct pe 'x'
                else if (func != "ln" && func != "log")
                {
                    if (i < expr.length() && expr[i] == 'x')
                    {
                        i++;
                        continue;
                    }
                    return false;
                }
            }
            else
            {
                return false; // Funcție necunoscută
            }
        }

        // Verifică dacă există o paranteză deschisă imediat după un număr
        if (isdigit(c) && i + 1 < expr.length() && expr[i + 1] == '(')
        {
            return false; // Nu este permis 321()
        }

        // Verifică dacă există o pereche de paranteze goale imediat după un număr
        if (isdigit(c) && i + 1 < expr.length() && expr[i + 1] == '(' && i + 2 < expr.length() && expr[i + 2] == ')')
        {
            return false; // Nu este permis ()294
        }

        // Verificare pentru expresii invalide de tipul tan(32x) sau cos(x21)
        if (i + 1 < expr.length() && expr[i] == '(')
        {
            if (isdigit(expr[i + 1]) && expr[i + 2] == 'x') return false; // Tan(32x) este invalid
            if (expr[i + 1] == 'x' && isdigit(expr[i + 2])) return false; // Cos(x21) este invalid
        }

        return false; // Orice alt caracter necunoscut
    }

    return parentheses.isEmpty(); // Verifică dacă toate parantezele sunt închise
}

Node* simplifyTree(Node* root)
{
    if (!root) return nullptr;

    root->left = simplifyTree(root->left);
    root->right = simplifyTree(root->right);

    // Detectăm și tratăm minusul unar
    if (root->value == "-" && !root->left && root->right)
    {
        // Evaluăm -x ca o expresie unară
        if (root->right->value[0] == '-')
        {
            // Dacă deja este un -(-x), îl transformăm în x
            root->right->value = root->right->value.substr(1);
            return root->right;
        }

        // Simplificăm minusul unar pentru constante
        if (all_of(root->right->value.begin(), root->right->value.end(), ::isdigit))
        {
            int negValue = -stoi(root->right->value);
            return new Node(to_string(negValue));
        }

        // Transformăm expresia în (-1) * x
        Node* newRoot = new Node("*");
        newRoot->left = new Node("-1");
        newRoot->right = root->right;
        return simplifyTree(newRoot);
    }

    if(root->value == "*")
    {
        if(root->left->value == "/")
        {
            if(root->left->left->value == "1" && root->left->right->value =="x" && root->right->value == "x")
                return new Node("1");
        }

    }

    if(root->value=="sqrt")
    {
        if(root->left->value=="^" && root->left->right->value=="2")
            return root->left->left;
    }
    if(root->value=="ln")
    {
        if(root->left->value=="e")
            return new Node("1");
    }

    if(root->value=="+")
    {
        if(root->left->value=="x" && root->right->value=="x")
            return new Node("*", new Node("2"),new Node("x") );
    }
    // Simplificări pentru operatori binari
    if (root->value == "+")
    {
        if (root->left->value == "0") return root->right;  // 0 + x -> x
        if (root->right->value == "0") return root->left;  // x + 0 -> x

        // Simplificare numerică
        if (root->left && root->right &&
                all_of(root->left->value.begin(), root->left->value.end(), ::isdigit) &&
                all_of(root->right->value.begin(), root->right->value.end(), ::isdigit))
        {
            int leftValue = stoi(root->left->value);
            int rightValue = stoi(root->right->value);
            return new Node(to_string(leftValue + rightValue));
        }
    }

    if (root->value == "-")
    {
        if (root->right->value == "0") return root->left;  // x - 0 -> x

        // Simplificare numerică
        if (root->left && root->right &&
                all_of(root->left->value.begin(), root->left->value.end(), ::isdigit) &&
                all_of(root->right->value.begin(), root->right->value.end(), ::isdigit))
        {
            int leftValue = stoi(root->left->value);
            int rightValue = stoi(root->right->value);
            return new Node(to_string(leftValue - rightValue));
        }
    }

    if (root->value == "*")
    {
        if (root->left->value == "0" || root->right->value == "0") return new Node("0"); // 0 * x -> 0
        if (root->left->value == "1") return root->right;  // 1 * x -> x
        if (root->right->value == "1") return root->left;  // x * 1 -> x

        // Simplificare numerică
        if (root->left && root->right &&
                all_of(root->left->value.begin(), root->left->value.end(), ::isdigit) &&
                all_of(root->right->value.begin(), root->right->value.end(), ::isdigit))
        {
            int leftValue = stoi(root->left->value);
            int rightValue = stoi(root->right->value);
            return new Node(to_string(leftValue * rightValue));
        }
    }

    if (root->value == "/")
    {
        if (root->right->value == "1") return root->left;  // x / 1 -> x
        if (root->left->value == "0") return new Node("0"); // 0 / x -> 0

        // Simplificare numerică
        if (root->left && root->right &&
                all_of(root->left->value.begin(), root->left->value.end(), ::isdigit) &&
                all_of(root->right->value.begin(), root->right->value.end(), ::isdigit))
        {
            int leftValue = stoi(root->left->value);
            int rightValue = stoi(root->right->value);

            if (rightValue == 0)
                return new Node("undefined"); // Divizare la zero

            int gcdValue = gcd(abs(leftValue), abs(rightValue));
            leftValue /= gcdValue;
            rightValue /= gcdValue;

            if (rightValue < 0)    // Menținem numitorul pozitiv
            {
                leftValue = -leftValue;
                rightValue = -rightValue;
            }

            if (rightValue == 1) return new Node(to_string(leftValue));
            return new Node(to_string(leftValue) + "/" + to_string(rightValue));
        }

        // Detectăm și tratăm fracții algebrice
        if (root->left && root->right &&
                !all_of(root->left->value.begin(), root->left->value.end(), ::isdigit) &&
                !all_of(root->right->value.begin(), root->right->value.end(), ::isdigit))
        {
            // TODO: Adaugă logică pentru factorizarea expresiilor algebrice
        }
    }

    if (root->value == "^")
    {
        if (root->right->value == "0") return new Node("1"); // x^0 -> 1
        if (root->right->value == "1") return root->left;    // x^1 -> x
    }

    // Simplificarea constantelor
    if (!root->left && !root->right &&
            all_of(root->value.begin(), root->value.end(), [](char c)
{
    return isdigit(c) || c == '-';
    }))
    {
        return root; // Este o constantă, returnăm direct
    }

    return root;
}


// structura buton
// Structura care definește un buton
struct Button
{
    int x1, y1, x2, y2; // Coordonatele de colț ale butonului
    string label;        // Eticheta butonului (textul afișat pe buton)
    int color;           // Culoarea butonului
};

// Variabile pentru expresia curentă și expresia rezultat
string currentExpression = "";
string resultExpression = "";

// Funcția pentru desenarea unui buton
void drawButton(const Button& button)
{
    setfillstyle(SOLID_FILL, button.color); // Setează stilul de umplere al butonului
    bar(button.x1, button.y1, button.x2, button.y2); // Desenează dreptunghiul colorat
    setcolor(WHITE); // Setează culoarea pentru margine
    rectangle(button.x1, button.y1, button.x2, button.y2); // Desenează marginea butonului

    // Calculăm poziția textului pentru a-l centra pe buton
    int textX = (button.x1 + button.x2) / 2 - textwidth((char*)button.label.c_str()) / 2;
    int textY = (button.y1 + button.y2) / 2 - textheight((char*)button.label.c_str()) / 2;
    setbkcolor(button.color); // Setează culoarea de fundal pentru text
    setcolor(WHITE); // Setează culoarea textului
    outtextxy(textX, textY, (char*)button.label.c_str()); // Afișează textul pe buton
}

// Verifică dacă un buton a fost apăsat
bool isButtonClicked(const Button& button, int mouseX, int mouseY)
{
    return mouseX >= button.x1 && mouseX <= button.x2 && // Verifică dacă X este în limitele butonului
           mouseY >= button.y1 && mouseY <= button.y2;    // Verifică dacă Y este în limitele butonului
}

// Funcția pentru a afișa text pe mai multe linii, respectând lățimea maximă
void displayWrappedText(const string& text, int x, int y, int width, int maxLines)
{
    int lineHeight = textheight("A") + 5; // Înălțimea unei linii de text
    int currentY = y; // Poziția curentă pe verticală pentru text
    string currentLine = ""; // Linia curentă
    int lineCount = 0; // Contor pentru liniile afișate

    // Iterează prin fiecare caracter al textului
    for (char c : text)
    {
        currentLine += c; // Adaugă caracterul la linia curentă
        // Verifică dacă lățimea liniei curente depășește limita sau dacă este un caracter de salt de linie
        if (textwidth((char*)currentLine.c_str()) > width || c == '\n')
        {
            if (lineCount < maxLines) // Dacă nu s-au depășit maximul de linii
            {
                outtextxy(x, currentY, (char*)currentLine.c_str()); // Afișează linia curentă
                currentY += lineHeight; // Mărește poziția verticală
                lineCount++; // Incrementăm contorul de linii
            }
            currentLine = ""; // Resetează linia curentă
            if (c != '\n') currentLine += c; // Adaugă caracterul la următoarea linie dacă nu e salt de linie
        }
    }

    // Afișează linia finală, dacă este necesar
    if (!currentLine.empty() && lineCount < maxLines)
    {
        outtextxy(x, currentY, (char*)currentLine.c_str());
    }
}

// Funcția principală care implementează logica grafică a calculatorului de derivate
void graphicalCalculator()
{
    int width = 1000, height = 820; // Dimensiunea ferestrei grafice
    initwindow(width, height, "Calculator de derivare"); // Inițializarea ferestrei grafice

    int activePage = 0; // Pornim cu prima pagină de desenat

    while (true) // Loop infinit pentru actualizarea ferestrei
    {
        setbkcolor(BLACK);
        setactivepage(activePage);     // Setează pagina activă pentru desen
        setvisualpage(1 - activePage); // Afișează pagina pasivă
        cleardevice();                 // Curăță doar pagina activă

        // Desenăm caseta de input pentru expresia curentă
        setcolor(WHITE);
        setfillstyle(SOLID_FILL, COLOR(50, 50, 50));
        bar(50, 50, 950, 200);  // Desenează fundalul căsuței
        rectangle(50, 50, 950, 200); // Desenează marginea căsuței

        setbkcolor(COLOR(50, 50, 50)); // Setează fundalul pentru text
        setcolor(WHITE); // Setează culoarea textului
        settextstyle(COMPLEX_FONT, HORIZ_DIR, 2); // Setează stilul fontului
        displayWrappedText(currentExpression, 60, 80, 880, 4); // Afișează expresia curentă

        // Desenăm caseta pentru tutorial
        setcolor(WHITE);
        setfillstyle(SOLID_FILL, COLOR(40, 40, 40));
        bar(50, 600, 950, 680); // Fundalul tutorialului
        rectangle(50, 600, 950, 680); // Marginea tutorialului

        setbkcolor(COLOR(40, 40, 40)); // Fundal pentru textul tutorialului
        setcolor(WHITE); // Culoarea textului
        string tutorial = "Pentru functii matematice: functie(expresie), pentru logaritmi: log_a(expresie), a constant";
        displayWrappedText(tutorial, 60, 610, 880, 2); // Afișează tutorialul

        // Desenăm caseta de output pentru rezultatul expresiei
        setcolor(WHITE);
        setfillstyle(SOLID_FILL, COLOR(70, 70, 70));
        bar(50, 700, 950, 850); // Fundalul rezultatului
        rectangle(50, 700, 950, 850); // Marginea rezultatului

        setbkcolor(COLOR(70, 70, 70)); // Fundal pentru textul rezultatului
        setcolor(WHITE); // Culoarea textului
        displayWrappedText(resultExpression, 60, 720, 880, 5); // Afișează rezultatul expresiei

        // Definirea butoanelor
        vector<Button> buttons =
        {
            {50, 250, 120, 300, "1", DARKGRAY}, {130, 250, 200, 300, "2", DARKGRAY}, {210, 250, 280, 300, "3", DARKGRAY},
            {50, 310, 120, 360, "4", DARKGRAY}, {130, 310, 200, 360, "5", DARKGRAY}, {210, 310, 280, 360, "6", DARKGRAY},
            {50, 370, 120, 420, "7", DARKGRAY}, {130, 370, 200, 420, "8", DARKGRAY}, {210, 370, 280, 420, "9", DARKGRAY},
            {50, 430, 280, 480, "0", DARKGRAY}, {290, 250, 360, 300, "+", LIGHTRED}, {370, 250, 440, 300, "-", LIGHTRED},
            {290, 310, 360, 360, "*", LIGHTRED}, {370, 310, 440, 360, "/", LIGHTRED}, {290, 370, 360, 420, "^", LIGHTRED},
            {450, 250, 530, 300, "sin", BLUE}, {540, 250, 620, 300, "cos", BLUE}, {450, 310, 530, 360, "tan", BLUE},
            {540, 310, 620, 360, "cot", BLUE}, {450, 370, 530, 420, "arcsin", BLUE}, {540, 370, 620, 420, "arccos", BLUE},
            {450, 430, 530, 480, "arctan", BLUE}, {540, 430, 620, 480, "arccot", BLUE}, {650, 250, 730, 300, "ln", MAGENTA},
            {740, 250, 820, 300, "log_a", MAGENTA}, {650, 310, 820, 360, "sqrt", CYAN}, {650, 370, 820, 420, "e", GREEN},
            {650, 430, 730, 480, "(", CYAN}, {740, 430, 820, 480, ")", CYAN}, {650, 490, 820, 540, "x", GREEN},
            {830, 250, 980, 300, "Enter", GREEN}, {830, 310, 980, 360, "Clear", RED}, {830, 370, 980, 420, "Backspace", RED}
        };
        for (const auto& button : buttons)
        {
            drawButton(button); // Desenează fiecare buton
        }

        // Verifică dacă a fost apăsat un buton
        if (ismouseclick(WM_LBUTTONDOWN))
        {
            int x, y;
            getmouseclick(WM_LBUTTONDOWN, x, y); // Obține coordonatele mouse-ului când este apăsat

            for (const auto& button : buttons)
            {
                if (isButtonClicked(button, x, y)) // Verifică dacă un buton a fost apăsat
                {
                    // Tratează diferitele butoane
                    if (button.label == "Enter")
                    {
                        if (!isValidFunction(currentExpression)) // Verifică validitatea funcției
                        {
                            resultExpression = "Invalid function!"; // Afișează mesaj de eroare
                            break;
                        }
                        vector<string> postfix = infixToPostfix(currentExpression); // Conversia expresiei în postfix
                        if (postfix.empty())
                        {
                            resultExpression = "Invalid expression!"; // Dacă expresia e invalidă
                            break;
                        }
                        Node* exprTree = buildExpressionTree(postfix); // Construcția arborelui de expresie
                        Node* derivedTree = differentiate(exprTree); // Derivarea arborelui
                        Node* simplifiedTree = simplifyTree(derivedTree); // Simplificarea arborelui
                        resultExpression = "";
                        treeToInfix(simplifiedTree, resultExpression); // Conversia înapoi la infix pentru rezultat
                    }
                    else if (button.label == "Clear")
                    {
                        currentExpression = ""; // Resetează expresia curentă
                        resultExpression = "";  // Resetează rezultatul
                    }
                    else if (button.label == "Backspace")
                    {
                        if (!currentExpression.empty())
                        {
                            currentExpression.pop_back(); // Șterge un caracter din expresia curentă
                        }
                    }
                    else if (button.label == "log_a")
                    {
                        currentExpression += "log_"; // Adaugă "log_" pentru logaritm la bază a
                    }
                    else if (button.label == "e")
                    {
                        currentExpression += "e"; // Adaugă "e" pentru numărul natural
                    }
                    else
                    {
                        currentExpression += button.label; // Adaugă eticheta butonului la expresia curentă
                    }
                    break;
                }
            }
        }

        activePage = 1 - activePage; // Schimbă pagina activă pentru următoarea iterație
        delay(100); // Pauză pentru a limita frecvența de actualizare
    }

    closegraph(); // Închide fereastra grafică
}

// Funcția principală care inițiază calculatorul
int main()
{
    graphicalCalculator(); // Apelarea funcției principale a calculatorului
    return 0; // Ieșirea din program
}

