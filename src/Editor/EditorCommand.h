#ifndef EDITORCOMMAND_H
#define EDITORCOMMAND_H

#include "../TileMap/TileMap.h"
#include "PlacedEntry.h"
#include <cstdint>
#include <vector>
#include <functional>

struct EditorContext {
	TileMap& tileMap;
	std::vector<PlacedEntry>& placed;
	std::function<bool(const PlacedEntry&)> spawn;
	std::function<void(int)> despawn;
};

class EditorCommand {
	public:
		virtual ~EditorCommand() = default;

		virtual void Undo(EditorContext& context) = 0;
		virtual void Redo(EditorContext& context) = 0;
};


struct TileChange {
	int layer;
	int col;
	int row;
	int oldTileId;
	int newTileId;
};

//Paint Commands

class PaintCommand : public EditorCommand {
	public:
		std::vector<TileChange> changes;

		void Add(int layer, int col, int row, int oldTileId, int newTileId) {
			changes.push_back({ layer, col , row, oldTileId, newTileId });
		}

		void Undo(EditorContext& context) override {
			for (auto it = changes.rbegin(); it != changes.rend(); ++it) {
				context.tileMap.SetTile(it->layer, it->col, it->row, it->oldTileId);
			}
		}

		void Redo(EditorContext& context) override {
			for (const auto& change : changes) {
				context.tileMap.SetTile(change.layer, change.col, change.row, change.newTileId);
			}
		}
};

//Resize Commands
class ResizeCommand : public EditorCommand {
	public:
		int oldCols = 0;
		int oldRows = 0;
		std::vector<std::vector<std::int16_t>> oldLayers;
		int newCols = 0;
		int newRows = 0;
		int fillId = 0;

		void Redo(EditorContext& context) override {
			context.tileMap.Resize(newCols, newRows, fillId);
		}

		void Undo(EditorContext& context) override {
			context.tileMap.Resize(oldCols, oldRows, fillId);
			context.tileMap.RestoreLayerTiles(oldLayers);
		}

};

//Place commands for entites
class PlaceCommand : public EditorCommand {
	public:
		PlacedEntry entry;

		//remove entry with its id
		void Undo(EditorContext& context) override {
			for (auto it = context.placed.begin(); it != context.placed.end(); ++it) {
				if (it->id == entry.id) {
					context.placed.erase(it);
					break;
				}
			}
			context.despawn(entry.id);
		}

		void Redo(EditorContext& context) override {
			context.placed.push_back(entry);
			context.spawn(entry);
		}
};


#endif // !EDITORCOMMAND_H
