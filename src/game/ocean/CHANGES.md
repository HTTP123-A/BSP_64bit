# own/ocean: where it differs from the game on purpose
- coverage.cpp: the mask of a terrain is read with the real width of a picture row; the game takes the width of the picture for it (same result for all pictures in the game).
- coverage.cpp: when a terrain goes, the last mask moves into its place; the game copies it and frees the old one. Same masks afterwards.
- under_water.cpp: light beams whose sea is gone are not drawn; the game reads through an empty pointer there.
- spectrum.cpp: a sea without waves answers 0 for height and slope; the game reads behind the empty list.
- Copies of vectors and arrays are allocated with their real size, so addresses of later blocks differ.
- coast.cpp: the trail of a ship tells the shader at most 40 points, as many as its table holds; the game writes past the end with more.
- coast.cpp: the search for the start of a line of surf ends after as many steps as there are pieces; the game goes round for ever in some rings.
