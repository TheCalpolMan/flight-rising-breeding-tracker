#ifndef BINARYTREEDUMMYNODE_H
#define BINARYTREEDUMMYNODE_H

#include "binarytreenode.h"

#include <memory>

#include "dummypossibility.h"

namespace Dummy{

    class BinaryTreeDummyNode : public BinaryTreeNode
    {
    public:
        BinaryTreeDummyNode(std::shared_ptr<BinaryTreeNode> rootNode, const std::vector<std::shared_ptr<DummyPossibility>>& possibleParents);

        BinaryTreeDummyNode() = default;

        std::shared_ptr<BinaryTreeDummyNode> castLeft() const;

        std::shared_ptr<BinaryTreeDummyNode> castRight() const;

        void propogate();

        const std::shared_ptr<BinaryTreeNode> basedOn = decltype(basedOn)();

        std::shared_ptr<DummyPossibility> possibility;
    private:
        BinaryTreeDummyNode(std::shared_ptr<BinaryTreeNode> baseNode);

        bool propogated = false;
    };

}

#endif // BINARYTREEDUMMYNODE_H
