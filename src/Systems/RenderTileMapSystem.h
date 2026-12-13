#ifndef RENDERTILEMAPSYSTEM_H
#define RENDERTILEMAPSYSTEM_H

#include "../TileMap/TileMap.h"
#include "../AssetStore/AssetStore.h"
#include "../Logger/Logger.h"
#include <SDL.h>
#include <algorithm>
#include <memory>
#include <cmath>
#include <unordered_set>
#include <queue>

class RenderTileMapSystem {

	public:

		RenderTileMapSystem() = default;

		//Draws the map straight from the TileMap grid - only the tiles the camera can see
		void Update(SDL_Renderer* renderer, const std::unique_ptr<AssetStore>& assetStore,
			const SDL_Rect& camera, const TileMap& tileMap, bool aboveEntities) {
			
			static bool warned = false;
			SDL_Texture* texture = assetStore->GetTexture(tileMap.TextureAssetId());

			if (texture == nullptr) {
				if (!warned) {
					Logger::Err("TileMap Render System Error: texture name might be wrongly typed and it give nullptr");
					warned = true;
				}
				return;
			}

			const int firstCol = std::max(0, tileMap.colAt(camera.x));
			const int lastCol = std::min(tileMap.Cols() - 1, tileMap.colAt(camera.x + camera.w));
			const int firstRow = std::max(0, tileMap.rowAt(camera.y));
			const int lastRow = std::min(tileMap.Rows() - 1, tileMap.rowAt(camera.y + camera.h));



			const int tileSize = tileMap.TileSize();
			const double tileWorldSize = tileMap.TileWorldSize();
			const int tilesPerRow = TilesPerRow(texture, tileSize);

			if (tilesPerRow <= 0) {
				return;
			}

			for (int layer = 0; layer < tileMap.LayerCount(); ++layer) {
				const auto& options = tileMap.TileLayer(layer);
				if (options.aboveEntities != aboveEntities || !options.visible) {
					continue;
				}
				const auto& ids = options.ids;

				for (int row = firstRow; row <= lastRow; row++) {
					for (int col = firstCol; col <= lastCol; col++) {
						const int id = ids[tileMap.Index(col, row)];

						if (id == TileMap::emptyTile) {
							continue;
						}

						//Where this tile sits in the tileset image
						SDL_Rect srcRect = {
							(id % tilesPerRow) * tileSize,
							(id / tilesPerRow) * tileSize,
							tileSize,
							tileSize
						};

						//Where it goes on screen
						SDL_Rect dstRect = {
							static_cast<int>(col * tileWorldSize - camera.x),
							static_cast<int>(row * tileWorldSize - camera.y),
							static_cast<int>(tileWorldSize),
							static_cast<int>(tileWorldSize)
						};

						if (aboveEntities && fade > 0.0 && fadedCells.contains(tileMap.Index(col, row))) {
							const double centreX = col * tileWorldSize + tileWorldSize / 2.0;
							const double centreY = row * tileWorldSize + tileWorldSize / 2.0;
							const double distance = std::hypot(centreX - focusX, centreY - focusY) / tileWorldSize;

							if (distance < fadeRadius) {
								const double closeness = 1.0 - distance / fadeRadius;          // 1 at the player, 0 at the edge
								const Uint8 alpha = static_cast<Uint8>(255 - (255 - minAlpha) * closeness * fade);
								SDL_SetTextureAlphaMod(texture, alpha);
								SDL_RenderCopy(renderer, texture, &srcRect, &dstRect);
								SDL_SetTextureAlphaMod(texture, 255);
								continue;
							}
						}

						SDL_RenderCopy(renderer, texture, &srcRect, &dstRect);
					}
				}
			}
		}


		//Update faded cells
		void UpdateFade(double deltaTime, const TileMap& tileMap, bool hasPlayer, double playerX, double playerY) {
			
			bool under = false;

			if (hasPlayer) {
				focusX = playerX;
				focusY = playerY;
				const int col = tileMap.colAt(playerX);
				const int row = tileMap.rowAt(playerY);
				under = IsAboveCell(tileMap, col, row);
				if (under && !fadedCells.contains(tileMap.Index(col, row))) {
					FloodFade(tileMap, col, row);			// a tiles
				}
			}

			const double target = under ? 1.0 : 0.0;
			const double step = deltaTime / fadeTime;

			if (fade < target) {
				fade = std::min(target, fade + step);
			}
			else if (fade > target) {
				fade = std::max(target, fade - step);
			}

			if (fade == 0.0 && !under) {
				fadedCells.clear();			// faded back in: forget the crown
			}
		}


	private:

		//How many tiles fit across the tileset image
		static int TilesPerRow(SDL_Texture* texture, int tileSize) {
			int textureWidth = 0;
			SDL_QueryTexture(texture, nullptr, nullptr, &textureWidth, nullptr);
			return tileSize > 0 ? textureWidth / tileSize : 0;
		}


		//tile map fade out data and functions
		double fade = 0.0;							// 0 = solid, 1 = see thorugh
		double focusX = 0.0;	// player centre in world pixels
		double focusY = 0.0;
		std::unordered_set<int> fadedCells;			// cell indices of the crown the player is under
		static constexpr double fadeTime = 0.2;
		static constexpr double fadeRadius = 20.0;	// in tiles
		static constexpr int minAlpha = 10;
		static constexpr int maxFadedCells = 2000;


		static bool IsAboveCell(const TileMap& tileMap, int col, int row) {
			const int layerCount = tileMap.LayerCount();
			for (int layer = 0; layer < layerCount; ++layer) {
				const auto& options = tileMap.TileLayer(layer);
				if (options.aboveEntities && options.visible && tileMap.tileAt(layer, col, row) != TileMap::emptyTile) {
					return true;
				}
			}
			return false;
		}

		void FloodFade(const TileMap& tileMap, int col, int row) {
			fadedCells.clear();

			std::queue<std::pair<int, int>> toVisit;		//waiting for expansion
			toVisit.push({ col, row });						//the cell player stands in
			fadedCells.insert(tileMap.Index(col, row));		//mark it as the part of fill

			const int dirCol[4] = { 1, -1, 0, 0 };
			const int dirRow[4] = { 0, 0, 1, -1 };

			while (!toVisit.empty() && static_cast<int>(fadedCells.size()) < maxFadedCells) {
				auto [floodCol, floodRow] = toVisit.front();
				toVisit.pop();
				for (int i = 0; i < 4; ++i) {
					const int neighCol = floodCol + dirCol[i];
					const int neighRow = floodRow + dirRow[i];

					if (tileMap.isInside(neighCol, neighRow) && !fadedCells.contains(tileMap.Index(neighCol, neighRow)) && IsAboveCell(tileMap, neighCol, neighRow)) {
						fadedCells.insert(tileMap.Index(neighCol, neighRow));
						toVisit.push({ neighCol, neighRow });
					}
				}
			}
		}

};


#endif