#ifndef EDITORCOMMAND_H
#define EDITORCOMMAND_H

#include "../TileMap/TileMap.h"
#include <cstdint>
#include <vector>

class EditorCommand {
	public:
		virtual ~EditorCommand() = default;

		virtual void Undo(TileMap& tileMap) = 0;
		virtual void Redo(TileMap& tileMap) = 0;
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

		void Undo(TileMap& tileMap) override {
			for (auto it = changes.rbegin(); it != changes.rend(); ++it) {
				tileMap.SetTile(it->layer, it->col, it->row, it->oldTileId);
			}
		}

		void Redo(TileMap& tileMap) override {
			for (const auto& change : changes) {
				tileMap.SetTile(change.layer, change.col, change.row, change.newTileId);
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

		void Redo(TileMap& tileMap) override {
			tileMap.Resize(newCols, newRows, fillId);
		}

		void Undo(TileMap& tileMap) override {
			tileMap.Resize(oldCols, oldRows, fillId);
			tileMap.RestoreLayerTiles(oldLayers);
		}

};


#endif // !EDITORCOMMAND_H
