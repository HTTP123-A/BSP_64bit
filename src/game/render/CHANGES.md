# own/render: where it differs from the game on purpose
- lights.cpp: lists grow from 4 instead of 1 (shared Array); the order in the lists is the same.
- pools.cpp, batches.cpp: no difference meant. batches.cpp still calls the sort of the game, so that equal entries keep its order.
