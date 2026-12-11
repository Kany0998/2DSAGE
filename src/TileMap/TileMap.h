#ifndef TILEMAP_H
#define TILEMAP_H

#include <string>
#include <vector>
#include <cstdint>

struct TileLayerOptions {
	std::string name;				//name of the layer
	std::vector<std::int16_t> ids;	//rows x cols ; empty ids where tile is empty/not painted
	bool aboveEntities = false;		//drawn after sprites like vegetations etc
	bool affectsTheRules = true;	//if the layer can apply effects
	bool visible = true;			//true means layer visible in editor
};

class TileMap {
	private:
		std::vector<TileLayerOptions> layers;
		std::vector<std::int16_t> ruleIds;
		int rows = 0;
		int cols = 0;
		int tileSize = 0;
		std::string textureAssetId;
		double tileScale = 0.0;
		double tileWorldSize = 0.0;
		static constexpr int tileIdCount = 256;
		std::string fileName;

		// What each tile id blocks, indexed by the id itself. Ids in the .map file are
		// two digits, so 256 slots covers every one of them. 0 means "blocks nothing",
		// which is why Lua only lists obstacles. Bit values come from MovementType.h.
		int blockMasks[tileIdCount] = {};
		double speedMultipliers[tileIdCount] = {};	//1.0 - normal gorund, less - for example water slower, more - for example road faster
		double frictions[tileIdCount] = {};
		double accelerations[tileIdCount] = {};
		std::string stepSounds[tileIdCount] = {};

		void RecomputeRuleCell(int col, int row);	//one call after set tile
		void RebuildAllRules();


	public:

		int Index(int col, int row) const;

		int IndexToRow(int index) const;
		int IndexToCol(int index) const;

		void load(const std::string& filePath, int mapTileSize, double mapTileScale);
		bool Save(const std::string& filePath) const;
		void Resize(int newCols, int newRows, int fillId, int offsetCol = 0, int offsetRow = 0);
		void setBlockMask(int tileId, int mask);
		void setSpeedMultiplier(int tileId, double speedMultiplier);
		void setFriction(int tileId, double friction);
		void setAcceleration(int tileId, double acceleration);
		void setTextureAssetId(const std::string& id);
		void setStepSound(int tileId, const std::string& id);

		int colAt(double worldX) const;
		int rowAt(double worldY) const;

		bool isInside(int col, int row) const;
		int tileAt(int layer, int col, int row) const;
		void SetTile(int layer, int col, int row, int tileId);
		double SpeedMultiplierAt(int col, int row) const;
		double MaxSpeedMultiplier() const;
		const std::string& StepSoundAt(int col, int row) const;
		bool isBlocked(int col, int row, int movementType) const;
		bool isBlockedAtWorld(double worldX, double worldY, int movementType) const;
		double SpeedMultiplierAtWorld(double worldX, double worldY) const;
		std::string StepSoundAtWorld(double worldX, double worldY) const;
		double FrictionAt(int col, int row) const;
		double AccelerationAt(int col, int row) const;

		//Editor specific code
		int LayerCount() const { return static_cast<int>(layers.size()); }
		const TileLayerOptions& TileLayer(int layer) const;
		bool AddLayer(int insertAt, const std::string& name);					//all cells = -1
		bool RemoveLayer(int layer);											//never last that remain
		void SetLayerFlags(int layer, bool above, bool rules, bool visible);
		int RuleTileAt(int col, int row) const;
		bool RestoreLayerTiles(const std::vector<std::vector<std::int16_t>>& snapshot);
		//

		int Cols() const { return cols; }
		int Rows() const { return rows; }
		double TileWorldSize() const { return tileWorldSize; }
		const std::string& TextureAssetId() const { return textureAssetId; }
		int TileSize() const { return tileSize; }
		const std::string& FileName() const { return fileName; }

		static constexpr int maxMapSize = 2000;

		//Editor layers refactor
		static constexpr int emptyTile = -1;
		static constexpr int maxLayers = 16;
};


#endif // !TILEMAP_H
