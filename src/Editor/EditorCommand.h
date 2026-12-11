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
		int offsetCol = 0;
		int offsetRow = 0;
		int fillId = 0;

		void Redo(EditorContext& context) override {
			context.tileMap.Resize(newCols, newRows, fillId, offsetCol, offsetRow);
			ShiftPlaced(context, offsetCol, offsetRow);
		}

		void Undo(EditorContext& context) override {
			context.tileMap.Resize(oldCols, oldRows, fillId);
			context.tileMap.RestoreLayerTiles(oldLayers);
			ShiftPlaced(context, -offsetCol, -offsetRow);	// - becuse move back
		}

	private:
		void ShiftPlaced(EditorContext& context, int cols, int rows) {
			if (cols == 0 && rows == 0) {
				return;
			}
			const double tileWorldSize = context.tileMap.TileWorldSize();
			const double shiftX = cols * tileWorldSize;
			const double shiftY = rows * tileWorldSize;

			for (auto& entry : context.placed) {
				entry.x += shiftX;
				entry.y += shiftY;
				context.despawn(entry.id);
				context.spawn(entry);
			}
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

//Delete palced eneites (not palced by the engine it self)
class DeleteCommand : public EditorCommand {
	public:
		PlacedEntry entry;

		int index = 0;		//where it was in the list , so undo puts it back in the same palce(entt)
		void Redo(EditorContext& context) override {
			context.placed.erase(context.placed.begin() + index);
			context.despawn(entry.id);
		}

		void Undo(EditorContext& context) override {
			context.placed.insert(context.placed.begin() + index, entry);
			context.spawn(entry);
		}
};

//Move command
class MoveCommand : public EditorCommand {
	public:
		int id;
		double fromX;
		double fromY;
		double toX;
		double toY;

		void Redo(EditorContext& context) override {
			MoveTo(context, toX, toY);
		}

		void Undo(EditorContext& context) override {
			MoveTo(context, fromX, fromY);
		}

	private:
		void MoveTo(EditorContext& context, double x, double y) {
			for (auto& entry : context.placed) {
				if (entry.id == id) {
					entry.x = x;
					entry.y = y;
					context.despawn(id);
					context.spawn(entry);
					return;
				}
			}

		}
};


#endif // !EDITORCOMMAND_H
