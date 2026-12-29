/*
    traverse
    https://codeforces.com/contest/500/problem/A
    https://codeforces.com/problemset/problem/893/C
    tree
    https://www.spoj.com/problems/PT07Y/en/?__cf_chl_tk=jCZ_W481nN.VgjGDKLXQASC9C_m7qHDuwVLybOoJRrU-1791105121-1.0.1.1-828M_oFw7JPvhQaVMnObyotKRe9LPzdg0xW61K3YIWU
    grid
    https://cses.fi/problemset/task/1192 
*/
//!!!!!!!!!!!!!!!!!! Normal dfs !!!!!!!!!!!!!!!!!! 
ll n , m , u , v ;
vector < int > adj[N] ;
bool vis[N] ;
void dfs ( int u )
{
    vis[u] = 1 ;
    for ( auto v : adj[u] )
    {
        if ( !vis[v] )
        { dfs(v) ; }
    }
}
//!!!!!!!!!!!!!!!!!! Depth_And_Sub_Tree !!!!!!!!!!!!!!!!!!
ll n , m , u , v ;
vector < int > adj[N] ;
int depth[N] , sub[N] ;
void dfs ( int u , int p = -1 )
{
    sub[u] = 1 ;
    for ( auto v : adj[u] )
    {
        if ( v == p ) continue ;
        
        depth[v] = depth[u] + 1 ;
        dfs( v , u ) ;
        sub[u] += sub[v] ;
    }
}
//!!!!!!!!!!!!!!!!!! is_cyclic !!!!!!!!!!!!!!!!!!
ll n , m , u , v ;
vector < int > adj[N] ;
bool vis[N] ;
bool is_cyclic ( int u , int p = -1 )
{
    vis[u] = true ;
    for ( auto v : adj[u] )
    {
        if ( vis[v] && v != p ) return true ;
        else if ( !vis[v] )
        {
            if ( is_cyclic ( v , u ) ) 
            return true ;
        }
    }
    return false ;
}
//!!!!!!!!!!!!!!!!!! is_cyclic_and_path !!!!!!!!!!!!!!!!!!
// find cycle and path
ll n , m , u , v ;
vector < int > adj[N] ;
bool vis[N] ;

int parent[N] ;
vector < int > ans ;
bool is_cyclic ( int u , int p = -1 )
{
    vis[u] = true ;
    parent[u] = p ;
    for ( auto v : adj[u] )
    {
        if ( v == p ) continue ;

        if ( vis[v] ) 
        {
            ans.push_back(v) ; 
            ll pa = u ;
            while ( pa != v )
            {
                ans.push_back(pa) ; 
                pa = parent[pa] ;
            }
            ans.push_back(v) ;
            reverse(all(ans)) ;
            return 1 ;
        }
        else if ( !vis[v] )
        {
            if ( is_cyclic ( v , u ) ) 
            return true ;
        }

    }
    return false ;
}
//!!!!!!!!!!!!!!!!!! mark all nodes in cycles !!!!!!!!!!!!!!!!!!
ll n , m , u , v ;
vector < int > adj[N] ;
bool vis[N] ;
bool in_cycle[N] ;
int parent[N] ;
vector < int > ans ;
void cycles ( int u , int p = -1 )
{
    vis[u] = true ;
    parent[u] = p ;
    for ( auto v : adj[u] )
    {
        if ( v == p ) continue ;
 
        if ( vis[v] )
        {
            ll pa = u ;
            while ( !in_cycle[pa] ) 
            {
                in_cycle[pa] = 1 ;
                if ( pa == v ) break ;
                pa = parent[pa] ;
            }
        }
        else if ( !vis[v] )
        {
            cycles ( v , u ) ;
        }
    }
}
//!!!!!!!!!!!!!!!!!! grid !!!!!!!!!!!!!!!!!!
ll n , m , u , v , c ;
char a[N][M] ;
bool vis[N][M] ;
int dx[] = { 1 , -1 , 0 , 0 } ;
int dy[] = { 0 , 0 , 1 , -1 } ;
bool ok ( ll i , ll j )
{
    return ( i >= 0 && i < n && j >= 0 && j < m && !vis[i][j] ) ;
}
void dfs ( ll i , ll j )
{
    vis[i][j] = 1 ;
    for ( int k = 0 ; k < 4 ; k ++ )
    {
        ll nx = i + dx[k] ;
        ll ny = j + dy[k] ;

        if ( ok ( nx , ny ) )
        {
            dfs ( nx , ny ) ;
        }
    }
}
//!!!!!!!!!!!!!!!!!! is_cyclic__directed !!!!!!!!!!!!!!!!!!
ll n , m , u , v ;
vector < int > adj[N] ;
int vis[N] ;
const int NOT_VISITED = 0 , IN_PROGRESS = 1 , VISITED = 2 ;
bool is_cyclic_directed ( int u )
{
    vis[u] = IN_PROGRESS ;
    for ( auto v : adj[u] )
    {
        if ( vis[v] == NOT_VISITED )
        {
            if ( is_cyclic_directed (v) )
            {
                return true ;
            }
        }
        else if ( vis[v] == IN_PROGRESS ) return true ; 
         
    }
    vis[u] = VISITED ; 
    return false ; 
}
//!!!!!!!!!!!!!!!!!! topological sort !!!!!!!!!!!!!!!!!!
ll n , m , u , v ;
vector < int > adj[N] ;
bool vis[N] ;
void topol ( int u )
{
    vis[u] = true ;
    for ( auto v : adj[u] )
    {
        if ( !vis[v] ) topol(v) ;
    }
    cout << u << ' ' ; 
}
//!!!!!!!!!!!!!!!!!!!!!!odd cycle!!!!!!!!!!!!!!!!!!!!!!!!
vector < int > adj[N] ;
int color[N] ;

bool dfs ( int u , int c = 1 )
{
    color[u] = c ;

    for (int v : adj[u])
    {
        if (color[v] == 0)
        {
            if ( dfs ( v , c == 1 ? 2 : 1 ) )
                return true ;
        }
        else if (color[v] == color[u])
        {
            return true ;
        }
    }

    return false ;
}
//=====================diameter=================
vector<int> adj[N];

int mx_dist, mx_node;

void dfs ( int u = 1 , int p = 0 , int d = 0 )
{
    if ( d > mx_dist )
    {
        mx_dist = d ;
        mx_node = u ;
    }

    for ( auto v : adj[u] )
    {
        if(v == p) continue ;

        dfs(v, u, d + 1) ;
    }
}

int main()
{
    // DFS من أي Node
    mx_dist = -1 ;
    dfs(1, 0, 0) ;

    int A = mx_node ;

    // DFS من أبعد Node
    mx_dist = -1;
    dfs(A, 0, 0);

    cout << mx_dist << '\n' ;

}