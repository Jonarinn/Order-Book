# Intrusive Free Lists

These are a type of linked list that is optimized for mighly mobile data. Such as 
It does this by eleminating the node structure and its dependency within the data structure.

## The wrapper problem

With normal list like `std::list<Order> orders;` when you insert an object the list allocates new place in memory for `Order` which will then be double allocated. This can be prevented by having the list store a pointer to a Order like `std::list<Order*> orders;`. However, with this there is a new performance issue for the CPU's cache prefetcher: **double pointer chasing**.

This is because now the cpu has to fetch the memory twice from ram, first when it gets the `.Next` element in the list and then when it gets the data from the location of `Order`.

## Implementation

For implementing this we will invert the relationship between the nodes and pointers. Meaning that we put the pointers into the `Order` nodes themselves. This is done via the `ListHook` generic struct.

## Further optimisation

Currently I will only optimize this partly further I can do this:

'To keep things simple and focused on the new topics, we're representing our links as full 64-bit pointers to the global heap in this lesson. However, intrusive lists can be combined with previous techniques for even more optimization, such as storing the players in an object pool and using index-based links rather than pointers.'

## Sources

https://www.studyplan.dev/dsa/intrusive-linked-lists

    