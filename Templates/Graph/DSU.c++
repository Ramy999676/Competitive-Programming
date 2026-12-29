ll n , m , q , u , v ;
class DSU
{
public:
    ll n ;
    vector < int > leader , sz ;
    ll cnt = 0 ;
    DSU ( ll siz )
    {
        n = siz ;
        cnt = n ;
        leader.resize(n+1) ;
        sz.resize(n+1) ;
        init() ;
    }

    void init() 
    {
        for ( int i = 0 ; i <= n ; i ++ ) 
        {
            leader[i] = i ;
            sz[i] = 1 ;
        }
    }

    int get_leader ( int u )
    {
        if ( u == leader[u] ) return u ;
        return leader[u] = get_leader(leader[u]) ;
    }

    void make_friends( int u , int v ) 
    {
        u = get_leader(u) ;
        v = get_leader(v) ;

        if ( u == v ) return ;

        if ( sz[u] < sz[v] ) swap( u , v ) ;

        cnt -- ;
        leader[v] = u ;
        sz[u] += sz[v] ;
    }

    bool are_friends( int u , int v ) 
    {
        return (get_leader(u) == get_leader(v)) ;
    }
} ;