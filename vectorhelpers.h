#ifndef VECTORHELPERS_H
#define VECTORHELPERS_H

#include <vector>
#include <stdexcept>

namespace VectorHelpers
{
    template<typename T>
    int getIndex(const std::vector<T>& target, const T& value, bool errorOnNonContain = true)
    {
        for (int i=0;i<target.size();i++)
        {
            if (value == target[i])
            {
                return i;
            }
        }

        if (errorOnNonContain)
        {
            throw std::invalid_argument("value does not exist");
        }

        return -1;
    }
};

#endif // VECTORHELPERS_H
