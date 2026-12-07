#include "BVH.hpp"
#include "Components.hpp"
#include "Systems.hpp"

void BVH::Build(entt::registry& registry)
{
	nodes.clear();
	rootIndex = -1;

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
	}

	if (nodes.size() == 1)
	{
		rootIndex = 0;
		return;
	}
	if (nodes.size() == 2)
	{
		BVHNode bvhParentNode;

		glm::vec3 min = glm::min(nodes[0].min, nodes[1].min);
		glm::vec3 max = glm::max(nodes[0].max, nodes[1].max);

		bvhParentNode.min = min;
		bvhParentNode.max = max;

		bvhParentNode.entityID = entt::null;
		bvhParentNode.left = 0;
		bvhParentNode.right = 1;

		nodes.push_back(bvhParentNode);
		rootIndex = 2;
	}


}

const std::vector<BVHNode>& BVH::GetNodes() const
{
	return nodes;
}