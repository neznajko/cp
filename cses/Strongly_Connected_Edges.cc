// -*- c-file-style: "gnu" -*-
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
# include <bits/stdc++.h>
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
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
//////////////////////////////////////////////////////
inline void vrooom() {
  cin.tie( nullptr )->sync_with_stdio( false );
}
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
# define on( x ) ( x ).begin(),( x ).end()
# define siz( a ) (i32) (a).size()
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
typedef enum { BLACK, WHITE, GRAY, RED, 
               BLUE, ORANGE, MAGENTA, BROWN } colour_t;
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
///////////////////////////////////// /  /////////////
//////////////////////////////////// /  //////////////
/////////////////////////////////// /  ///////////////
////////////////////////////////// /  ////////////////
i32 n, m;
vector<vector<i32>> adj;
vector<colour_t> visited;
i32 n_visited = 0;
vector<vector<i32>> sce;
vector<vector<i32>> revs;
//
void dfs( i32 u, i32 t ){
  if( siz( adj[u] ) == 1 ){
    n_visited = 0;
    return;
  }
  visited[u] = GRAY;
  ++n_visited;
  for( auto v: adj[u] ){
    if(( v == t ) or ( visited[v] == BLACK )) continue;
      sce[u].push_back( v );
    if( visited[v] == WHITE ){
      dfs( v, u );
      if( n_visited == 0 ) return;
    }
  }
  visited[u] = BLACK;
}
void revs_dfs( i32 u ){
  visited[u] = GRAY;
  ++n_visited;
  for( auto v: revs[u]) {
    if( visited[v] == WHITE ){
      revs_dfs( v );
    }
  }
}
void revs_dfs() {
  n_visited = 0;
  revs.resize( n + 1 );
  for( i32 u = 1; u <= n; ++u ){
    visited[u] = WHITE;
    for( auto v: sce[ u ]){
      revs[v].push_back( u );
    }
  }
  revs_dfs( 1 );
  if( n_visited < n ){
    cout << "IMPOSSIBLE" << nl;
  } else {
    for( i32 u = 1; u <= n; ++u ){
      for( auto v: sce[ u ]){
        cout << u << sp << v << nl;
      }
    }
  }
}
void pusk( ){
  cin >> n >> m;
  adj.resize( n + 1 );
  while( m-- ){
    i32 a, b; cin >> a >> b;
    adj[a].push_back( b );
    adj[b].push_back( a );
  }
  visited.resize( n + 1, WHITE );
  sce.resize( n + 1 );
  dfs( 1, 1 );
  if( n_visited < n ){
    cout << "IMPOSSIBLE" << nl;
  } else {
    revs_dfs();
  }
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
////// Strongly Connected Edges                 //////
//////                                          //////
////// Given an undirected graph,  your task is //////
////// to choose a   direction for each edge so //////
////// that the resulting     directed graph is //////
////// strongly connected.                      //////
//////                                          //////
////// [ Input ]                                //////
////// The first input line has  two integers n //////
////// and m: the number     of nodes and edges.//////
////// The nodes are numbered 1,2,...,n.  After //////
////// this,   there are m lines describing the //////
////// edges.  Each line has two integers a and //////
////// b: there is an edge  between nodes a and //////
////// b. You may      assume that the graph is //////
////// simple, i.e., there are at most one edge //////
////// between two nodes and         every edge //////
////// connects two distinct nodes.             //////
//////                                          //////
////// [ Output ]                               //////
////// Print m lines describing  the directions //////
////// of the edges. Each line has two integers //////
////// a and b: there is an edge from node a to //////
////// node b. You can print any valid solution.//////
////// If there are no solutions,    only print //////
////// IMPOSSIBLE.                              //////
//////                                          //////
////// [ Constraints ]                          //////
////// 1 ≤ n ≤ 1e5                              //////
////// 1 ≤ m ≤ 2e5                              //////
////// 1 ≤ a,b ≤ n                              //////
//////                                          //////
////// [ Example ]                              //////
////// Input:                                   //////
////// 3 3                                      //////
////// 1 2                                      //////
////// 1 3                                      //////
////// 2 3                                      //////
//////                                          //////
////// Output:                                  //////
////// 1 2                                      //////
////// 2 3                                      //////
////// 3 1                                      //////
//////                                          //////
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
///////////////////////////////////////////########///
///////////////////////////////////////////########///
// log: There is also an important detail: the French
// police prefecture had classified the match as
// high-risk, partly because of the presence of
// radical far-right individuals among Levski
// supporters. It also anticipated possible clashes
// between ideologically opposed groups.    -- ChatGPT 
//
// Yeah, regarding the aggression from Marseille fans
// yesterday, well, it's not very French, let's say.
// In general, French people are quite snobbish and
// arrogant, so one of the reasons for the violence at
// protests on French streets is exactly this: it
// comes from people living in immigrant communities
// of North African origin, who are not fully accepted
// by French society. Outcasts, as a rule, are
// left-wing voters, so that might be one possible
// explanation for the origins of the resulting
// tension. I hope my logic is not very far-truth:)
//
// There is something rotten in the state of France.
//                                      -- Shakespeare
///////////////////////////////////////////########///
