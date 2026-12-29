int mx ; 
int sz[N] ;
ll  sum[N] ;
ll  ans[N] ;
int big[N] ;
int col[N] ;
int freq[N] ;
vector < int > adj[N] ;
vector < pair < int , int > > queries[N] ;

// O(N)
void pree ( int u = 1 , int p = 0 )
{
    sz[u] = 1 ;
    for ( auto & v : adj[u] ) 
    {
        if ( v == p ) continue ;
        pree ( v , u ) ;
        sz[u] += sz[v] ;
        if ( big[u] == 0 || sz[v] > sz[big[u]] )
        big[u] = v ;
    }
}

void update ( int color , int d )
{
    if ( freq[color] + d > mx )
    mx ++ ;
    else if ( freq[color] == mx && sum[freq[color]] == color )
    mx -- ;

    sum[freq[color]] -= color ;
    freq[color] += d ;
    sum[freq[color]] += color ;
}

// O(size of subtree) = O(K)
void collect ( int u , int p , int d )
{
    update ( col[u] , d ) ;
    for ( auto & v : adj[u] ) 
    {
        if ( v == p ) continue ;
        collect ( v , u , d ) ;
    }
}

// O( N * log(N) + Q )
void dfs ( int u = 1 , int  p = 0 , bool keep = 1 )
{
    for ( auto & v : adj[u] ) 
    {
        if ( v == p || v == big[u] ) continue ;
        dfs ( v , u , 0 ) ;
    }
    
    // add heavy child in DS
    if ( big[u] )
    dfs ( big[u] , u , 1 ) ;
    
    // add cur node in DS
    update ( col[u] , +1 ) ;

    // add light children in DS
    for ( auto & v : adj[u] ) 
    {
        if ( v == p || v == big[u] ) continue ;
        collect ( v , u , +1 ) ;
    }

    // answer queries
    ans[u] = sum[mx] ;

    // revome from DS
    if ( !keep )
    collect ( u , p , -1 ) ; 
}