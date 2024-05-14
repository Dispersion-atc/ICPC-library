#include <bits/stdc++.h>

using namespace std;
using ll = long long;

// <expr>   ::= <term> | <expr> + <term> | <expr> - <term>
// <term>   ::= <factor> | <term> * <factor> | <term> /
// <factor> <factor> ::= ( <expr> ) |  <number> <number> ::=
// [0-9]

using State = string::const_iterator;
class ParseError {};

int expr(State &begin);
int term(State &begin);
int factor(State &begin);
int number(State &begin);

void consume(State &begin, char expected);

int expression(State &begin) {
  int ret = term(begin);

  for (;;) {
    if (*begin == '+') {
      begin++;
      ret += term(begin);
    } else if (*begin == '-') {
      begin++;
      ret -= term(begin);
    } else {
      break;
    }
  }

  return ret;
}

int term(State &begin) {
  int ret = factor(begin);

  for (;;) {
    if (*begin == '*') {
      begin++;
      ret *= factor(begin);
    } else if (*begin == '/') {
      begin++;
      ret /= factor(begin);
    } else {
      break;
    }
  }

  return ret;
}

int factor(State &begin) {
  if (*begin == '(') {
    // begin++;
    consume(begin, '(');
    int ret = expression(begin);
    // begin++; // skip )
    consume(begin, ')');
    return ret;
  } else {
    return number(begin);
  }
}

int number(State &begin) {
  int ret = 0;

  while (isdigit(*begin)) {
    ret *= 10;
    ret += *begin - '0';
    begin++;
  }
  return ret;
}

// begin が expected を指していたら begin を一つ進める。
void consume(State &begin, char expected) {
  if (*begin == expected) {
    begin++;
  } else {
    cerr << "Expected '" << expected << "' but got '" << *begin << "'" << endl;
    cerr << "Rest string is '";
    while (*begin) {
      cerr << *begin++;
    }
    cerr << "'" << endl;
    throw ParseError();
  }
  return;
}

// https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=0109
int main() {
  ll T;
  cin >> T;
  cin.ignore();
  while (T--) {
    string S;
    getline(cin, S);

    State begin = S.begin();
    cout << expression(begin) << endl;
    consume(begin, '=');
  }

  return 0;
}
