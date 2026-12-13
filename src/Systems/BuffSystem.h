#ifndef BUFFSYSTEM_H
#define BUFFSYSTEM_H

#include "../ECS/ECS.h"
#include "../Components/BuffComponent.h"
#include "../Components/AttributesComponent.h"
#include "../Components/EquipmentComponent.h"
#include "../Inventory/InventoryRules.h"
#include "../Inventory/ItemDatabase.h"
#include <vector>

// Counts timed buffs down and rebuilds bonus from equipment + buffs every frame.
// Rebuilding every frame (not only when a buff ends) also repairs a rebuild done by
// Equip/Unequip, which knows nothing about buffs - one frame later the buffs are back.
class BuffSystem
{
public:
	BuffSystem() = default;

	void Update(Registry& registry, double deltaTime, const ItemDatabase& items) {
		for (auto rawEntity : registry.Raw().view<BuffComponent, AttributesComponent, EquipmentComponent>()) {
			Entity entity(rawEntity, &registry);
			auto& buffComponent = entity.GetComponent<BuffComponent>();
			auto& attributes = entity.GetComponent<AttributesComponent>();
			const auto& equipment = entity.GetComponent<EquipmentComponent>();

			for (auto& buff : buffComponent.buffs) {
				buff.secondsLeft -= deltaTime;
			}

			//C++20: removes every buff whose time ran out
			std::erase_if(buffComponent.buffs, [](const ActiveBuff& buff) { return buff.secondsLeft <= 0.0; });

			InventoryRules::RebuildBonuses(attributes, equipment, items, &buffComponent);
		}
	}
};

#endif // !BUFFSYSTEM_H