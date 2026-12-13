////////////////////////////////////////////////////////////////
# include <iostream>
# include <algorithm>
using namespace std;
////////////////////////////////////////////////////////////////
// { 1, 3, 4 }         1 
// 0 1 2 3 4 5 6 7 8 9 0
// L W L W W W W L W L W
/*//////////////////////////////////////////////////////////////
# Input: p[] - allowed number of sticks removed at each move
#        n   - max number of moves
# Output: r - r[i - 1] = 'W'/'B', the result of one i-moves game
#
//////////////////////////////////////////////////////////////*/
char* stick_game( int* p, int k, int n )
{
  static char s[ 1000002 ];
  s[ 0 ] = 'L';
  sort( p, p + k );
  for( int i = 1; i <= n; ++i ){
    s[ i ] = 'L';
    for( int j = 0; j < k; ++j ){
      if( i < p[ j ]) break;
      if( s[ i - p[ j ]] == 'L' ){
        s[ i ] = 'W';
        break;
      }
    }
  }
  s[ n + 1 ] = 0;
  return s + 1;
}
int main()
{
  cin.tie( nullptr )->sync_with_stdio( false );
  int n, k; cin >> n >> k;
  int* p = new int[ k ];
  for( int i = 0; i < k; ++i ){
    cin >> p[i];
  }
  cout << stick_game( p, k, n ) << endl;
  delete[] p;
}
////////////////////////////////////////////////////////////////
// Stick Game
//
// A set P={p1,p2,...,pk} determines the allowed moves. For
// example, if P={1,3,4}, a player may remove 1, 3 or 4 sticks.
// Your task is find out for each number of sticks 1,2,...,n if
// the first player has a winning or losing position.
//
// [ Input ]
// The first input line has two integers n and k: the number of
// sticks and moves. The next line has k integers p1,p2,...,pk
// that describe the allowed moves. All integers are distinct,
// and one of them is 1.
//
// [ Output ]
// Print a string containing n characters: W means a winning
// position, and L means a losing position.
//
// [ Constraints ]
// 1 ≤ n ≤ 1e6
// 1 ≤ k ≤ 100
// 1 ≤ p_i ≤ n
//
// [ Example ]
// Input:
// 10 3
// 1 3 4
//
// Output:
// WLWWWWLWLW
////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////
// log: Yea one lesson from a not very talented painter. You
// can't be more than you are, most of the painters hate to draw
// cos they are posing in front of their own canvas. The only
// thing you can left on the painting is your love you feel when
// creating it. And love is not like going in front of the TV
// cameras and saying "I'm very proud ...", love is not a pose
// and every one of us can love in a sincere and unpretentious
// unique way that is your way of drawing. And I think the same
// goes for other things as well for example sport, there is
// non stopping discussion how many reps one should do, and I
// think the key is that you have to love every single rep, etc.
