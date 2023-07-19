#include <iostream>

using namespace std;

int main ( ) {
  int x;
  string c;
  cout << "Zadej cislo a slovo:" << endl;
  cin >> x; 
  getline (cin, c);
  cout << "Zadal jsi: " << x << c << endl;
  return 0;
}