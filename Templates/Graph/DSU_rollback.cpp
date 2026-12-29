class DSU
{
public:
    ll n ;
    vector < int > leader , sz ;
    stack < array < int , 7 > > st ;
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
        return get_leader(leader[u]) ;
    }

    void make_friends ( int u , int v )
    {
        u = get_leader(u) ;
        v = get_leader(v) ;

        if ( u == v )
        {
            st.push({-1,-1,-1,-1,-1,-1,-1}) ;
            return ;
        }

        if ( sz[u] < sz[v] ) swap(u , v) ;

        st.push({
            u ,
            v ,
            sz[u] ,
            leader[v] ,
            cnt
        }) ;

        cnt -- ;

        leader[v] = u ;
        sz[u] += sz[v] ;
    }

    bool are_friends ( int u , int v )
    {
        return get_leader(u) == get_leader(v) ;
    }

    void rollback ( int k )
    {
        while ( k -- && !st.empty() )
        {
            auto [u , v , sz_u , mn_u , mx_u , pa_v , prev_cnt] = st.top() ;
            st.pop() ;

            if ( u == -1 ) continue ;

            sz[u] = sz_u ;
            leader[v] = pa_v ;
            cnt = prev_cnt ;
        }
    }
};