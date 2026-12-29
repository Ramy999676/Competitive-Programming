vector < ll > blk ;
ll blk_sz ;

void build ( ll n )
{
    blk_sz = sqrt(n) + 1 ;
    ll num_blks = ( n + blk_sz - 1 ) / blk_sz ;
    blk.assign ( num_blks , 0 ) ;

    for ( int i = 0 ; i < n ; i ++ )
    {
        blk[ i / blk_sz ] += v[i] ;
    }
}

void update ( ll idx , ll val )
{
    ll blk_idx = idx / blk_sz ;

    blk[blk_idx] -= v[idx] ;
    v[idx] = val ;
    blk[blk_idx] += v[idx] ;
}

ll query ( ll idx )
{
    if ( idx < 0 ) return 0 ;
    
    ll sum = 0 ;
    ll target_blk = idx / blk_sz ;

    for ( int i = 0 ; i < target_blk ; i ++ )
    sum += blk[i] ;
    
    ll start_idx = target_blk * blk_sz ;
    for ( int i = start_idx ; i <= idx ; i ++ )
    sum += v[i] ;

    return sum ;
}