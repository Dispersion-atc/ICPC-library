#include <bits/stdc++.h>

using namespace std;
using ll = long long;

// <expr>   ::= <term> | <expr> + <term> | <expr> - <term>
// <term>   ::= <factor> | <term> * <factor> | <term> / <factor> 
// <factor> ::= ( <expr> ) |  <number> 
// <number> ::= [0-9]

using State = string::const_iterator;
class ParseError {};

int expr(const string &s, int &i);
int term(const string &s, int &i);
int factor(const string &s, int &i);
int number(const string &s, int &i);

void consume(const string &s, int &i, char expected);

int expr(const string &s, int &i) {
  int ret = term(s, i);

  for (;;) {
    if (s[i] == '+') {
      i++;
      ret += term(s, i);
    } else if (s[i] == '-') {
      i++;
      ret -= term(s, i);
    } else {
      break;
    }
  }

  return ret;
}

int term(const string &s, int &i) {
  int ret = factor(s, i);

  for (;;) {
    if (s[i] == '*') {
      i++;
      ret *= factor(s, i);
    } else if (s[i] == '/') {
      i++;
      ret /= factor(s, i);
    } else {
      break;
    }
  }

  return ret;
}

int factor(const string &s, int &i) {
  if (s[i] == '(') {
    consume(s, i, '('); // i++
    int ret = expr(s, i);
    consume(s, i, ')'); // i++
    return ret;
  } else {
    return number(s, i);
  }
}

int number(const string &s, int &i) {
  int ret = 0;

  while(isdigit(s[i])) {
    ret *= 10;
    ret += s[i] - '0';
    i++;
  }
  return ret;
}

// s[i] == expected であれば i を進める. そうでなければ例外処理を投げる. 
void consume(const string &s, int &i, char expected) {
  if (s[i] == expected) {
    i++;
  } else {
    cerr << "Expected '" << expected << "' but got '" << s[i] << "'" << endl;
    cerr << "Rest string is '";
    cerr << s.substr(i) << endl;
    throw ParseError();
  }
  return;
}

void solve() {
  string S; cin >> S;
  int idx = 0;
  cout << expr(S, idx) << endl;
  consume(S, idx, '=');
  
  return;
}

// https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=0109
int main() {
  ll T; cin >> T;
  while(T--) {
    solve();
  }

  return 0;
}
