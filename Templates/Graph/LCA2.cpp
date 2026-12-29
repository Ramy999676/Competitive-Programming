const int LOG = 30 ;

vector < pair < int , int > > adj[N] ;
int depth[N] ;
int up[N][LOG] ;

struct Node
{
    ll sum ;
    int mx ;
    int mn ;
    
    Node()
    {
        sum = 0 ;
        mx = -1e9 ;
        mn = 1e9 ;
    }

    Node ( ll _sum, int _mx , int _mn ) 
    {
        sum = _sum ;
        mx = _mx ;
        mn = _mn ;
    }

    static Node merge ( Node a , Node b )
    {
        Node res ;
        res.sum = a.sum + b.sum ;
        res.mx = max ( a.mx , b.mx ) ;
        res.mn = min ( a.mn , b.mn ) ;
        return res ;
    }
};

Node val[N][LOG] ;

void dfs ( int u , int p = 0 )
{
    for ( auto [ v , w ] : adj[u] )
    {
        if ( v == p ) continue ;

        depth[v] = depth[u] + 1 ;
        up[v][0] = u ;
        val[v][0] = Node(w, w, w) ;

        for ( int j = 1 ; j < LOG ; j ++ )
        {
            up[v][j] = up[up[v][j-1]][j-1] ;
            val[v][j] = Node::merge ( val[v][j-1] , val[up[v][j-1]][j-1] ) ;
        }

        dfs ( v , u ) ;
    }
}

pair < int , Node > kth_ancestor ( int u , int k )
{
    Node res ;

    for ( int bit = 0 ; bit < LOG ; bit ++ )
    {
        if ( (k >> bit) & 1 )
        {
            res = Node::merge ( res, val[u][bit] ) ;
            u = up[u][bit] ;
        }
    }

    return { u , res } ;
}

Node query ( int u , int v )
{
    Node res ;

    if ( depth[u] < depth[v] ) swap ( u , v ) ;

    auto tmp = kth_ancestor ( u , depth[u] - depth[v] ) ;

    u = tmp.first ;
    res = Node::merge ( res , tmp.second ) ;

    if ( u == v ) return res ;

    for ( int j = LOG - 1 ; j >= 0 ; j -- )
    {
        if ( up[u][j] != up[v][j] )
        {
            res = Node::merge ( res , val[u][j] ) ;
            res = Node::merge ( res , val[v][j] ) ;
            u = up[u][j] ;
            v = up[v][j] ;
        }
    }

    res = Node::merge ( res , val[u][0] ) ;
    res = Node::merge ( res , val[v][0] ) ;

    return res ;
}

int lca ( int u , int v )
{
    if ( depth[u] < depth[v] )
    swap ( u , v ) ;

    int k = depth[u] - depth[v] ;
    u = kth_ancestor ( u , k ).first ;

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