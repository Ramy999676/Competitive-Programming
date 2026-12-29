//////////////////////////////////!Bridges_&_Articulation_points//////////////////////////////////////!
ll n , m ;
bool vis[N] ;
vector < int > adj[N] ;
vector < int > low (N) ;
vector < int > depth(N) ;
vector < int > cut_point ;
vector < pair < int , int > > bridges ;

void dfs ( int u = 1 , int p = 0 )
{
    vis[u] = 1 ;
    
    int childs = 0 ;
    bool is_cut_point = 0 ;

    depth[u] = depth[p] + 1 ;
    low[u] = depth[u] ;

    for ( auto & v : adj[u] )
    {
        if ( v == p ) continue ;
        if ( vis[v] ) // back-edge
        {
            low[u] = min ( low[u] , depth[v] ) ;
            continue ;
        }

        childs ++ ;
        dfs ( v , u ) ;

        low[u] = min ( low[u] , low[v] ) ;
        
        // this is a tree edge 
        // check if it a bridge or not 
        if ( low[v] > depth[u] )
        {
            bridges.push_back ( {min( u , v ) , max ( u , v )} ) ;
        }

        if ( low[v] >= depth[u] && p != 0 )
        {
            is_cut_point = 1 ;
        }
    }
    
    if ( p == 0 && childs > 1 ) 
    is_cut_point = 1 ;

    if ( is_cut_point )
    cut_point.push_back(u) ;
}
////////////////////////////////////////!tarjan+tree_compress+max_diameter////////////////////////////////!
ll n , m ;
vector < pair < int , int > > adj[N] ;
bool vis[N] ;
int depth[N] ;
int low[N] ;
bool is_bridge[N] ;

int cur_idx = 0 ;
vector < int > id(N, -1) ;
vector < int > tree[N] ;

void dfs( int u = 1 , int p = 0 ) // tarjan
{
    vis[u] = 1 ;
    depth[u] = depth[p] + 1 ;
    low[u] = depth[u] ;

    for (auto & [v, idx] : adj[u]) {
        if (v == p) continue ;
        if (vis[v]) {
            low[u] = min(low[u], depth[v]) ;
            continue ;
        }

        dfs(v, u) ;

        low[u] = min(low[u], low[v]) ;

        if (low[v] > depth[u]) {
            is_bridge[idx] = 1 ;
        }
    }
}

void compress_components(int u) 
{
    id[u] = cur_idx ;
    for (auto & [v, idx] : adj[u]) 
    {
        if (id[v] != -1 || is_bridge[idx]) continue ;
        compress_components(v) ;
    }
}

void build_bridge_tree() 
{
    for ( int u = 1 ; u <= n ; u ++ ) 
    {
        for (auto & [v , idx] : adj[u]) 
        {
            if (id[u] != id[v])
            {
                tree[id[u]].push_back(id[v]) ;
                tree[id[v]].push_back(id[u]) ;
            }
        }
    }
}

vector < int > bfs(int src) 
{
    queue < int > q ; 
    q.push(src) ;
    vector < int > dis(n + 5 , -1) ;
    dis[src] = 0 ;
    
    while (!q.empty()) 
    {
        int u = q.front() ;
        q.pop() ;
        for (auto & v : tree[u]) 
        {
            if (dis[v] == -1) 
            {
                dis[v] = dis[u] + 1 ;
                q.push(v) ;
            }
        }
    }
    return dis ;
}

long long get_max_bridges_path() 
{
    dfs() ;

    for ( int i = 1 ; i <= n ; i ++ ) 
    {
        if (id[i] != -1) continue ;
        compress_components(i) ;
        cur_idx ++ ;
    }

    build_bridge_tree() ;

    vector < int > d = bfs(0) ; 
    
    int mx_node = 0 ;
    for ( int i = 0 ; i < cur_idx ; i ++ ) 
    {
        if ( d[i] > d[mx_node] ) mx_node = i ;
    }

    vector < int > mx_d = bfs(mx_node) ;

    long long ans = 0 ;
    for (int i = 0 ; i < cur_idx ; i ++ ) 
    {
        if ( mx_d[i] > ans ) ans = mx_d[i] ;
    }

    return ans ;
}

//////////////////////////!SCC///////////////////////////////////////////////!
int n , m ;
int idx[N] ;
bool vis[N] ;
vector < int > comp , order , roots ;
vector < vector < int > > adj(N) , rev_adj(N) , dag(N) , scc ; //! remember  rev_adj

void dfs ( int u )
{
    vis[u] = 1 ;
    for ( auto & v : adj[u] )
    {
        if ( !vis[v] ) dfs ( v ) ;
    }
    order.push_back(u) ;
}

void dfs_scc ( int u )
{
    vis[u] = 1 ;
    comp.push_back(u) ;
    for ( auto & v : rev_adj[u] )
    {
        if ( !vis[v] ) dfs_scc ( v ) ;
    }
}

void build_sccs() 
{
    for ( int i = 1 ; i <= n ; i ++ )
    {
        if ( !vis[i] ) dfs ( i ) ;
    }

    reverse(all(order)) ;
    for ( int i = 1 ; i <= n ; i ++ ) vis[i] = 0 ;

    for ( auto u : order )
    {
        if ( vis[u] ) continue ;

        comp.clear() ;
        dfs_scc ( u ) ;
        scc.push_back(comp) ;
        
        int root = comp.front() ;
        roots.push_back(root) ;
        for ( int v : comp ) {
            idx[v] = root ;
        }
    }
}

void get_dag() 
{
    for ( int u = 1 ; u <= n ; u ++ )
    {
        for ( auto & v : adj[u] )
        {
            if ( idx[u] != idx[v] ) {
                dag[idx[u]].push_back(idx[v]) ;
            }
        }
    }
    
    for ( auto root : roots ) 
    {
        sort(all(dag[root]));
        dag[root].erase(unique(all(dag[root])), dag[root].end());
    }
}
/*==============================================*/
void Captain()
{
    cin >> n >> m ;
    for ( int i = 0 ; i < m ; i ++ )
    {
        ll u , v ; cin >> u >> v ;
        adj[u].push_back(v) ;
        rev_adj[v].push_back(u) ;
    }

    build_sccs() ;
    get_dag() ;
}