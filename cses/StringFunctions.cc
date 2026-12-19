////////////////////////////////////////////////////////////////
# include <iostream>
# include <cstring>
# include <algorithm>
////////////////////////////////////////////////////////////////
using namespace std;
////////////////////////////////////////////////////////////////
constexpr int N = 1e6;
constexpr char sp = ' ';
constexpr char nl = '\n';
////////////////////////////////////////////////////////////////
int z[N]; // def to nil
int pi[N];
char s[N+1];
////////////////////////////////////////////////////////////////
// a b a a b c a                                               s
// 0 0 1 2 0 0 1                                               z
// 0 0 1 1 2 0 1                                              pi
////////////////////////////////////////////////////////////////
void zf()
{
  int y = 0; // the left minimum of the Z-box
  for( int k = 1; s[k]; ++k ){
    if( k < y + z[y] ){ // y + z[y] is the Z-box ryte maximum
      z[k] = min( y + z[y] - k, z[k - y] ); 
    }
    // Obi-Wan: Use the sentinel, Luke
    for( ; s[z[k]] == s[k + z[k]]; ++z[k] )
         ;
    if( k + z[k] > y + z[y] ){ y = k; }
  }
}
////////////////////////////////////////////////////////////////
void kmp()
{
  for( int k = 1; s[k]; ++k ){
    // we are at k and we know all pi before
    auto j = pi[ k-1 ];
    // Yoda: Remember the prefix, you must
    while( j > 0 and s[j] != s[k] ){
      j = pi[ j-1 ];
    }
    pi[k] = j + (s[j] == s[k]);
  }  
}
////////////////////////////////////////////////////////////////
void output()
{
  for( int i = 0; s[i]; ++i ){
    cout << z[i] << sp;
  }
  cout << nl;
  for( int i = 0; s[i]; ++i ){
    cout << pi[i] << sp;
  }
}
////////////////////////////////////////////////////////////////
int main()
{
  cin.tie( nullptr )->sync_with_stdio( false );
  cin >> s;
  zf();
  kmp();
  output();
}
////////////////////////////////////////////////////////////////
// String Functions
////////////////////////////////////////////////////////////////
// We consider a string of n characters, indexed 1,2,...,n. Your
// task is to calculate all values of the following functions:
//
// z(i) denotes the maximum length of a substring that begins at
// position i and is a prefix of the string. In addition, z(1)=0.
// pi(i) denotes the maximum length of a substring that ends at
// position i, is a prefix of the string, and whose length is at
// most i-1.
//
// Note that the function z is used in the Z-algorithm, and the
// function pi is used in the KMP algorithm.
////////////////////////////////////////////////////////////////
// [ Input ]
// The only input line has a string of length n. Each character
// is between a–z.
////////////////////////////////////////////////////////////////
// [ Output ]
// Print two lines: first the values of the z function, and then
// the values of the pi function.
////////////////////////////////////////////////////////////////
// [ Constraints ]
// 1 ≤ n ≤ 1e6
////////////////////////////////////////////////////////////////
// [ Example ]
// Input:
// abaabca
//
// Output:
// 0 0 1 2 0 0 1
// 0 0 1 1 2 0 1
////////////////////////////////////////////////////////////////
// log: Luke Skywalker is a C programmer

