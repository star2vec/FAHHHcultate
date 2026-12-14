
class Collection c where
  empty :: c key value
  singleton :: key -> value -> c key value
  insert
      :: Ord key
      => key -> value -> c key value -> c key value
  clookup :: Ord key => key -> c key value -> Maybe value
  delete :: Ord key => key -> c key value -> c key value
  keys :: c key value -> [key]
  values :: c key value -> [value]
  toList :: c key value -> [(key, value)]
  fromList :: Ord key => [(key,value)] -> c key value

  keys c = map fst (toList c)
  values c = map snd (toList c)
  fromList [] = empty
  fromList ((k, v) : rest) = insert k v (fromList rest)

newtype PairList k v
  = PairList { getPairList :: [(k, v)] }

instance Collection PairList where
  empty = PairList []
  singleton k v = PairList [(k, v)]
  clookup k (PairList l) = lookup k l

  insert k v (PairList []) = PairList [(k, v)]
  insert k v (PairList ((k2, v2) : rest)) = if k2 == k
                                              then PairList ((k, v) : rest)
                                              else PairList ((k2, v2) : getPairList (insert k v (PairList rest)))

  delete k (PairList []) = PairList []
  delete k (PairList ((k2, v2) : rest)) = if k2 == k
                                              then PairList rest
                                              else PairList ((k2, v2) : getPairList (delete k (PairList rest)))
  toList (PairList l) = l

data SearchTree key value
  = Empty
  | BNode
      (SearchTree key value) -- elemente cu cheia mai mica
      key                    -- cheia elementului
      (Maybe value)          -- valoarea elementului
      (SearchTree key value) -- elemente cu cheia mai mare

instance Collection SearchTree where
  empty = Empty

  singleton k v = BNode Empty k (Just v) Empty

  insert k v Empty = singleton k v
  insert k v (BNode st k2 val dr)
    | k < k2    = BNode (insert k v st) k2 val dr
    | k > k2    = BNode st k2 val (insert k v dr)
    | otherwise = BNode st k (Just v) dr

  clookup _ Empty = Nothing
  clookup k (BNode st k2 val dr)
    | k < k2    = clookup k st
    | k > k2    = clookup k dr
    | otherwise = val

  delete _ Empty = Empty
  delete k (BNode st k2 val dr)
    | k < k2    = BNode (delete k st) k2 val dr
    | k > k2    = BNode st k2 val (delete k dr)
    | otherwise = BNode st k2 Nothing dr

  toList Empty = []
  toList (BNode st k Nothing dr)  = toList st ++ toList dr
  toList (BNode st k (Just v) dr) = toList st ++ [(k, v)] ++ toList dr

balance :: SearchTree key value -> SearchTree key value
balance = undefined
