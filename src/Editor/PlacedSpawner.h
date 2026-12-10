#ifndef PLACEDSPAWNER_H
#define PLACEDSPAWNER_H

#include "EditorState.h"
#include "../ECS/ECS.h"
#include "../TileMap/TileMap.h"
#include "../Inventory/ItemDatabase.h"
#include "../Loot/LootDatabase.h"
#include <sol/sol.hpp>
#include <memory>

// Spawns the entries of the placed list (editor placement) as live entities.
// The list in EditorState is the truth, entities are only its picture.
class PlacedSpawner {
	public:
		PlacedSpawner(sol::state& lua, const std::unique_ptr<Registry>& registry, TileMap& tileMap,
			const ItemDatabase& itemDatabase, const LootDatabase& lootDatabase, EditorState& editorState)
			: lua(lua), registry(registry), tileMap(tileMap),
			itemDatabase(itemDatabase), lootDatabase(lootDatabase), editorState(editorState) {
		}

		bool Spawn(const PlacedEntry& entry);
		void Despawn(int placedId);
		void LoadPlaced();

	private:
		sol::state& lua;
		const std::unique_ptr<Registry>& registry;
		TileMap& tileMap;
		const ItemDatabase& itemDatabase;
		const LootDatabase& lootDatabase;
		EditorState& editorState;
};

#endif