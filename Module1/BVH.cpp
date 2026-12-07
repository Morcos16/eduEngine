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

const std::vector<BVHNode>& BVH::GetNodes() const
{
	return nodes;
}