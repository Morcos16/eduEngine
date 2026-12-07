#include "BVH.hpp"
#include "Components.hpp"
#include "Systems.hpp"
#include <algorithm>

void BVH::Build(entt::registry& registry)
{
	nodes.clear();
	rootIndex = -1;

	std::vector<int> nodeIndices;

	auto view = registry.view<
		AABBColliderComponent,
		TransformComponent
		>();

	for (auto entity : view)
	{
		auto& aabbCol = view.get<AABBColliderComponent>(entity);
		auto& aabbTransform = view.get<TransformComponent>(entity);
		
		BVHNode bvhNode;
		bvhNode.min = aabbCol.min + aabbTransform.position;
		bvhNode.max = aabbCol.max + aabbTransform.position;

		bvhNode.entityID = entity;
		bvhNode.left = -1;
		bvhNode.right = -1;

		nodes.push_back(bvhNode);

		int leafIndex = nodes.size() - 1;
		nodeIndices.push_back(leafIndex);
	}

	rootIndex = BuildRecursive(nodeIndices);

}

int BVH::CreateParent(int leftIndex, int rightIndex)
{
	BVHNode bvhParentNode;

	glm::vec3 min = glm::min(nodes[leftIndex].min, nodes[rightIndex].min);
	glm::vec3 max = glm::max(nodes[leftIndex].max, nodes[rightIndex].max);

	bvhParentNode.min = min;
	bvhParentNode.max = max;

	bvhParentNode.entityID = entt::null;
	bvhParentNode.left = leftIndex;
	bvhParentNode.right = rightIndex;

	nodes.push_back(bvhParentNode);

	return nodes.size() -1;
}

int BVH::BuildRecursive(std::vector<int> nodeIndices)
{
	if (nodeIndices.size() <= 0)
		return -1;

	else if (nodeIndices.size() == 1)
		return nodeIndices[0];

	std::sort(nodeIndices.begin(), nodeIndices.end(),
		[this](int a, int b)
		{
			float centerA = (nodes[a].min.x + nodes[a].max.x) / 2;
			float centerB = (nodes[b].min.x + nodes[b].max.x) / 2;
			return centerA < centerB;
		}
		);

	int midPoint = nodeIndices.size()/2;
	std::vector<int> leftIndices;
	std::vector<int> rightIndices;

	for (int i = 0; i < nodeIndices.size(); i++)
	{
		if (i < midPoint)
			leftIndices.push_back(nodeIndices[i]);
		else
			rightIndices.push_back(nodeIndices[i]);
	}

	int leftIndex = BuildRecursive(leftIndices);
	int rightIndex = BuildRecursive(rightIndices);

	int returnVal = CreateParent(leftIndex, rightIndex);

	return returnVal;
}

bool BVH::OverlapTest(const BVHNode& nodeA, const BVHNode& nodeB)
{
	bool xCol = false;
	bool yCol = false;
	bool zCol = false;

	if (nodeA.min.x < nodeB.max.x && nodeA.max.x > nodeB.min.x)
		xCol = true;

	if (nodeA.min.y < nodeB.max.y && nodeA.max.y > nodeB.min.y)
		yCol = true;

	if (nodeA.min.z < nodeB.max.z && nodeA.max.z > nodeB.min.z)
		zCol = true;

	if (xCol && yCol && zCol)
		return true;
	else
		return false;
}

void BVH::QueryRecursive(int queryIndex, int currentIndex, std::vector<int>& results)
{
	if (currentIndex == -1)
		return;

	else if (currentIndex == queryIndex)
		return;

	else if (!OverlapTest(nodes[queryIndex], nodes[currentIndex]))
		return;

	else if (nodes[currentIndex].left == -1 && nodes[currentIndex].right == -1)
	{
		results.push_back(currentIndex);
		return;
	}

	QueryRecursive(queryIndex, nodes[currentIndex].left, results);
	QueryRecursive(queryIndex, nodes[currentIndex].right, results);
}

std::vector<std::pair<entt::entity, entt::entity>> BVH::FindCollisionPair()
{
	std::vector<std::pair<entt::entity, entt::entity>> collisionPairs;

	if (rootIndex == -1)
		return collisionPairs;

	for (int i = 0; i < nodes.size(); i++)
	{
		if (nodes[i].left == -1 && nodes[i].right == -1)
		{
			std::vector<int> results;
			QueryRecursive(i, rootIndex, results);

			for (int resultIndex = 0; resultIndex < results.size(); resultIndex++)
			{
				auto first = nodes[i].entityID;
				auto second = nodes[results[resultIndex]].entityID;

				if (i < results[resultIndex])
					collisionPairs.emplace_back(first, second);
			}
		}
		else 
			continue;
	}

	return collisionPairs;
}

const std::vector<BVHNode>& BVH::GetNodes() const
{
	return nodes;
}