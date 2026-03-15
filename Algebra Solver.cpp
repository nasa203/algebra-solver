#include <bits/stdc++.h>
#include <cmath>
using namespace std;
array<char, 6> signs = {'+', '-', '*', '/', '=', '^'};
int opPrec[6] = {1, 1, 2, 2, -128, 3};
string eq;
typedef enum{
    Inum,
    Fnum,
    Op,
    Var,
    Lpar,
    Rpar
} TokenT;

class Token{
public:
    TokenT value;
    string lex;
    Token() : value(Inum), lex("") {} // Default constructor
    Token(TokenT v, string t) : value(v), lex(t) {}
};
set<char> vars;
vector<Token> tstring;
int precedence(char idkwhattocallthis){
    auto it = find(signs.begin(), signs.end(), idkwhattocallthis);
    if (it != signs.end()) {
        return opPrec[distance(signs.begin(), it)];
    }
    return -1;
}
void parse(string eq){
    for (int i = 0; i < eq.size();) {
        if (isspace(eq[i])) {
            i++;
            continue;
        }
        if (isdigit(eq[i])) {
            bool foundot = false;
            string parsernum;
            while (i < eq.size() && (isdigit(eq[i]) || eq[i] == '.')){
                if (eq[i] == '.') foundot = true;
                parsernum += eq[i];
                i++;
            }
            if (foundot){
                tstring.push_back(Token(Fnum, parsernum));
            } else {
                tstring.push_back(Token(Inum, parsernum));
            }
        } else if (isalpha(eq[i])) { //var
            vars.insert(eq[i]);
            tstring.push_back(Token(Var, string(1, eq[i])));
            i++;
        } else if (eq[i] == '(' || eq[i] == ')') {
            if (eq[i] == '(') {
                tstring.push_back(Token(Lpar, "("));
                i++;
            } else if (eq[i] == ')') {
                tstring.push_back(Token(Rpar, ")"));
                i++;
            }
        } else if (eq[i] == '+' || eq[i] == '-' || eq[i] == '*' || eq[i] == '/' || eq[i] == '=' || eq[i] == '^'){
            tstring.push_back(Token(Op, string(1, eq[i])));
            i++;
        } else {
            cout << "Error on index " << i << ": bad character";
            return;
        }
    }
}

void unary() {
    for (int i = 0; i < (int)tstring.size(); i++) {
        if (tstring[i].value == Op && tstring[i].lex == "-") {
            bool u = (i == 0) ||
                         (tstring[i-1].value == Op) ||
                         (tstring[i-1].value == Lpar);
            if (u)
                tstring.insert(tstring.begin() + i, Token(Inum, "0"));
        }
    }
}


void afterparse(){
    for (int i = 0; i < tstring.size() - 1; i++){
        if (tstring[i].value == Var && tstring[i+1].value == Var){tstring.insert(tstring.begin() + i+1, Token(Op, "*")); i++;}
        if ((tstring[i].value == Inum || tstring[i].value == Fnum) && tstring[i+1].value == Var){tstring.insert(tstring.begin() + i+1, Token(Op, "*")); i++;}
        if ((tstring[i].value == Rpar || tstring[i].value == Var || tstring[i].value == Inum || tstring[i].value == Fnum) && tstring[i+1].value == Lpar){tstring.insert(tstring.begin() + i+1, Token(Op, "*")); i++;}
        if (tstring[i].value == Var && (tstring[i+1].value == Fnum || tstring[i+1].value == Inum)){tstring.insert(tstring.begin() + i+1, Token(Op, "*")); i++;}
    }
}
void printTokens(){
    for (int i = 0; i < tstring.size(); i++){
        cout << tstring[i].lex << ' ';
    }
    cout << endl;
}
vector<Token> Ltstring;
vector<Token> Rtstring;
void splitbyequal(){
    bool seenequal = false;
    for (int i = 0; i < tstring.size(); i++){
        if (tstring[i].lex == "=") seenequal = true;
        if (tstring[i].lex != "=") if (seenequal) Rtstring.push_back(tstring[i]); else Ltstring.push_back(tstring[i]);
    }
}
vector<Token> Lpostfixed;
vector<Token> Rpostfixed;
void postfix(vector<Token> tstring, bool left){
    stack<Token> tstack;
    for (int i = 0; i < tstring.size(); i++){
        if (tstring[i].value == Inum || tstring[i].value == Fnum || tstring[i].value == Var) if (left) Lpostfixed.push_back(Token(tstring[i].value, tstring[i].lex)); else Rpostfixed.push_back(Token(tstring[i].value, tstring[i].lex));
        if (tstring[i].value == Lpar) tstack.push(tstring[i]);
        if (tstring[i].value == Rpar) {
            while (!tstack.empty() && tstack.top().value != Lpar) {
                if (left) Lpostfixed.push_back(tstack.top()); else Rpostfixed.push_back(tstack.top());
                tstack.pop();
            }
            tstack.pop(); 
        }
        if (tstring[i].value == Op){
            if (!tstack.empty()){
                int prec1 = precedence(tstring[i].lex[0]);
                int prec2 = precedence(tstack.top().lex[0]);
                while (!tstack.empty() && tstack.top().value == Op && ((precedence(tstack.top().lex[0]) > precedence(tstring[i].lex[0])) || ((precedence(tstack.top().lex[0]) == precedence(tstring[i].lex[0])) && tstring[i].lex[0] != '^'))){
                    if (left) Lpostfixed.push_back(tstack.top()); else Rpostfixed.push_back(tstack.top());
                    tstack.pop();
                }
                
            }
            tstack.push(Token(Op, tstring[i].lex));
        }
    }
    while (!tstack.empty()) {
        if (left) Lpostfixed.push_back(tstack.top()); else Rpostfixed.push_back(tstack.top());
        tstack.pop();
    }
}
struct ASTNode {
    Token value;
    unique_ptr<ASTNode> left;
    unique_ptr<ASTNode> right;
    ASTNode(TokenT type, string v) : value(type, v) {}
};


stack<unique_ptr<ASTNode>> Lastack;
stack<unique_ptr<ASTNode>> Rastack;
void ast(vector<Token> thing, bool left){
    auto& st = left ? Lastack : Rastack;
    for (int i = 0; i < thing.size(); i++){
        if (thing[i].value != Op) if (left) Lastack.push(make_unique<ASTNode>(thing[i].value, thing[i].lex)); else Rastack.push(make_unique<ASTNode>(thing[i].value, thing[i].lex));
        else {
            auto b = move(st.top());
            st.pop();
            auto a = move(st.top());
            st.pop();
            auto node = make_unique<ASTNode>(thing[i].value, thing[i].lex);
            node->left = move(a);
            node->right = move(b);
            st.push(move(node));
        }
    }
}

void printast(const unique_ptr<ASTNode>& node){
    if (node == nullptr) return;
    if (node->left == nullptr && node->right == nullptr) cout << node->value.lex; 
    else {
        cout << '(';
        printast(node->left);
        cout << node->value.lex;
        printast(node->right); 
        cout << ')';
    }
}

map<string, int> astvarmap;
double evalast(const unique_ptr<ASTNode>& node){
    if (node == nullptr) return 0;
    if (node->left == nullptr && node->right == nullptr){ 
        if (node->value.value == Inum) return stoi(node->value.lex);
        if (node->value.value == Fnum) return stod(node->value.lex);
        if (node->value.value == Var) if (astvarmap.count(node->value.lex)) return astvarmap[node->value.lex];
        if (!astvarmap.count(node->value.lex)){
            cout << "Error: Undefined Variable " << node->value.lex << endl;
            return NAN;
        }
    } else {
        if (node->value.value == Op){
            if (node->value.lex[0] == '*') return evalast(node->left)*evalast(node->right);
            if (node->value.lex[0] == '/') return evalast(node->left)/evalast(node->right);
            if (node->value.lex[0] == '+') return evalast(node->left)+evalast(node->right);
            if (node->value.lex[0] == '-') return evalast(node->left)-evalast(node->right);
            if (node->value.lex[0] == '^') return pow(evalast(node->left), evalast(node->right));
        }
    }
    cout << "Error: something went wrong in evalast (node->value.lex == " << node->value.lex << endl;
    return NAN;
}
bool leaf(unique_ptr<ASTNode>& node){
    return node->left == nullptr && node->right == nullptr;

}

unique_ptr<ASTNode> simplify(unique_ptr<ASTNode>& node) {
    if (!node) return nullptr;
    if (!node->left && !node->right) return move(node);
    if (node->left)  node->left  = simplify(node->left);
    if (node->right) node->right = simplify(node->right);
    bool isLeaf = node->left && node->right && leaf(node->left) && leaf(node->right);
    char op = node->value.lex[0];
    if (isLeaf && (node->left->value.value  == Fnum || node->left->value.value  == Inum) && (node->right->value.value == Fnum || node->right->value.value == Inum)) {
        double l = stod(node->left->value.lex);
        double r = stod(node->right->value.lex);
        double result = 0;
        if (op == '+') result = l + r;
        else if (op == '-') result = l - r;
        else if (op == '*') result = l * r;
        else if (op == '/') result = l / r;
        else if (op == '^') result = pow(l, r);
        return make_unique<ASTNode>(Fnum, to_string(result));
    }
    if (!node->left || !node->right) return move(node);

    auto isNum = [](const unique_ptr<ASTNode>& n) {
        return n && (n->value.value == Inum || n->value.value == Fnum);
    };
    auto isVar = [](const unique_ptr<ASTNode>& n) {
        return n && n->value.value == Var;
    };
    auto numVal = [](const unique_ptr<ASTNode>& n) {
        return stod(n->value.lex);
    };
    if (op == '+') {
        if (isNum(node->right) && numVal(node->right) == 0) return move(node->left);
        if (isNum(node->left)  && numVal(node->left)  == 0) return move(node->right);
    }
    if (op == '-') {
        if (isNum(node->right) && numVal(node->right) == 0) return move(node->left);
    }
    if (op == '*') {
        if (isNum(node->right) && numVal(node->right) == 1) return move(node->left);
        if (isNum(node->left)  && numVal(node->left)  == 1) return move(node->right);
        if ((isNum(node->left)  && numVal(node->left)  == 0) ||
            (isNum(node->right) && numVal(node->right) == 0))
            return make_unique<ASTNode>(Inum, "0");
    }
    if (op == '/') {
        if (isNum(node->right) && numVal(node->right) == 1) return move(node->left);
    }
    if (op == '^') {
        if (isNum(node->right) && numVal(node->right) == 1) return move(node->left);
        if (isNum(node->right) && numVal(node->right) == 0) return make_unique<ASTNode>(Inum, "1");
    }
    return move(node);
}
struct linearexpr{
    unordered_map<string, Token> coef;
    Token constant;
};
bool hasvars(const linearexpr& e){return !e.coef.empty();}
void scale(linearexpr& e, double k) {
    for (auto& p : e.coef) {
        double v = stod(p.second.lex);
        v *= k;
        p.second = Token(Fnum, to_string(v));
    }
    double cval = stod(e.constant.lex);
    cval *= k;
    e.constant = Token(Fnum, to_string(cval));
}
linearexpr flatten(const ASTNode* node){
    if (node->left == nullptr && node->right == nullptr){
        if (node->value.value == Var) return { {{node->value.lex, Token(Fnum, "1.0")}}, {Fnum, "0.0"} };
        if (node->value.value == Fnum || node->value.value == Inum) return { {}, {node->value.value, node->value.lex} };
    }
    auto lef = flatten(node->left.get());
    auto righ = flatten(node->right.get());
    unordered_map<string, Token> merged = lef.coef;
    if (node->value.lex[0] == '+'){
        for (const auto& pair : righ.coef) {
            double lhs = merged.count(pair.first) ? stod(merged[pair.first].lex) : 0.0;
            double rhs = stod(pair.second.lex);
            merged[pair.first] = Token(Fnum, to_string(lhs + rhs));
        }
        double constResult = stod(lef.constant.lex) + stod(righ.constant.lex);
        return {merged, Token(Fnum, to_string(constResult))};
    }
    if (node->value.lex[0] == '-'){
        for (const auto& pair : righ.coef) {
            double lhs = merged.count(pair.first) ? stod(merged[pair.first].lex) : 0.0;
            double rhs = stod(pair.second.lex);
            merged[pair.first] = Token(Fnum, to_string(lhs - rhs));
        }
        double constResult = stod(lef.constant.lex) - stod(righ.constant.lex);
        return {merged, Token(Fnum, to_string(constResult))};
    }
    if (node->value.lex[0] == '*'){
        bool l = hasvars(lef);
        bool r = hasvars(righ);
        if (l&&r) throw runtime_error("Nonlinear multiplication");
        if (l){
            scale(lef, stod(righ.constant.lex));
            return lef;
        }
        if (r){
            scale (righ, stod(lef.constant.lex));
            return righ;
        }
        return {{}, Token(Fnum, to_string(stod(lef.constant.lex) * stod(righ.constant.lex))
)};
    }
    if (node->value.lex[0] == '/'){
        if (hasvars(righ)) throw runtime_error("division by variable");
        scale(lef, 1.0/stod(righ.constant.lex));
        return lef;
    } 
    if (node->value.lex[0] == '^'){
        if (hasvars(lef)){
            if (stod(righ.constant.lex) == 1) return lef;
            if (stod(righ.constant.lex) == 0) return {{}, {Inum, "1"}};
            throw runtime_error("Nonlinear exponent");
        }
         return {{}, {Fnum, to_string(pow(stod(lef.constant.lex), stod(righ.constant.lex)))}};
    }
    return {{}, {Inum, "0"}};
}
linearexpr normalize(const ASTNode* lef, const ASTNode* righ){
    linearexpr left  = flatten(lef);
    linearexpr right = flatten(righ);
    unordered_map<string, Token> coef = left.coef;
    for (auto& [var, value] : right.coef){
        double lhs = coef.count(var) ? stod(coef[var].lex) : 0.0;
        double rhs = stod(value.lex);
        coef[var] = Token(Fnum, to_string(lhs - rhs));
    }
    double constResult = stod(left.constant.lex) - stod(right.constant.lex);
    return {coef, Token(Fnum, to_string(constResult))};
}
void cleanup(linearexpr& bss){
    for (auto it = bss.coef.begin(); it != bss.coef.end();){
        if (abs(stod(it->second.lex)) < 1e-12)
            it = bss.coef.erase(it);
        else
            ++it;
    }
}
void printexpr(const linearexpr& e){
    for (auto& p : e.coef){
        cout << p.second.lex << p.first << " ";
    }
    if (stod(e.constant.lex) >= 0) cout << "+ ";
    cout << e.constant.lex;
    cout << " = 0" << endl;
}

void solve(const linearexpr& e){
    if (e.coef.size() == 0){
        if (abs(stod(e.constant.lex)) < 1e-12)
            cout << "Infinite solutions" << endl;
        else
            cout << "No solution" << endl;
        return;
    }
    if (e.coef.size() == 1){
        cout << "solving" << endl;
        auto p = *e.coef.begin();
        string var = p.first;
        double a = stod(p.second.lex);
        double c = stod(e.constant.lex);

        double sol = -c / a;

        cout << var << " = " << sol << endl;
        return;
    }

    cout << "Multiple variables detected. Need more equations." << endl;
}

int main(){
    getline(cin, eq);
    parse(eq);
    printTokens();
    unary();
    afterparse();
    printTokens();
    splitbyequal();
    postfix(Ltstring, true);
    postfix(Rtstring, false);
    for (int i = 0; i < Lpostfixed.size(); i++){
        cout << Lpostfixed[i].lex;
    }
    for (int i = 0; i < Rpostfixed.size(); i++){
        cout << Rpostfixed[i].lex;
    }
    ast(Lpostfixed, true);
    ast(Rpostfixed, false);
    printast(Lastack.top());
    cout << endl;
    printast(Rastack.top());
    cout << endl;
    Lastack.top() = simplify(Lastack.top());
    Rastack.top() = simplify(Rastack.top());
    printast(Lastack.top());
    cout << endl;
    printast(Rastack.top());
    cout << endl;
    if (Lastack.empty() || Rastack.empty()) {
        cout << "Error: One side of equasion is empty" << endl;
        return 1;
    }
    try {
        linearexpr result = normalize(Lastack.top().get(), Rastack.top().get());
        cleanup(result);
        printexpr(result);
        solve(result);
    } catch (const runtime_error& e) {
        cout << "Error: " << e.what() << endl;
    }
}