//! minumim path cost between node u and anonter nodes 
//! O(( n + m ) log n )
ll n , m ;
vector < pair < int , ll > > adj[N] ;
vector < ll > cost( N , INF ) ;

void dijkstra ( ll start )
{
    cost[start] = 0 ;
    priority_queue < pair < ll , int > , vector < pair < ll , int > > , greater<> > pq ;

    pq.push( { 0 , start } ) ;

    while ( !pq.empty() )
    {
        auto [ c , u ] = pq.top() ;
        pq.pop() ;
        if ( c > cost[u] ) continue ;

        for ( auto [ v , w ] : adj[u] )
        {
            if ( cost[v] > c + w )
            {
                cost[v] = c + w ;
                pq.push( { cost[v] , v } ) ;
            }
        }
    }
}

int main() 
{
    cin >> n >> m ;
    for ( int i = 0 ; i < m ; i ++ ) 
    {
        int u , v ;
        ll w ;
        cin >> u >> v >> w ;
        adj[u].push_back( { v , w } ) ;
        adj[v].push_back( { u , w } ) ; 
    }

    int start ;
    cin >> start ;
    
    // fill ( all ( cost ) , INF ) ;
    dijkstra ( start ) ;

    for ( int i = 1 ; i <= n ; i ++ ) 
    {
        if ( cost[i] == INF )
        cout << "INF" << el ;
        else 
        cout << cost[i] << el ;
    }
}
//////////////////!Bellman ford////////////
//! minimum path cost between node u and another nodes (Bellman Ford)
const ll INF = 1e18 ;

int n , m ;
vector < int > x , y ;
vector < ll > z ;
vector < ll > dis ( N , INF ) ;

bool bellman_ford ( int start )
{
    dis[start] = 0 ;

    for ( int i = 1 ; i <= n ; i ++ )
    {
        bool update = false ;
        for ( int j = 0 ; j < m ; j ++ )
        {
            int u = x[j] , v = y[j] ;
            ll w = z[j] ;

            // if ( dis[v] > dis[u] + w )
            if ( dis[u] != INF && dis[v] > dis[u] + w )
            {
                dis[v] = dis[u] + w ;
                update = true ;
            }

        }
        
        if ( !update ) break ;

        if ( update && i == n ) 
        return false ;
    }

    return true ;
}

int main()
{
    cin >> n >> m ;

    x.resize(m) ;
    y.resize(m) ;
    z.resize(m) ;

    for ( int i = 0 ; i < m ; i ++ )
    {
        cin >> x[i] >> y[i] >> z[i] ;
        // لو الجراف undirected ضيف كمان:
        // x.push_back(y[i]);
        // y.push_back(x[i]);
        // z.push_back(z[i]);
        // m++;
    }

    int start ;
    cin >> start ;

    // fill(all(dis), INF) ;

    if ( !bellman_ford(start) )
    {
        cout << "Negative Cycle Detected" << el ;
        return ; 
    }

    for ( int i = 1 ; i <= n ; i ++ )
    {
        if ( dis[i] == INF )
        cout << "INF" << el ;
        else
        cout << dis[i] << el ;
    }
}
//////////////////!Floyd//////////////
ll dis[M][M] ;

for ( int i = 1 ; i <= M ; i ++ )
{
    for ( int j = 1 ; j <= M ; j ++ )
    {
        if ( i == j ) dis[i][j] = 0 ;
        else dis[i][j] = INF ;
    }
} 

for ( int k = 1 ; k <= M ; k ++ ) 
{
    for ( int i = 1 ; i <= M ; i ++ ) 
    {
        for ( int j = 1 ; j <= M ; j ++ ) 
        {
            if ( dis[i][k] < INF && dis[k][j] < INF ) 
            {
                dis[i][j] = min ( dis[i][j] , dis[i][k] + dis[k][j] ) ;
            }
        }
    }
}
