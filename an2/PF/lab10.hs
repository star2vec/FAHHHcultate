data Tree = Empty  -- arbore vid
   | Node Int Tree Tree Tree -- arbore cu valoare de tip Int in radacina si 3 fii
      
extree :: Tree
extree = Node 4 (Node 5 Empty Empty Empty) 
                (Node 3 Empty Empty (Node 1 Empty Empty Empty)) Empty

class ArbInfo t where
  level :: t -> Int -- intoarce inaltimea arborelui; pt un arbore vid
                      -- se considera ca are inaltimea 0
  sumval :: t -> Int -- intoarce suma valorilor din arbore
  nrFrunze :: t -> Int -- intoarce nr de frunze al arborelui

--level extree
-- 3
--sumval extree
-- 13
--nrFrunze extree
-- 2

instance ArbInfo Tree where
  level Empty = 0
  level (Node _ a b c) = 1 + maximum [level a, level b, level c]

  sumval Empty = 0
  sumval (Node x a b c) = x + sumval a + sumval b + sumval c

  nrFrunze Empty = 0
  nrFrunze (Node _ Empty Empty Empty) = 1
  nrFrunze (Node _ a b c) = nrFrunze a + nrFrunze b + nrFrunze c


class Scalar a where
  zero :: a
  one :: a
  adds :: a -> a -> a
  mult :: a -> a -> a
  negates :: a -> a
  recips :: a -> a

instance Scalar Double where
  zero = 0
  one = 1
  adds = (+)
  mult = (*)
  negates = negate
  recips x = 1/x

class (Scalar a) => Vector v a where
  zerov :: v a
  onev :: v a
  addv :: v a -> v a -> v a -- adunare vector
  smult :: a -> v a -> v a  -- inmultire cu scalare
  negatev :: v a -> v a -- negare vector

data V2 a = V2 a a   deriving Show
data V3 a = V3 a a a deriving Show

instance Scalar a => Vector V2 a where
  zerov = V2 zero zero
  onev  = V2 one one
  addv (V2 x1 y1) (V2 x2 y2) = V2 (adds x1 x2) (adds y1 y2)
  smult k (V2 x y) = V2 (mult k x) (mult k y)
  negatev (V2 x y) = V2 (negates x) (negates y)

instance Scalar a => Vector V3 a where
  zerov = V3 zero zero zero
  onev  = V3 one one one
  addv (V3 x1 y1 z1) (V3 x2 y2 z2) = V3 (adds x1 x2) (adds y1 y2) (adds z1 z2)
  smult k (V3 x y z) = V3 (mult k x) (mult k y) (mult k z)
  negatev (V3 x y z) = V3 (negates x) (negates y) (negates z)

