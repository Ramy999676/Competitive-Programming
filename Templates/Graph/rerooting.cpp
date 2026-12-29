ll n ;
vector < ll > adj[N] ; 
ll depth[N] , ans[N] ;

void dfs ( int u , int p ) 
{
    depth[u] = 0 ;
    for ( auto & v : adj[u] ) 
    {
        if ( v == p ) continue ;

        dfs ( v , u ) ;

        depth[u] = max ( depth[u] , depth[v] + 1 ) ; 
    }
}

void dfs2 ( int u , int p , ll ans_from_par ) 
{
    ans[u] = max ( depth[u] , ans_from_par ) ;

    multiset < ll > mst ; 
    for ( auto & v : adj[u] ) 
    {
        if ( v != p ) 
        {
            mst.insert(depth[v]) ;
        }
    }

    for ( auto & v : adj[u] ) 
    {
        if ( v == p ) continue ;

        // undo
        mst.erase(mst.find(depth[v])) ;

        // solve
        
            // get ans from parent
            ll nw_ans_par = ans_from_par + 1 ;

            // get ans from another child
            if ( mst.size() ) nw_ans_par = max ( nw_ans_par , *mst.rbegin() + 2 ) ; 

            // store ans 
            dfs2 ( v , u , nw_ans_par ) ;

        // redo
        mst.insert(depth[v]) ;
    }
}