#ifndef MINIMUMDUMMIESCALCULATOR_H
#define MINIMUMDUMMIESCALCULATOR_H

#include "dummypossibility.h"

namespace Dummy {

    class MinimumDummiesCalculator
    {
    public:
        MinimumDummiesCalculator(int maxTreeSize, const std::vector<std::shared_ptr<DummyPossibility>>& possiblities);

        MinimumDummiesCalculator(int maxTreeSize, const std::shared_ptr<Dragon>& target, const std::vector<std::shared_ptr<Dragon>>& others);

        int getMinDummies();
    private:
        int maxTreeSize;

        const std::vector<std::shared_ptr<DummyPossibility>> possiblities;

        static int factorial(int n);

        static int nCr(int n, int r);

        static int nPr(int n, int r);

        static bool incrementPermutationSpacing(std::vector<int>& spacing, int itemCount);

        static void incrementPermutationSpacingUpwards(std::vector<int>& spacing, int itemCount, int startIndex);

        static std::vector<std::shared_ptr<DummyPossibility>> possibilitiesFromLineage(const std::shared_ptr<Dragon> &target, const std::vector<std::shared_ptr<Dragon> > &others);

        std::vector<std::shared_ptr<DummyPossibility>> getSeededCombinationPermutation(std::vector<unsigned int> combination, int seed) const;
    };

}
#endif // MINIMUMDUMMIESMinimumDummiesCalculator_H
