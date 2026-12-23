#ifndef DUMMYPOSSIBILITY_H
#define DUMMYPOSSIBILITY_H

#include <string>
#include <vector>
#include <functional>
#include <unordered_map>

#include "dragon.h"

namespace Dummy {

    class DummyPossibility
    {
    public:
        bool inbred = false;

        unsigned long long lineage[5] = { 0b0 };

        std::string name = "";

        DummyPossibility() = default;

        DummyPossibility(std::shared_ptr<Dragon> base);

        DummyPossibility(const DummyPossibility& parent1, const DummyPossibility& parent2);

        void setLineage(std::shared_ptr<Dragon> base);

        unsigned long long getCombinedLineage(int generations = 5) const;
    private:
        void calculateInbred();

        void calculateInbred(const DummyPossibility& parent1, const DummyPossibility& parent2);
    };

}

#endif // DUMMYPOSSIBILITY_H
