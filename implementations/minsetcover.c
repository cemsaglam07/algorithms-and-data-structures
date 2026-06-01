/*
Declare min_set_cover function
count = 0
loop size 1 to number_of_covers:
    if backtrack(start=0, depth=0, size=size) return true

Declare backtrack:
    if depth = target_size:
        if (constraint satisfied):
            *count = target_size;
            return true
        return 0
    loop c = start to number_of_covers:
        covers[depth] = c;
        if backtrack(start=c + 1, depth=depth + 1, target_size=target_size):
            return true
    return false

Declare constraint:
for each set:
    for each cover:
        not covered breaks
*/