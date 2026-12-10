#ifndef EDITORSYSTEM_H
#define EDITORSYSTEM_H


#include "EditorState.h"
#include "EditorCommand.h"
#include "../TileMap/TileMap.h"
#include "../TileMap/MovementType.h"
#include <SDL.h>
#include <imgui/imgui.h>
#include <memory>
#include <algorithm>
#include <queue>
#include <utility>
#include <format>
#include <filesystem>

class EditorSystem {

	public:

		EditorSystem(EditorState& editorState) :
			editorState(editorState) {
		}

		void Update(double deltaTime, SDL_Rect& camera, EditorContext& context) {
			
			const Uint8* keys = SDL_GetKeyboardState(nullptr);
			const bool ctrl = keys[SDL_SCANCODE_LCTRL] || keys[SDL_SCANCODE_RCTRL];
			int speed = 800;

			ImGuiIO& io = ImGui::GetIO();
			const bool typing = io.WantCaptureKeyboard;

			if (keys[SDL_SCANCODE_LSHIFT]) {
				speed = 1600;
			}

			if (!ctrl && !typing) {
				if (keys[SDL_SCANCODE_W]) {
					camera.y -= static_cast<int>(speed * deltaTime);
				}

				if (keys[SDL_SCANCODE_A]) {
					camera.x -= static_cast<int>(speed * deltaTime);
				}

				if (keys[SDL_SCANCODE_S]) {
					camera.y += static_cast<int>(speed * deltaTime);
				}

				if (keys[SDL_SCANCODE_D]) {
					camera.x += static_cast<int>(speed * deltaTime);
				}
			}

			const int mapWidthPixels = static_cast<int>(context.tileMap.Cols() * context.tileMap.TileWorldSize());
			const int mapHeightPixels = static_cast<int>(context.tileMap.Rows() * context.tileMap.TileWorldSize());
			const int maxCameraX = std::max(0, mapWidthPixels - camera.w);
			const int maxCameraY = std::max(0, mapHeightPixels - camera.h);
			camera.x = std::clamp(camera.x, 0 , maxCameraX);
			camera.y = std::clamp(camera.y, 0 , maxCameraY);

			//Hovering mouse over the tile
			if (!io.WantCaptureMouse) {

				double worldX = io.MousePos.x + camera.x;
				double worldY = io.MousePos.y + camera.y;
				editorState.hoveredWorldX = worldX;
				editorState.hoveredWorldY = worldY;
				int col = context.tileMap.colAt(worldX);
				int row = context.tileMap.rowAt(worldY);

				if (context.tileMap.isInside(col, row)) {
					editorState.hoveredCol = col;
					editorState.hoveredRow = row;
				}
				else {
					editorState.hoveredCol = -1;
					editorState.hoveredRow = -1;
				}
			}
			else {
				editorState.hoveredCol = -1;
				editorState.hoveredRow = -1;
			}

			const Uint32 mouseButtons = SDL_GetMouseState(nullptr, nullptr);
			const bool leftDown = mouseButtons & SDL_BUTTON(SDL_BUTTON_LEFT);
			const bool clicked = leftDown && !wasLeftDown;
			const bool hovered = editorState.hoveredCol != -1;
			wasLeftDown = leftDown;


			const bool undoDown = !typing && ctrl && keys[SDL_SCANCODE_Z];
			const bool undoPressed = undoDown && !wasUndoDown;
			wasUndoDown = undoDown;

			const bool redoDown = !typing && ctrl && keys[SDL_SCANCODE_Y];
			const bool redoPressed = redoDown && !wasRedoDown;
			wasRedoDown = redoDown;

			const bool saveDown = ctrl && keys[SDL_SCANCODE_S];
			const bool savePressed = saveDown && !wasSaveDown;
			wasSaveDown = saveDown;


			if (undoPressed && !leftDown && !editorState.undoStack.empty()) {
				auto command = std::move(editorState.undoStack.back());
				editorState.undoStack.pop_back();
				command->Undo(context);
				editorState.redoStack.push_back(std::move(command));
			}

			if (redoPressed && !leftDown && !editorState.redoStack.empty()) {
				auto command = std::move(editorState.redoStack.back());
				editorState.redoStack.pop_back();
				command->Redo(context);
				editorState.undoStack.push_back(std::move(command));
			}
			
			if (context.tileMap.LayerCount() == 0) {
				editorState.message = "No map loaded";
				return;
			}

			if (!fieldsFilled) {
				auto result = std::format_to_n(editorState.saveFileName, sizeof(editorState.saveFileName) - 1, "{}", context.tileMap.FileName());
				*result.out = '\0';
				fieldsFilled = true;
				editorState.resizeCols = context.tileMap.Cols();
				editorState.resizeRows = context.tileMap.Rows();
			}

			if ((savePressed || editorState.saveRequested) && !leftDown) {
				SaveMap(context.tileMap);
			}
			editorState.saveRequested = false;

			if (editorState.resizeRequested && !leftDown) {
				ResizeMap(context);
			}
			editorState.resizeRequested = false;

			// keep the active layer valid after remove or after loading another map
			editorState.activeLayer = std::clamp(editorState.activeLayer, 0, context.tileMap.LayerCount() - 1);

			if (editorState.addLayerRequest && !leftDown) {
				AddLayer(context.tileMap, false);
			}
			editorState.addLayerRequest = false;

			if (editorState.addLayerBellowRequest && !leftDown) {
				AddLayer(context.tileMap, true);
			}
			editorState.addLayerBellowRequest = false;

			if (editorState.removeLayerRequest && !leftDown) {
				RemoveLayer(context.tileMap);
			}
			editorState.removeLayerRequest = false;

			if (editorState.flagRequest.requested && !leftDown) {
				ChangeLayerFlags(context.tileMap);
			}
			editorState.flagRequest.requested = false;

			switch (editorState.tool) {

				case EditorTool::Pick:
					if (clicked && hovered) {
						const int col = editorState.hoveredCol;
						const int row = editorState.hoveredRow;

						int picked = context.tileMap.tileAt(editorState.activeLayer, col, row);
						//go as long as tile that is not empty appares
						for (int layer = context.tileMap.LayerCount() - 1; layer >= 0 && picked == TileMap::emptyTile; --layer) {
							picked = context.tileMap.tileAt(layer, col, row);
						}

						if (picked != TileMap::emptyTile) {
							editorState.selectedTileId = picked;
						}
					}
					break;

				case EditorTool::Paint:
				case EditorTool::Erase:
					if (leftDown && hovered) {
						PaintCell(editorState.hoveredCol, editorState.hoveredRow, context.tileMap);
					}
					break;

				case EditorTool::Fill:
				case EditorTool::EraseFill:
					if (clicked && hovered) {
						FillFrom(editorState.hoveredCol, editorState.hoveredRow, context);
					}
					break;

				case EditorTool::Place:
					if (clicked && hovered) {
						PlaceAt(editorState.hoveredWorldX, editorState.hoveredWorldY, context);
					}
					break;
				
			}

			if (!leftDown) {
				lastPaintedCol = -1;
				lastPaintedRow = -1;
				if (currentStroke) {
					editorState.undoStack.push_back(std::move(currentStroke));
					editorState.redoStack.clear();
				}
			}

		}


	private:
		EditorState& editorState;
		bool wasLeftDown = false;
		bool wasUndoDown = false;
		bool wasRedoDown = false;
		bool wasSaveDown = false;
		bool fieldsFilled = false;
		int lastPaintedCol = -1;
		int lastPaintedRow = -1;

		static constexpr int directions = 4;
		static constexpr int dirX[directions] = {0, 1, 0, -1};
		static constexpr int dirY[directions] = {-1, 0, 1, 0};

		std::unique_ptr<PaintCommand> currentStroke;



		void PaintCell(int col, int row, TileMap& tileMap) {
			//No point of painting same tile twice, same cell as last frame
			if (col == lastPaintedCol && row == lastPaintedRow) {
				return;
			}

			const int newId = (editorState.tool == EditorTool::Erase) ? TileMap::emptyTile : editorState.selectedTileId;
			const int layer = editorState.activeLayer;
			lastPaintedCol = col;
			lastPaintedRow = row;

			//No point of painting tile that has the same texture as paint has
			if (tileMap.tileAt(layer, col, row) == newId) {
				return;
			}

			if (currentStroke == nullptr) {
				currentStroke = std::make_unique<PaintCommand>();
			}

			currentStroke->Add(layer, col, row, tileMap.tileAt(layer, col, row), newId);
			tileMap.SetTile(layer, col, row, newId);
		}



		void FillFrom(int col, int row, EditorContext& context){
			const int layer = editorState.activeLayer;
			const int target = context.tileMap.tileAt(layer, col, row);
			const int newId = (editorState.tool == EditorTool::Fill) ? editorState.selectedTileId : TileMap::emptyTile;

			if (target == newId) {
				return;				//lack of this if means endless loop
			}

			auto command = std::make_unique<PaintCommand>();
			std::queue<std::pair<int, int>> toVisit;		//cells that waits for expansion
			int count = 1;

			command->Add(layer, col, row, target, newId);
			context.tileMap.SetTile(layer, col, row, newId);
			toVisit.push({ col, row });
			

			while (!toVisit.empty()) {
				
				auto cell = toVisit.front();
				toVisit.pop();

				for (int i = 0; i < directions; ++i) {
					int nCol = cell.first + dirX[i];
					int nRow = cell.second + dirY[i];

					if (context.tileMap.isInside(nCol, nRow) && context.tileMap.tileAt(layer, nCol, nRow) == target) {
						if (count == editorState.fillLimit) {
							command->Undo(context);
							editorState.message = "Area too big more then fillLimit: "+ std::to_string(editorState.fillLimit) + ", nothing filled";
							return;
						}
						count++;
						command->Add(layer, nCol, nRow, target, newId);
						context.tileMap.SetTile(layer, nCol, nRow, newId);
						toVisit.push({ nCol, nRow });
					}
				}
			}
			editorState.message = "Filled: " + std::to_string(count) + " tiles";
			editorState.undoStack.push_back(std::move(command));
			editorState.redoStack.clear();
			return;
		}



		void SaveMap(TileMap& tileMap) {
			const std::string name = editorState.saveFileName;
			if (name.empty()) {
				editorState.message = "Enter file name";
				return;
			}

			const auto sourcePath = std::string(ASSETS_SOURCE_DIR) + "/tilemaps/" + name;
			const auto buildPath = "./assets/tilemaps/" + name;

			//Keep the previous version one file away. A new name has nothing to back up,
			//so a failed copy is fine; the error_code overload reports it instead of throwing

			std::error_code errorCode;
			std::filesystem::copy_file(sourcePath, sourcePath + ".bak", std::filesystem::copy_options::overwrite_existing, errorCode);

			if (!tileMap.Save(sourcePath)) {
				editorState.message = "Save failed: " + name;
				return;
			}

			//The build copy is what the running game reads, so update it too (no rebuild needed)
			tileMap.Save(buildPath);
			editorState.message = "Saved " + name + " (previous version in .bak)";
		}



		void ResizeMap(EditorContext& context) {
			int cols = editorState.resizeCols;
			int rows = editorState.resizeRows;

			if (cols < 1 || rows < 1 || cols > TileMap::maxMapSize || rows > TileMap::maxMapSize) {
				editorState.message = "Size must be  1-" + std::to_string(TileMap::maxMapSize) + ", skip (will be change in future update to chunks)";
				return;
			}

			else if (cols == context.tileMap.Cols() && rows == context.tileMap.Rows()) {
				editorState.message = "Same size,skipped";
				return;
			}

			auto command = std::make_unique<ResizeCommand>();
			command->oldCols = context.tileMap.Cols();
			command->oldRows = context.tileMap.Rows();
			command->newCols = cols;
			command->newRows = rows;
			command->fillId = editorState.selectedTileId;
			const int layerCount = context.tileMap.LayerCount();
			for (int layer = 0; layer < layerCount; ++layer) {
				command->oldLayers.push_back(context.tileMap.TileLayer(layer).ids);
			}
			command->Redo(context);
			editorState.undoStack.push_back(std::move(command));
			editorState.redoStack.clear();
			editorState.message = "Resize to Cols: " + std::to_string(cols) + " x Rows: " + std::to_string(rows);
		}



		void PlaceAt(double worldX, double worldY, EditorContext& context) {

			if (editorState.selectedPrefab.empty()) {
				editorState.message = "You cannot place nothing xd, pick something";
				return;
			}

			if (context.tileMap.isBlockedAtWorld(worldX, worldY, MovementType_Ground)) {
				editorState.message = "this cell is blocked";
				return;
			}

			const double tileWorldSize = context.tileMap.TileWorldSize();
			PlacedEntry entry{ editorState.nextPlacedId++, editorState.selectedPrefab, worldX, worldY };

			auto command = std::make_unique<PlaceCommand>();
			command->entry = entry;
			command->Redo(context);
			editorState.undoStack.push_back(std::move(command));
			editorState.redoStack.clear();
			editorState.message = "Placed " + editorState.selectedPrefab;
		}



		void AddLayer(TileMap& tileMap, bool bellow) {
			int insertAt = bellow ? editorState.activeLayer : editorState.activeLayer + 1;
			if (!tileMap.AddLayer(insertAt, std::string(editorState.newLayerName))) {
				editorState.message = "Can't add: empty name, a space in it, or 16 layers already";
				return;
			}
			editorState.activeLayer = insertAt;
			ClearHistory();
			editorState.message = "Added layer " + std::string(editorState.newLayerName);
		}



		void RemoveLayer(TileMap& tileMap) {

			std::string name = tileMap.TileLayer(editorState.activeLayer).name;
			if (!tileMap.RemoveLayer(editorState.activeLayer)) {
				editorState.message = "Can't remove layer";
				return;
			}
			editorState.activeLayer = std::max(0, editorState.activeLayer - 1);
			ClearHistory();
			editorState.message = "Remove layer " + name;
		}



		void ChangeLayerFlags(TileMap& tileMap) {
			auto& request = editorState.flagRequest;

			tileMap.SetLayerFlags(request.layer, request.above, request.rules, request.visible);
			editorState.message = "Layer flags changed";
		}



		void ClearHistory() {
			editorState.undoStack.clear();
			editorState.redoStack.clear();
		}
};

#endif // !EDITORSYSTEM_H
