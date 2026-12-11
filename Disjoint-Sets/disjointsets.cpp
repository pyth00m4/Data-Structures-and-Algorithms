
#pragma once
/* 
 * disjoint_set.hpp
 */
#include <cassert>
#include <vector>

/* not_implemented
   Thrown by functions/methods you haven't written yet, this exception signals
   to the test runner to skip any tests involving the relevant functions/
   methods. When you write a function/method, delete the 

     throw not_implemented{};

   from it.
*/
struct not_implemented { };

class disjoint_set {
    struct node {
        int index;     // Set index
        node* parent;  // Parent set (-1 for roots)
        int rank = 0;
    };

  public:
    /* djsoint_set(n)
       Constructs a disjoint_set object with (initially) n disjoint sets.
    */
    disjoint_set(int elem_count)
    {
        assert(elem_count > 0);

        total_elems = elem_count;
        forest = new node*[total_elems]{};

        try
        {
            for(int i = 0; i < total_elems; i++)
                forest[i] = new node{i, nullptr, 0};
        }
        catch(...)
        {
            for(int i = 0; i < total_elems; i++)
                delete forest[i];

            delete[] forest;
            throw;
        }
    }

    /* ~disjoint_set()
       Destructor.
    */
    ~disjoint_set()
    {
        if(forest != nullptr)
        {
            for(int i = 0; i < total_elems; i++)
                delete forest[i];

            delete[] forest;
        }
    }

    /* disjoint_set d = c;
       Copy constructor.

       NOTE: The copy constructor must make an *exact* copy of the original
       disjoint_set! Since copying is O(n), we could take the opportunity
       to (e.g.) path-compress all nodes, reset the ranks, etc., but you
       shouldn't do any of this. The copy should have exactly the same
       forest structure as the original, just with its own new collection
       of nodes.
    */
    disjoint_set(const disjoint_set& original)
    {
        total_elems = original.total_elems;
        forest = new node*[total_elems]{};

        try
        {
            for(int i = 0; i < total_elems; i++)
            {
                forest[i] = new node{
                    original.forest[i]->index,
                    nullptr,
                    original.forest[i]->rank
                };
            }

            for(int i = 0; i < total_elems; i++)
            {
                if(original.forest[i]->parent != nullptr)
                {
                    int parent_index = original.forest[i]->parent->index;
                    forest[i]->parent = forest[parent_index];
                }
            }
        }
        catch(...)
        {
            for(int i = 0; i < total_elems; i++)
                delete forest[i];

            delete[] forest;
            throw;
        }
    }

    /* d = c;
       Copy-assignment operator.

       NOTE: The same requirement (exact-copy) stated above also applies here.
    */
    disjoint_set& operator= (const disjoint_set& original)
    {
        if(this == &original)
            return *this;

        node** new_forest = new node*[original.total_elems]{};

        try
        {
            for(int i = 0; i < original.total_elems; i++)
            {
                new_forest[i] = new node{
                    original.forest[i]->index,
                    nullptr,
                    original.forest[i]->rank
                };
            }

            for(int i = 0; i < original.total_elems; i++)
            {
                if(original.forest[i]->parent != nullptr)
                {
                    int parent_index = original.forest[i]->parent->index;
                    new_forest[i]->parent = new_forest[parent_index];
                }
            }
        }
        catch(...)
        {
            for(int i = 0; i < original.total_elems; i++)
                delete new_forest[i];

            delete[] new_forest;
            throw;
        }

        if(forest != nullptr)
        {
            for(int i = 0; i < total_elems; i++)
                delete forest[i];

            delete[] forest;
        }

        forest = new_forest;
        total_elems = original.total_elems;

        return *this;
    }

    /* elem_count()
       Returns the total number of elements, as set in the constructor. This
       does not change over the lifetime of the `disjoint_set`.

       Must run in O(1) time.
    */
    int elem_count() const
    {
        return total_elems;
    }

    /* set_count() 
       Returns the number of disjoint sets that *currently* exist. Initially,
       this will be the same as `size()`, but it shrinks each time sets are
       merged (eventually to a minimum of 1, if all sets are merged together). This
       is essentially the number of nodes whose `parent == -1`.

       Note that the return value from this can never be less than 1 (when all
       sets have been merged together) or greater than the original `elem_count`
       (if no sets have been merged).

       Must run in O(N) time where N = `elem_count()`, but there is an 
       optimization which can make this run in O(1) time...
    */
    int set_count() const
    {
        int count = 0;

        for(int i = 0; i < total_elems; i++)
        {
            if(forest[i]->parent == nullptr)
                count++;
        }

        return count;
    }

    /* singleton()
       Returns true if all elements are in the same set (i.e., if 
       `set_count() == 1`).
    */
    bool singleton() const
    {
        return set_count() == 1;
    }

    /* rep(n)  
       Returns the "representative" for set n. n must be ≥ 0 and < `elem_count()`.

       This should perform path compression.

       Must run in O(N) time where N is the depth of set n within its tree.
       (The amortized runtime will be O(α(N)) which is essentially O(1).)
    */
    int rep(int n)
    {
        assert(n >= 0 and n < elem_count());

        if(forest[n]->parent == nullptr)
            return n;

        forest[n]->parent = forest[rep(forest[n]->parent->index)];

        return forest[n]->parent->index;
    }

    /* rep(n) const
       The const version of `rep(n)` still returns the representative for n, but
       does NOT do path compression (because, being const, it's not allowed
       to modify the data members).
    */
    int rep(int n) const
    {
        assert(n >= 0 and n < elem_count());

        while(forest[n]->parent != nullptr)
            n = forest[n]->parent->index;

        return n;
    }

    /* in_same_set(a,b)
       Returns true if a and b are in the same set. Note that a and b are 
       not necessarily the roots of their sets!

       Must run in O(M + N) time, where M and N are the sizes of the sets 
       containing a and b, respectively.
    */
    bool in_same_set(int a, int b)
    {
        assert(a >= 0 and a < elem_count());
        assert(b >= 0 and b < elem_count());

        return rep(a) == rep(b);
    }

    /* merge(a,b)
       Merge sets a and b (both must be ≥ 0 and < `size()`). If `a` and `b`
       are already in the same set this should do nothing (but may perform
       path compression).

       This should perform the merge-by-rank optimization.

       Returns true if two sets were merged, and false if not (i.e., if a and
       b were already in the same set).

       Must run in O(M + N) time, where M is the size of a's set and N is the 
       size of b's set. (The amortized runtime will be O(α(N)) which is 
       essentially O(1).)
    */
    bool merge(int a, int b)
    {
        assert(a >= 0 and a < elem_count());
        assert(b >= 0 and b < elem_count());

        int root_a = rep(a);
        int root_b = rep(b);

        if(root_a == root_b)
            return false;

        node* first = forest[root_a];
        node* second = forest[root_b];

        if(first->rank < second->rank)
            first->parent = second;
        else if(first->rank > second->rank)
            second->parent = first;
        else
        {
            second->parent = first;
            first->rank++;
        }

        return true;
    }

    /* elements(n)
       Returns the vector of elements that are in the same set as n. Note that
       n is not necessarily the root of its set!

       Must run in O(N²) time (where N == elem_count()).
    */
    std::vector<int> elements(int n)
    {
        assert(n >= 0 and n < elem_count());

        std::vector<int> result;
        int representative = rep(n);

        for(int i = 0; i < total_elems; i++)
        {
            if(rep(i) == representative)
                result.push_back(i);
        }

        return result;
    }

  private:
    // Array of nodes; initialize in your constructor
    node** forest = nullptr;

    // Total number of elements. This should be set in your constructor and then
    // never changed after that.
    int total_elems = -1;

    // This class is defined in the test file; it's a friend so that it can
    // access the private members of `disjoint_set` for easier testing.
    friend class disjoint_set_tester;
};
