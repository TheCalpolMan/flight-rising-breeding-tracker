#include "dummypossibility.h"

#include <list>
#include <cmath>
#include <stdexcept>

namespace Dummy {

    unsigned long long DummyPossibility::getCombinedLineage(int generations) const
    {
        unsigned long long combined = 0b0;

        for (int i = 0; i < generations; i++)
        {
            combined = combined | lineage[i];
        }

        return combined;
    }

    DummyPossibility::DummyPossibility(std::shared_ptr<Dragon> base) :
        name(base->name)
    {
        setLineage(base);
        calculateInbred();
    }

    DummyPossibility::DummyPossibility(const DummyPossibility& parent1, const DummyPossibility& parent2)
    {
        for (int i = 1; i < 5; i++)
        {
            lineage[i] = parent1.lineage[i - 1] | parent2.lineage[i - 1];
        }

        calculateInbred(parent1, parent2);
    }

    void DummyPossibility::setLineage(std::shared_ptr<Dragon> base)
    {
        if (base->id < 0)
        {
            throw std::invalid_argument("Base dragon has an unititialised ID");
        }

        if (base->id > 64)
        {
            throw std::runtime_error("Run out of unique dragon IDs, please restart session!");
        }

        lineage[0] = 1 << base->id;

        std::list<std::pair<int, std::shared_ptr<Dragon>>> relations = decltype(relations)();
        relations.emplace_back(-1, base);

        while (!relations.empty())
        {
            auto currentRelation = relations.front();
            relations.pop_front();

            int generation = currentRelation.first + 1;

            lineage[generation] = lineage[generation] | (1 << currentRelation.second->id);

            for (const auto& secondOrderRelation : currentRelation.second->lineage)
            {
                if (secondOrderRelation.second.expired())
                {
                    continue;
                }

                int secondOrderGeneration = generation + secondOrderRelation.first;

                if (secondOrderGeneration > 5)
                {
                    continue;
                }

                relations.emplace_back(secondOrderGeneration, secondOrderRelation.second);
            }
        }
    }

    void DummyPossibility::calculateInbred()
    {
        unsigned long long combinedOr = 0b0;
        unsigned long long combinedAdd = 0b0;

        for (int i = 0; i < 5; i++)
        {
            combinedOr = combinedOr | lineage[i];
            combinedAdd = combinedAdd + lineage[i];
        }

        inbred = inbred || (combinedOr != combinedAdd);
    }

    void DummyPossibility::calculateInbred(const DummyPossibility &parent1, const DummyPossibility &parent2)
    {
        inbred = parent1.inbred || parent2.inbred;

        if (!inbred)
        {
            inbred = (parent1.getCombinedLineage() & parent2.getCombinedLineage()) != 0;
        }

        // potentially redundant because of the other two checks
        if (!inbred)
        {
            calculateInbred();
        }
    }


}
