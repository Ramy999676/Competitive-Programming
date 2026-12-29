struct Trie 
{
    struct Node
    {
        Node*ch[26] ;
        int prefix , End ; 

        Node()
        {
            memset ( ch , 0 , sizeof ch ) ;
            prefix = End = 0 ;
        }
    };
    
    Node* root = new Node() ;
    void insert ( string & s )
    {
        Node * cur = root ;

        for ( auto it : s )
        {
            int idx = it - 'a' ;
            if ( cur -> ch[idx] == 0 )
            {
                cur -> ch[idx] = new Node() ;
            }
            cur = cur -> ch[idx] ; 
            cur -> prefix ++ ; 
        }
        
        cur -> End ++ ; 
    }

    void erase ( const string & s )
    {
        Node * cur = root ;
        vector < Node * > path ;

        for ( auto it : s )
        {
            int idx =  it - 'a' ;
            
            if ( cur -> ch[idx] == 0 )
            return ;
            
            cur = cur -> ch[idx] ;
            path.push_back(cur) ;
        }

        if ( cur -> End == 0 )
        return ;

        cur -> End -- ;

        for ( int i = s.size() - 1 ; i >= 0 ; i -- )
        {
            Node * node = path[i] ;
            node -> prefix -- ;

            if ( node -> prefix == 0 && node -> End == 0 ) 
            {
                int idx = s[i] - 'a' ;
                if ( i == 0 )
                {
                    root -> ch[idx] = 0 ;
                }
                else
                path[i-1] -> ch[idx] = 0 ;

                delete node ;
            }
        }
    }

    bool search ( string & s ) 
    {
        Node * cur = root ;

        for ( auto it : s )
        {
            int idx = it - 'a' ;
            if ( cur-> ch[idx] == 0 )
            {
                return false ;
            }
            cur = cur -> ch[idx] ; 
        }
        
        return cur -> End ;
    }

    int count ( string & s ) 
    {
        Node * cur = root ;

        for ( auto it : s )
        {
            int idx = it - 'a' ;
            if ( cur-> ch[idx] == 0 )
            {
                return false ;
            }
            cur = cur -> ch[idx] ; 
        }
        
        return cur -> End ;
    }

    int count_pref ( string & s ) 
    {
        Node * cur = root ;

        for ( auto it : s )
        {
            int idx = it - 'a' ;
            if ( cur-> ch[idx] == 0 )
            {
                return false ;
            }
            cur = cur -> ch[idx] ; 
        }
        
        return cur -> prefix ;
    }
};