// -*- c-file-style: "gnu" -*-
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
# include <bits/stdc++.h>
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
# define DeBug
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
using namespace std;
//////////////////////////////////////////////////////
using i32 =  int32_t;
using u32 = uint32_t;
using i64 =  int64_t;
using u64 = uint64_t;
//////////////////////////////////////////////////////
constexpr char  nl = '\n';
constexpr char  sp =  ' ';
constexpr char tab = '\t';
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
template <typename T>
inline T loads() {
    T y; cin >> y;
    return y;
}
//////////////////////////////////////////////////////
template <typename K, typename V>
istream& operator>>( istream& s, pair<K,V>& p ){
  return s >> p.first >> p.second;
}
//////////////////////////////////////////////////////
template <typename T>
istream& operator>>( istream& s, vector<T>& v ){
    for( auto& y: v ){ s >> y; }
    return s;
}
//////////////////////////////////////////////////////
template <typename T>
inline vector<T> loadv( u32 n ){
    vector<T> y( n ); cin >> y;
    return y;
}
//////////////////////////////////////////////////////
template <typename T>
inline vector<vector<T>> loadt( u32 n, u32 m ){
    vector<vector<T>> y( n, vector<T>( m )); cin >> y;
    return y;
}
//////////////////////////////////////////////////////
template <typename T>
inline pair<T,T> loadp() {
    pair<T,T> y;
    cin >> get<0>( y ) >> get<1>( y );
    return y;
}
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
inline void vrooom() {
  cin.tie( nullptr )->sync_with_stdio( false );
}
////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////
# define OVERLOAD_OSTREAM_OPERATOR( Container )                \
template <typename... T>                                       \
ostream& operator<<( ostream& os, const Container<T...>& con ){\
    os << "[";                                                 \
    string sep = "";                                           \
    for( const auto& y: con ){                                 \
        os << sep << y;                                        \
        sep = " ";                                             \
    }                                                          \
    return os << "]";                                          \
}
////////////////////////////////////////////////////////////////
template <typename K, typename V>
ostream& operator<<( ostream& os, const pair<K,V>& p ){
    return os << "{"
              << p.first
              << ","
              << p.second
              << "}";
}
////////////////////////////////////////////////////////////////
OVERLOAD_OSTREAM_OPERATOR( vector );
////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////
# ifdef DeBug
  template<typename T>
  inline void debug( string name, T x, string sep="\n" ){
    cerr << name << "=" << x << sep;
  }
# define dbg( x, ... ) debug( #x, x, ##__VA_ARGS__ )
# else
# define dbg( x, ... )
# endif
//####################################################
//////////////////////////////////////////////////////
# define dbg2(a,b) dbg(a,","); dbg(b)
# define on( x ) ( x ).begin(),( x ).end()
# define siz( a ) (i32) (a).size()
////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////
enum { BLACK, WHITE, GRAY, RED, 
       BLUE, ORANGE, MAGENTA, BROWN };
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
//////////////////////////////////////................
//////////////////////////////////////................
//////////////////////////////////////................
//////////////////////////////////////................
//####################################################
///////////////////////////////////////// /  /////////
//////////////////////////////////////// /  //////////
/////////////////////////////////////// /  ///////////
////////////////////////////////////// /  ////////////
template <typename T>
vector<T> vec( T* p, i32 n ){
  return vector<T>( p, p + n );
}
# ifdef DeBug
# define dmp( p, n ) cerr << #p << "=" << vec( p, n ) << nl;
# else
# define dmp( p, n )
# endif
///////////////////////////////////// /  /////////////
//////////////////////////////////// /  //////////////
/////////////////////////////////// /  ///////////////
////////////////////////////////// /  ////////////////
// State is an offset to a record array, kinda pointer
using state_t = i32;
//////////////////////////////////////////////////////
state_t t0{};
state_t AVAIL = t0;
state_t last = t0;
string s;
//////////////////////////////////////////////////////
struct Rec {
  i32 off = -1;
  i32 len = 0;
  i32 cnt = 0;
  state_t prev = t0;
  array<state_t,26> next{};
} rec[ (i32) 2e6 ];
inline i32& off( state_t st ){ return rec[ st ].off; }
inline i32& len( state_t st ){ return rec[ st ].len; }
inline i32& cnt( state_t st ){ return rec[ st ].cnt; }
inline state_t& prev( state_t st ){
  return rec[ st ].prev;
}
inline state_t& next( state_t st, char c ){
  return rec[ st ].next[c - 'a'];
}
ostream& operator<<( ostream& s, const Rec& r ){
  s << r.off << "|" << r.len << "|" << r.prev << "{";
  string sep = "";
  for( i32 i = 0; i < 26; ++i ){
    if( r.next[i] ){
      s << sep << (char)('a' + i);
      sep = ",";
    }
  }
  return s << "}";
}
//////////////////////////////////////////////////////
inline state_t stalloc() { return ++AVAIL; }
state_t newstate()
{
  auto st = stalloc();
  off( st ) = off( last ) + 1;
  len( st ) = len( last ) + 1;
  cnt( st ) = 1;
  return st;
}
state_t newstate( state_t q, state_t p )
{
  auto clone = stalloc();
  rec[ clone ] = rec[ q ];
  len( clone ) = len( p ) + 1;
  cnt( clone ) = 0;
  return clone;
}
//////////////////////////////////////////////////////
state_t add( i32 j )
{
  char c = s[j];
  auto curr = newstate();
  
  auto p = last;
  do {
    next( p, c ) = curr;
    p = prev( p );
  } while( p >= 0 and !next( p, c ));
  
  if( p < 0 ){
    return curr;
  }
  auto q = next( p, c );
  
  if( len( p ) + 1 == len( q )){
    prev( curr ) = q;
    return curr;
  }
  auto clone = newstate( q, p );
  prev( q ) = prev( curr ) = clone;
  do {
    next( p, c ) = clone;
    p = prev( p );
  } while( p >= 0 and ( next( p, c ) == q ));

  return curr;
}
//////////////////////////////////////////////////////
void build()
{
  prev( t0 ) = -1; // artificial castle
  for( i32 j = 0; j < siz( s ); ++j ){
    last = add( j );
  }
  //
  vector<state_t> order( AVAIL );
  iota( on( order ), 1 );

  sort( on( order ), []( state_t a, state_t b ){
    return len( a ) > len( b );
  });
  
  for( auto v: order ){
    cnt( prev( v )) += cnt( v );
  }
  i32 maxoff = -1;
  i32 maxlen = 0;
  for( state_t u = 1; u <= AVAIL; ++u ){
    if( cnt( u ) > 1 ){
      if( len( u ) > maxlen ){
        maxlen = len( u );
        maxoff = off( u );
      }
    }
  }
  if( maxoff == -1 ){
    cout << maxoff << nl;
  } else {
    cout << s.substr( maxoff - maxlen + 1, maxlen ) << nl;
  }
}
//////////////////////////////////////////////////////
//     0 1 2 3
// s = a b b c
void pusk()
{
  s = loads<string>();
  build();
}
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
int main() {
  vrooom();
  if( 0 ){
  } else {
    pusk();
  }}
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
//////                                          //////
////// Repeating Substring                      //////
//////                                          //////
////// A repeating substring is     a substring //////
////// that occurs in two (or more)   locations //////
////// in the string. Your task is  to find the //////
//////   longest repeating substring in a given //////
////// string.                                  //////
//////                                          //////
////// [ Input ]                                //////
////// The only input line has      a string of //////
////// length n that consists of     characters //////
////// a–z.                                     //////
//////                                          //////
////// [ Output ]                               //////
////// Print the   longest repeating substring. //////
////// If there are several  possibilities, you //////
////// can print any of them.    If there is no //////
////// repeating substring, print -1.           //////
//////                                          //////
////// [ Constraints ]                          //////
////// 1 ≤ n ≤ 1e5                              //////
//////                                          //////
////// [ Example ]                              //////
////// Input:                                   //////
////// cabababc                                 //////
//////                                          //////
////// Output:                                  //////
////// abab                                     //////
//////                                          //////
//////////////////////////////////////////////////////
///////////////////////////////////////////########///
///////////////////////////////////////////########///
///////////////////////////////////////////########///
// log: Някакъв актьор говори по        телевизията на
// въпроса защо играе лоши герои за някакъв заек Стоян
// и някакви глупости, че       Червената шапчица си е
// виновна, че вълкът я нападнал,       някакви такива
// простотии от национален ефир. Аз не мога да разбера
// вие какво поколение очаквате да   възпитате, когато
// нонстоп говорите за       страхливи зайци и мишки и
// смелите вълци и лъвове.                Жалка работа.
