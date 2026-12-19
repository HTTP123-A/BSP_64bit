# Where this code differs from the exe on purpose
- Pool of small blocks: when its 7 MB are used up a block comes from the heap; the exe wrote past the end.
- String: a negative length counts as 0. Replacing an empty text in a text does nothing; the exe never came back. Appending or assigning a part of the string to itself works.
- Numbers as text: an exact tie (32.2890625 with six digits) is rounded to the even digit, the exe rounded up.
- std::map: erasing the end node does nothing, the exe threw an exception nobody caught. A hint for the place of a new element is ignored, the result is the same.
- std::vector, std::list: the checks for "too long" and for iterators of another container are gone.
- Growing arrays: the new memory is taken before the old is freed, and the value may lie in the array itself.
- View matrix for an "up" along the line of sight: always pushed aside; the exe did not when two axes of the sight are equally long.
- Squaring a matrix whose up and front are nearly parallel: the last digits are noise in both, so the results differ.
- Where a way enters a box: the same planes, but worked out in another order; 5 of 120 made-up ways that graze an edge or run along an axis are a hit for ours and none for the exe. The exe's own second test (does the way touch the box) agrees with ours.
