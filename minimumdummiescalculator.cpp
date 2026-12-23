#include "minimumdummiescalculator.h"

#include "binarytreegenerator.h"
#include "binarytreedummynode.h"
#include "vectorhelpers.h"

namespace Dummy {

    MinimumDummiesCalculator::MinimumDummiesCalculator(int maxTreeSize, const std::vector<std::shared_ptr<DummyPossibility>>& possiblities) :
        maxTreeSize(maxTreeSize),
        possiblities(possiblities)
    {

    }

    MinimumDummiesCalculator::MinimumDummiesCalculator(int maxTreeSize, const std::shared_ptr<Dragon> &target, const std::vector<std::shared_ptr<Dragon> > &others) :
        maxTreeSize(maxTreeSize),
        possiblities(possibilitiesFromLineage(target, others))
    {

    }

    int MinimumDummiesCalculator::getMinDummies()
    {
        auto& treeGenerator = BinaryTreeGenerator::getInstance();
        std::vector<std::vector<std::shared_ptr<DummyPossibility>>> permutations = decltype(permutations)();

        std::vector<unsigned int> combination = decltype(combination)();

        for (int i = 0; i < possiblities.size(); i++)
        {
            combination.push_back(i < possiblities.size() ? i : 0);
        }

        int permutationCount = factorial(possiblities.size());

        for (int permutationSeed = 0; permutationSeed < permutationCount; permutationSeed++)
        {
            permutations.push_back(getSeededCombinationPermutation(combination, permutationSeed));
        }

        for (int dragonCount = possiblities.size(); dragonCount < maxTreeSize; dragonCount++)
        {
            for (const auto& permutation : permutations)
            {
                std::vector<int> positions = decltype(positions)();

                for (int i = 0; i < dragonCount; i++)
                {
                    if (i < possiblities.size())
                    {
                        positions.push_back(i);
                        continue;
                    }

                    positions.push_back(-1);
                }

                for (bool done = false; !done; done = incrementPermutationSpacing(positions, possiblities.size()))
                {
                    std::vector<std::shared_ptr<DummyPossibility>> paddedPermutation = decltype(paddedPermutation)();

                    for (int index : positions)
                    {
                        if (index == -1)
                        {
                            paddedPermutation.push_back(std::make_shared<DummyPossibility>());
                            continue;
                        }

                        paddedPermutation.push_back(permutation.at(index));
                    }

                    for (const auto& binaryTree : treeGenerator.getCombinations(dragonCount))
                    {
                        auto treeRoot = std::make_shared<BinaryTreeDummyNode>(binaryTree, paddedPermutation);

                        treeRoot->propogate();

                        if (!treeRoot->possibility->inbred)
                        {
                            return dragonCount;
                        }
                    }
                }
            }
        }

        return 0;
    }

    int MinimumDummiesCalculator::factorial(int n)
    {
        int value = 1;

        for (int i = 2; i <= n; i++)
        {
            value *= i;
        }

        return value;
    }

    int MinimumDummiesCalculator::nCr(int n, int r)
    {
        return factorial(n) / factorial(n - r) / factorial(r);
    }

    int MinimumDummiesCalculator::nPr(int n, int r)
    {
        return factorial(n) / factorial(n - r);
    }

    bool MinimumDummiesCalculator::incrementPermutationSpacing(std::vector<int>& spacing, int itemCount)
    {
        bool seenNegativeOne = false;

        for (int i = spacing.size() - 1; i > -1; i--)
        {
            if (spacing.at(i) == -1)
            {
                seenNegativeOne = true;
                continue;
            }

            if (!seenNegativeOne && spacing.at(i) == 0)
            {
                return true;
            }

            if (spacing.at(i) == (i - (spacing.size() - itemCount)))
            {
                continue;
            }

            if (seenNegativeOne && spacing.at(i) != -1)
            {
                incrementPermutationSpacingUpwards(spacing, itemCount, i);
                return false;
            }
        }

        return true;
    }

    void MinimumDummiesCalculator::incrementPermutationSpacingUpwards(std::vector<int>& spacing, int itemCount, int startIndex)
    {
        int integer = spacing.at(startIndex);
        spacing.at(startIndex) = -1;

        for (int i = startIndex + 1; i < spacing.size(); i++)
        {
            if (integer >= itemCount)
            {
                spacing.at(i) = -1;

                continue;
            }

            spacing.at(i) = integer;
            integer++;
        }
    }

    std::vector<std::shared_ptr<DummyPossibility>> MinimumDummiesCalculator::possibilitiesFromLineage(const std::shared_ptr<Dragon>& target, const std::vector<std::shared_ptr<Dragon>>& others)
    {
        std::vector<std::shared_ptr<DummyPossibility>> possibilities = decltype(possibilities)();
        possibilities.push_back(std::make_shared<DummyPossibility>());

        int lineageIndex = 0;

        for (const auto& lineagePair : target->lineage)
        {
            if (lineagePair.second.expired())
            {
                continue;
            }

            if (VectorHelpers::getIndex(others, lineagePair.second.lock(), false) == -1)
            {
                continue;
            }

            possibilities.front()->lineage[lineagePair.first] += 1 << lineageIndex;
            lineageIndex++;
        }

        return possibilities;
    }

    std::vector<std::shared_ptr<DummyPossibility>> MinimumDummiesCalculator::getSeededCombinationPermutation(std::vector<unsigned int> combination, int seed) const
    {
        std::vector<std::shared_ptr<DummyPossibility>> permutation = decltype(permutation)();

        while (combination.size() > 0)
        {
            int index = seed % combination.size();
            seed = seed / combination.size();

            permutation.push_back(possiblities.at(combination.at(index)));
            combination.erase(combination.cbegin() + index);
        }

        return permutation;
    }

}
