const int LOG = 30 ;
int up[N][LOG] , depth[N] ;
vector < int > adj[N] ;

void dfs ( int u , int p = 0 )
{
    for ( auto v : adj[u] )
    {
        if ( v == p ) continue ;
        
        depth[v] = depth[u] + 1 ;
        up[v][0] = u ;
        
        for ( int j = 1 ; j < LOG ; j ++ )
        {
            up[v][j] = up[up[v][j-1]][j-1] ;
        }

        dfs ( v , u ) ;
    }
}

int kth_ancestor ( int u , int k )
{
    for ( int bit = 0 ; bit < LOG ; bit ++ )
    {
        if ( ( k >> bit ) & 1 )
        {
            u = up[u][bit] ;
        }
    }

    return u ;
}

int lca ( int u , int v )
{
    if ( depth[u] < depth[v] )
    swap ( u , v ) ;

    int k = depth[u] - depth[v] ;
    u = kth_ancestor ( u , k ) ;

    if ( u == v ) return u ;

    for ( int j = LOG - 1 ; j >= 0 ; j -- )
    {
        if ( up[u][j] != up[v][j] )
        {
            u = up[u][j] ;
            v = up[v][j] ;
        }
    }

    return up[u][0] ;
}
ll calc_dis ( ll u , ll v )
{
    return ( depth[u] + depth[v] - 2 * depth[lca(u,v)] ) ;
}
