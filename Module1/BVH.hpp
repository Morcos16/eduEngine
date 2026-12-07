#pragma once

#include <glm/glm.hpp>
#include <entt/entt.hpp>

#include <vector>
#include <utility>

struct BVHNode
{
	glm::vec3 min{ 0, 0, 0 };
	glm::vec3 max{ 1, 1, 1 };

	entt::entity entityID = entt::null;

	int left = -1;
	int right = -1;
};

class BVH
{
private:
	std::vector<BVHNode> nodes;
	int rootIndex = -1;

	int CreateParent(int leftIndex, int rightIndex);

	int BuildRecursive(std::vector<int> nodeIndices);

	void QueryRecursive(int queryIndex, int currentIndex, std::vector<int>& results);

	bool OverlapTest(const BVHNode& nodeA, const BVHNode& nodeB);

public:
	void Build(entt::registry& registry);

	std::vector<std::pair<entt::entity, entt::entity>> FindCollisionPair();

	const std::vector<BVHNode>& GetNodes() const;
};