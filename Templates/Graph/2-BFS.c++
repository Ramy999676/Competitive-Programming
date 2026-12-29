//!!!!!!!!!!!!!!!!!! Normal bfs !!!!!!!!!!!!!!!!!! 
ll n , m , u , v ;
vector < int > adj[N] ; 
int dis[N] ;
void bfs ( int src )
{
    memset ( dis , OO , sizeof dis ) ;
    dis[src] = 0 ;
    queue < int > q ;
    q.push(src) ;

    while ( !q.empty() )
    {
        u = q.front() ; 
        q.pop() ;
        for ( auto v : adj[u] )
        {
            if ( dis[v] == OO )
            {
                q.push(v) ;
                dis[v] = dis[u] + 1 ;
            }
        }
    }
}
//!!!!!!!!!!!!!!!!!! Bicolored bfs !!!!!!!!!!!!!!!!!! 
ll n , m , u , v ;
vector < int > adj[N] ; 
int color[N] ;
bool bi_colored( int src )
{
    queue < int > q ;
    color[src] = 1 ; 
    q.push(src) ; 

    while ( !q.empty() )
    {
        u = q.front() ; 
        q.pop() ; 

        for ( auto v : adj[u] )
        {
            if ( color[v] == 0 )
            {
                color[v] = ( color[u] == 1 ? 2 : 1 ) ;
                q.push(v) ;
            }
            else if ( color[v] == color[u] ) 
            return 0 ;
        }
    }
    return 1 ;
}
//!!!!!!!!!!!!!!!!!! grid bfs !!!!!!!!!!!!!!!!!!!!!! 
ll n , m , X , Y , XX , YY ;
char a[M][M] ;
int dx[] = { 1 , -1 , 0 , 0 } ;
int dy[] = { 0 , 0 , 1 , -1 } ;
char dc[] = { 'D' , 'U' , 'R' , 'L' } ;
bool ok ( ll i , ll j ) 
{
    return ( i >= 0 && i < n && j >= 0 && j < m && ( a[i][j] == '.' || a[i][j] == 'B' ) ) ;
}
void bfs ( int i , int j  )
{
    queue < pair < int , int > > q ;
    q.push( { i , j } ) ;

    while ( !q.empty() )
    {
        pair < int , int > u = q.front() ; 
        q.pop() ;
        for ( int k = 0 ; k < 4 ; k ++ )
        {
            ll nx = u.first + dx[k] ;
            ll ny = u.second + dy[k] ;

            if ( ok ( nx , ny ) ) 
            {
                q.push ( { nx , ny } ) ;
                a[nx][ny] = dc[k] ;
            }
        }
    }
}
