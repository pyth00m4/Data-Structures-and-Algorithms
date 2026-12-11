/*
 * ordered_array.hpp
 * Definition of the ordered_array class. You can either create a separate
 * ordered_array.cpp and put the method definitions there, or replace the
 * method declarations below with definitions.
 */
#include <vector>

class ordered_array {
  public:
    /* constructor
       Construct a new ordered_array with the given capacity (maximum size).
       The size of a new ordered_array should be 0.
    */
    ordered_array(int cap);

    /* size()
       Returns the size (number of elements in the array).
    */
    int size();

    /* capacity()
       Returns the maximum size of the array.
    */
    int capacity();

    /* insert(e)
       Insert e into the array. Note that it is OK to insert duplicates; if n
       copies of a value are inserted into the array then n copies should appear
       in the array.

       If size() == capacity() then this does nothing.

       If e == -2147483648 then this does nothing (i.e., -2147483648 is not a
       valid value to insert).
       
       Time complexity: O(n). Worst case scenario, it scans through up to
       n elements to find the correct sorted position, then shifts up to n
       elements to make room for the new value.
    */

    void insert(int elem);

    /* remove(e)
       Remove e from the array, if it exists. (If it does not exist, the
       array should be unchanged.) If multiple copies of e are present, only
       one should be removed.

       If e = -2147483648 then this does nothing.

       Time complexity: O(n). Worst case scenario it can search through
       all n elements and then shift elements after the removed value.
    */
    void remove(int elem);

    /* exists(e)
       Returns true if e is present at least once in the array.

       If e == -2147483648 then this returns false.

       Time complexity: O(n). Worst case scenario is it can check every
       element in the array before determining the value is't there 
    */
    bool exists(int elem);

    /* at(i)
       Returns a *reference* to the element at index i. If i < 0 or i >= size(),
       then the function should throw a std::out_of_range exception (this is the
       same exception that std::vector::at would throw in this situation).

       Note that at() should *never* return -2147483648.
    */
       

    int& at(int i);

    /* from_vector(v)
       Static method that creates and returns a new ordered_array containing
       all the elements of v.
    */
    static ordered_array from_vector(std::vector<int> v);

  private:
    int capacity_;
    std::vector<int> data;
};