// SQ = n / sqrt(q)
//! O( ( N + Q ) * sqrt(N) * f ) ; f = time of ( add and remove)
ll cur , ans[N] ;
struct query
{
    int l , r , idx ;
    bool operator < ( query & other ) const
    {
        if ( l / SQ != other.l / SQ ) return l / SQ < other.l / SQ ;
        return ( l / SQ & 1 ? r < other.r : r > other.r ) ;
    }
};

void add ( int idx )
{

}
void remove ( int idx )
{

}

void MO ( vector < query > & queries )
{
    sort(all(queries)) ;

    int L = 0 , R = -1 ;

    for ( auto & q : queries )
    {
        while ( R < q.r )  add(++R) ;
        while ( L > q.l )  add(--L) ;
        while ( R > q.r )  remove(R--) ;
        while ( L < q.l )  remove(L++) ;

        // answer
        ans[q.idx] = cur ;
    }
}