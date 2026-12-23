#include "binarytreedummynode.h"

#include <list>

namespace Dummy{

    BinaryTreeDummyNode::BinaryTreeDummyNode(std::shared_ptr<BinaryTreeNode> rootNode, const std::vector<std::shared_ptr<DummyPossibility>>& possibleParents) :
        BinaryTreeDummyNode(rootNode)
    {
        if (isLeaf())
        {
            return;
        }

        std::list<std::shared_ptr<BinaryTreeDummyNode>> nodesToCheck = decltype(nodesToCheck)();
        nodesToCheck.push_front(castRight());
        nodesToCheck.push_front(castLeft());

        int dragonIndex = 0;

        while(!nodesToCheck.empty())
        {
            auto currentNode = nodesToCheck.front();
            nodesToCheck.pop_front();

            if (currentNode->isLeaf())
            {
                currentNode->possibility = possibleParents.at(dragonIndex);
                dragonIndex++;
            }

            if (currentNode->leftChild != nullptr)
            {
                nodesToCheck.push_front(currentNode->castRight());
            }

            if (currentNode->rightChild != nullptr)
            {
                nodesToCheck.push_front(currentNode->castLeft());
            }
        }
    }

    std::shared_ptr<BinaryTreeDummyNode> BinaryTreeDummyNode::castLeft() const
    {
        return std::static_pointer_cast<BinaryTreeDummyNode>(leftChild);
    }

    std::shared_ptr<BinaryTreeDummyNode> BinaryTreeDummyNode::castRight() const
    {
        return std::static_pointer_cast<BinaryTreeDummyNode>(rightChild);
    }

    void BinaryTreeDummyNode::propogate()
    {
        if (propogated)
        {
            return;
        }

        if (isLeaf())
        {
            propogated = true;
            return;
        }

        castLeft()->propogate();
        castRight()->propogate();

        possibility = std::make_shared<DummyPossibility>(*castLeft()->possibility, *castRight()->possibility);
        propogated = true;
    }

    BinaryTreeDummyNode::BinaryTreeDummyNode(std::shared_ptr<BinaryTreeNode> baseNode) :
        basedOn(baseNode)
    {
        if (baseNode->leftChild != nullptr)
        {
            leftChild = std::shared_ptr<BinaryTreeDummyNode>(new BinaryTreeDummyNode(baseNode->leftChild));
        }

        if (baseNode->rightChild != nullptr)
        {
            rightChild = std::shared_ptr<BinaryTreeDummyNode>(new BinaryTreeDummyNode(baseNode->rightChild));
        }
    }

}
