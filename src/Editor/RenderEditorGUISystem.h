#ifndef RENDEREDITORGUISYSTEM_H
#define RENDEREDITORGUISYSTEM_H

#include "EditorState.h"
#include <imgui/imgui.h>
#include "../TileMap/TileMap.h"
#include "../AssetStore/AssetStore.h"
#include <SDL.h>
#include <algorithm>

class RenderEditorGUISystem {

	public:

		RenderEditorGUISystem(EditorState& editorState, AssetStore& assetStore) :
			editorState(editorState), assetStore(assetStore) {
		}

		void Update(const SDL_Rect& camera, const TileMap& tileMap) {
			ImGui::Begin("Editor");
			ImGui::Text("editor mode");

			//drawn over the map but under every ImGui window
			ImDrawList* drawList = ImGui::GetBackgroundDrawList();

			const int firstCol = std::max(0, tileMap.colAt(camera.x));
			const int lastCol = std::min(tileMap.Cols() - 1, tileMap.colAt(camera.x + camera.w));
			const int firstRow = std::max(0, tileMap.rowAt(camera.y));
			const int lastRow = std::min(tileMap.Rows() - 1, tileMap.rowAt(camera.y + camera.h));

			const int tileWorldSize = static_cast<int>(tileMap.TileWorldSize());
			const int top = 0;
			const int left = 0;
			const int right = tileMap.Cols() * tileWorldSize;
			const int bottom = tileMap.Rows() * tileWorldSize;

			const auto color = IM_COL32(0, 0, 0, 100);
			const auto boundryColor = IM_COL32(155, 150, 255, 255);

			//top down lines
			for (int col = firstCol; col <= lastCol + 1; ++col) {
				const int x = col * tileWorldSize - camera.x;
				drawList->AddLine(ImVec2(x, top), ImVec2(x, bottom), color);
			}
			//left to right lines
			for (int row = firstRow; row <= lastRow + 1; ++row) {
				const int y = row * tileWorldSize - camera.y;
				drawList->AddLine(ImVec2(left, y), ImVec2(right, y), color);
			}

			if (editorState.hoveredCol != -1) {
				const int x = editorState.hoveredCol * tileWorldSize - camera.x;
				const int y = editorState.hoveredRow * tileWorldSize - camera.y;
				ImGui::Text("Cell (%d, %d)  id %d", editorState.hoveredCol, editorState.hoveredRow, tileMap.RuleTileAt(editorState.hoveredCol, editorState.hoveredRow));
				//Only draw a visbale range 
				drawList->AddRect(ImVec2(x, y), ImVec2(x + tileWorldSize, y + tileWorldSize), boundryColor, 0.0f, 0, 2.0f);
			}

			else {
				ImGui::Text("no cell");
			}

			//Markers of placed entries (the saved list, not the live entities)
			const int half = tileWorldSize / 2;
			for (const auto& entry : editorState.placed) {
				const int screenX = static_cast<int>(entry.x) - camera.x;
				const int screenY = static_cast<int>(entry.y) - camera.y;

				//skip markers outside the screen
				if (screenX < -half || screenY < -half || screenX > camera.w + half || screenY > camera.h + half) {
					continue;
				}

				const ImU32 markerColor = (entry.id == editorState.selectedPlaceId)? IM_COL32(255, 230, 0, 255) : IM_COL32(255, 140, 0, 255);

				drawList->AddRect(ImVec2(screenX - half, screenY - half), ImVec2(screenX + half, screenY + half), markerColor, 0.0f, 0, 2.0f);
				drawList->AddText(ImVec2(screenX - half + 2, screenY - half + 2), IM_COL32(255, 255, 255, 255), entry.prefab.c_str());
			}

			ImGui::End();


			ImGui::Begin("Layers");

			for (int layer = tileMap.LayerCount() - 1; layer >= 0; --layer) {
				ImGui::PushID(layer);
				const auto& options = tileMap.TileLayer(layer);

				if (ImGui::Selectable(options.name.c_str(), layer == editorState.activeLayer, 0, ImVec2(120.0f, 0.0f))) {
					editorState.activeLayer = layer;
				}

				bool visible = options.visible;
				bool above = options.aboveEntities;
				bool visual = !options.affectsTheRules;

				bool changed = false;
				ImGui::SameLine();
				changed |= ImGui::Checkbox("visible", &visible);
				ImGui::SameLine();
				changed |= ImGui::Checkbox("above", &above);
				ImGui::SameLine();
				changed |= ImGui::Checkbox("visual", &visual);

				if (changed) {
					editorState.flagRequest.requested = true;
					editorState.flagRequest.layer = layer;
					editorState.flagRequest.visible = visible;
					editorState.flagRequest.above = above;
					editorState.flagRequest.rules = !visual;
				}

				ImGui::PopID();
			}
			ImGui::Separator();

			ImGui::InputText("Name", editorState.newLayerName, sizeof(editorState.newLayerName));

			if (ImGui::Button("Add")) { editorState.addLayerRequest = true; }
			ImGui::SameLine();

			if (ImGui::Button("Add Bellow")) { editorState.addLayerBellowRequest = true; }
			ImGui::SameLine();

			if (ImGui::Button("Remove")) {
				ImGui::OpenPopup("Remove layer?");
			}
			if (ImGui::BeginPopupModal("Remove layer?", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
				ImGui::Text("Remove layer '%s'? This can't be undone.",
					tileMap.TileLayer(editorState.activeLayer).name.c_str());

				if (ImGui::Button("Remove")) {
					editorState.removeLayerRequest = true;
					ImGui::CloseCurrentPopup();
				}
				ImGui::SameLine();

				if (ImGui::Button("Cancel")) {
					ImGui::CloseCurrentPopup();
				}
				ImGui::EndPopup();
			}

			ImGui::End();

			ImGui::Begin("Palette", nullptr, ImGuiWindowFlags_AlwaysAutoResize);

			SDL_Texture* texture = assetStore.GetTexture(tileMap.TextureAssetId());

			if (texture == nullptr) {
				ImGui::Text("no tileset");
				ImGui::End();
				return;
			}

			int textureWidth = 32;
			int textureHeight = 32;

			SDL_QueryTexture(texture, nullptr, nullptr, &textureWidth, &textureHeight);
			const int tileSize = tileMap.TileSize();

			const int tilesPerRow = textureWidth / tileSize;
			//Return if we have 6 rows otherwise program would crash
			if (tilesPerRow <= 0) {
				ImGui::End();
				return;
			}

			const int rows = textureHeight / tileSize;
			const int count = tilesPerRow * rows;

			int selected = editorState.selectedTileId;
			ImGui::Text("Selected: id %d", selected);
			const int selX = (selected % tilesPerRow) * tileSize;
			const int selY = (selected / tilesPerRow) * tileSize;

			const ImVec2 selUv0 = ImVec2(static_cast<float>(selX) / textureWidth, static_cast<float>(selY) / textureHeight);
			const ImVec2 selUv1 = ImVec2(static_cast<float>(selX + tileSize) / textureWidth, static_cast<float>(selY + tileSize) / textureHeight);
			ImGui::Image(texture, ImVec2(64, 64), selUv0, selUv1);

			ImGui::Separator();

			if (ImGui::RadioButton("Paint", editorState.tool == EditorTool::Paint)) {
				editorState.tool = EditorTool::Paint;
			}
			ImGui::SameLine();

			if (ImGui::RadioButton("Fill", editorState.tool == EditorTool::Fill)) {
				editorState.tool = EditorTool::Fill;
			}
			ImGui::SameLine();

			if (ImGui::RadioButton("Pick", editorState.tool == EditorTool::Pick)) {
				editorState.tool = EditorTool::Pick;
			}
			ImGui::SameLine();

			if (ImGui::RadioButton("Erase", editorState.tool == EditorTool::Erase)) {
				editorState.tool = EditorTool::Erase;
			}
			ImGui::SameLine();

			if (ImGui::RadioButton("EraseFill", editorState.tool == EditorTool::EraseFill)) {
				editorState.tool = EditorTool::EraseFill;
			}
			
			if (ImGui::RadioButton("Place", editorState.tool == EditorTool::Place)) {
				editorState.tool = EditorTool::Place;
			}
			ImGui::SameLine();
			if (ImGui::RadioButton("Select", editorState.tool == EditorTool::Select)) {
				editorState.tool = EditorTool::Select;
			}

			if (editorState.tool == EditorTool::Fill || editorState.tool == EditorTool::EraseFill) {
				ImGui::Separator();
				ImGui::InputInt("Fill limit", &editorState.fillLimit);
				if (editorState.fillLimit < 1) {
					editorState.fillLimit = 1;
				}
			}

			ImGui::Separator();
			
			ImGui::Text("Map %d x %d", tileMap.Cols(), tileMap.Rows());
			ImGui::SetNextItemWidth(120.0f);
			ImGui::InputInt("Left", &editorState.resizeLeft);
			ImGui::SetNextItemWidth(120.0f);
			ImGui::InputInt("Right", &editorState.resizeRight);
			ImGui::SetNextItemWidth(120.0f);
			ImGui::InputInt("Top", &editorState.resizeTop);
			ImGui::SetNextItemWidth(120.0f);
			ImGui::InputInt("Bottom", &editorState.resizeBottom);
			ImGui::TextDisabled("-> %d x %d  (negative cuts)",
				tileMap.Cols() + editorState.resizeLeft + editorState.resizeRight,
				tileMap.Rows() + editorState.resizeTop + editorState.resizeBottom);

			if (ImGui::Button("Resize")) {
				editorState.resizeRequested = true;
			}
			ImGui::Separator();

			ImGui::SetNextItemWidth(120.0f);
			ImGui::InputText("File", editorState.saveFileName, sizeof(editorState.saveFileName));
			if (ImGui::Button("Save")) {
				editorState.saveRequested = true;
			}

			ImGui::TextUnformatted(editorState.message.c_str());

			ImGui::Separator();

			const ImGuiStyle& style = ImGui::GetStyle();

			//image + frame padding on both sides + gap to the next button
			const float cellWidth = tileButtonSize + 2.0f * style.FramePadding.x + style.ItemSpacing.x;
			const float cellHeight = tileButtonSize + 2.0f * style.FramePadding.y + style.ItemSpacing.y;

			//Small tilesets shouldn't leave an empty box
			const int shownRows = std::min(rows, visibleTileRows);

			const float childWidth = tilesPerRow * cellWidth + style.ScrollbarSize + 2.0f * style.WindowPadding.x;
			const float childHeight = shownRows * cellHeight + 2.0f * style.WindowPadding.y;

			//swap tiles and enemies
			if (editorState.tool == EditorTool::Place) {
				for (const auto& info : editorState.placeables) {
					if (ImGui::Selectable(info.label.c_str(), info.id == editorState.selectedPrefab)) {
						editorState.selectedPrefab = info.id;
					}
				}

				if (editorState.placeables.empty()) {
					ImGui::Text("Level.placeables is empty");
				}
				ImGui::End();
				return;
			}

			//Select
			if (editorState.tool == EditorTool::Select) {
				const PlacedEntry* selected = nullptr;
				for (const auto& entry : editorState.placed) {
					if (entry.id == editorState.selectedPlaceId) {
						selected = &entry;
						break;
					}
				}

				if (selected != nullptr) {
					ImGui::Text("%s at (%.0f, %.0f)", selected->prefab.c_str(), selected->x, selected->y);
					if (ImGui::Button("Delete")) {
						editorState.deleteRequest = true;
					}
				}

				else {
					ImGui::Text("Click a marker to select it");
				}
				ImGui::End();
				return;
			}

			//Scrolling region for the tiles, the rest of the window stays fixed
			ImGui::BeginChild("TilePalette", ImVec2(childWidth, childHeight), true);

			for (int id = 0; id < count ; ++id) {
				int posX = (id % tilesPerRow) * tileSize;
				int posY = (id / tilesPerRow) * tileSize;

				//UVs are  (0 to 1)  fractions of the texture not pixels
				const ImVec2 uv0 = ImVec2(static_cast<float>(posX) / textureWidth, static_cast<float>(posY) / textureHeight);
				const ImVec2 uv1 = ImVec2(static_cast<float>(posX + tileSize) / textureWidth, static_cast<float>(posY + tileSize) / textureHeight);
				
				ImGui::PushID(id);
				if (ImGui::ImageButton(texture, ImVec2(tileButtonSize, tileButtonSize), uv0, uv1)) {
					editorState.selectedTileId = id;
				}
				ImGui::PopID();

				if ((id + 1) % tilesPerRow != 0) {
					ImGui::SameLine();
				}

				//Show which tile is selected
				if (id == editorState.selectedTileId) {
					ImGui::GetWindowDrawList()->AddRect(ImGui::GetItemRectMin(), ImGui::GetItemRectMax(), IM_COL32(255, 255, 0, 255), 0.0f, 0, 2.0f);
				}
			}
			ImGui::EndChild();
			ImGui::End();

			return;
		}

	private:
		EditorState& editorState;
		AssetStore& assetStore;

		static constexpr float tileButtonSize = 40.0f;
		static constexpr int visibleTileRows = 5;
};

#endif // !RENDEREDITORGUISYSTEM_H
