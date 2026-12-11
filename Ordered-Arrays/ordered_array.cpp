#include "ordered_array.hpp"   // always needed — brings in your class declaration
#include <stdexcept>           // needed for std::out_of_range (used in at())

/* constructor        
     Construct a new ordered_array with the given capacity (maximum size).
   The size of a new ordered_array should be 0.                                                 
*/
ordered_array::ordered_array(int capacity)
{
    capacity_ = capacity;
    data.reserve(capacity_);
}

int ordered_array::size()
{
    return data.size();
}

int ordered_array::capacity()
{
    return capacity_;
}

void ordered_array::insert(int value)
{
    if (value == -2147483648)
    {
        return;
    }

    if (data.size() == capacity_)
    {
        return;
    }

    // find where value belongs
    int i = 0;

    while (i < data.size() && data[i] < value)
    {
        i++;
    }

    data.insert(data.begin() + i, value);
}

void ordered_array::remove(int value)
{
    if (value == -2147483648)
    {
        return;
    }
    for (int i = 0; i < data.size(); i++)
    {
        if (data[i] == value)
        {
            data.erase(data.begin() + i);
            return;
        }
    }
}

bool ordered_array::exists(int value)
{
    if (value == -2147483648)
    {
        return false;
    }
    for (int i = 0; i < data.size(); i++)
    {
        if (data[i] == value)
            return true;
    }

    return false;
}

int& ordered_array::at(int i)
{
    if (i < 0 || i >= data.size())
        throw std::out_of_range("Index out of range");

    return data.at(i);
}

ordered_array ordered_array::from_vector(std::vector<int> v)
{
    ordered_array result(v.size());     // 1. make an empty one, big enough
for (int i = 0; i < v.size(); i++)  // 2. fill it, one value at a time
    result.insert(v[i]);
return result;                       // 3. hand it back
}