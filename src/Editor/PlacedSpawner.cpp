#include "PlacedSpawner.h"
#include "../Game/LevelLoader.h"
#include "../Components/PlacedComponent.h"
#include "../Logger/Logger.h"
#include <filesystem>

bool PlacedSpawner::Spawn(const PlacedEntry& entry) {
	
	sol::optional<sol::table> list = lua["Level"]["placeables"];

	if (!list) {
		return false;
	}

	// find placeble entity with this id
	sol::optional<sol::table> found;
	for (const auto& [key, value] : *list) {
		sol::table row = value;
		if (row["id"].get_or(std::string("")) == entry.prefab) {
			found = row;
			break;
		}
	}

	if (!found) {
		Logger::Warn("Unknown prefab '" + entry.prefab + "' (placed id " + std::to_string(entry.id) + ")");
		return false;
	}

	sol::protected_function make = (*found)["make"];
	int difficulty = (*found)["difficulty"].get_or(1);
	//call lua function with parameters
	sol::protected_function_result result = make(entry.x, entry.y, difficulty);

	if (!result.valid()) {
		sol::error err = result;
		Logger::Err(entry.prefab + ": " + err.what());
		return false;
	}

	if (result.get_type() != sol::type::table) {
		Logger::Err(entry.prefab + ": make did not return a table");
		return false;
	}

	sol::table table = result;

	Entity entity = LevelLoader::CreateEntityFromTable(table, registry, tileMap, itemDatabase, lootDatabase);
	entity.AddComponent<PlacedComponent>(entry.id);
	return true;

}



void PlacedSpawner::Despawn(int placedId) {

	for (auto [handle, placed] : registry->Raw().view<PlacedComponent>().each()) {
		if (placed.placedId == placedId) {
			Entity(handle, registry.get()).Kill();
		}
	}
}



void PlacedSpawner::LoadPlaced() {
	//claer and reset eveyrhting after the restart
	editorState.placed.clear();
	editorState.undoStack.clear();
	editorState.redoStack.clear();
	editorState.nextPlacedId = 1;
	editorState.placeables.clear();
	editorState.placedFileName.clear();
	editorState.selectedPlaceId = 0;

	//pallet of enemeis to place
	sol::optional<sol::table> list = lua["Level"]["placeables"];

	if (list != sol::nullopt) {
		for (const auto& [key, value] : *list) {
			sol::table row = value;
			editorState.placeables.push_back({ 
				row["id"].get_or(std::string("")),
				row["label"].get_or(std::string("")) 
				});
		}
	}

	std::string fileName = lua["Level"]["placed_file"].get_or(std::string(""));
	if (fileName.empty()) {
		Logger::Warn("Level has no placed_file, editor placment off");
		return;
	}
	
	editorState.placedFileName = fileName;
	std::string path = "./assets/scripts/" + fileName;

	if (!std::filesystem::exists(path)) {
		Logger::Log("No placed entities yet: " + path);
		return;
	}

	sol::protected_function_result file = lua.safe_script_file(path, sol::script_pass_on_error);

	if (!file.valid()) {
		sol::error err = file;
		Logger::Err(path + ": " + err.what());
		return;
	}

	if (file.get_type() != sol::type::table) {
		Logger::Err(path + ": must return a table, e.g. return { { prefab = \"crate\", x = 0, y = 0 } }");
		return;
	}

	sol::table rows = file;

	for (const auto& [key, value] : rows) {
		sol::table row = value;
		PlacedEntry entry{
			editorState.nextPlacedId++,
			row["prefab"].get_or(std::string("")),
			row["x"].get_or(0.0),
			row["y"].get_or(0.0)
		};

		editorState.placed.push_back(entry);
		Spawn(entry);
	}

	Logger::Log("Placed Entites: " + std::to_string(editorState.placed.size()));
}