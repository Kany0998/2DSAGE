#include "TileMap.h"
#include "../Logger/Logger.h"
#include <fstream>
#include <cmath>
#include <string>
#include <sstream>
#include <stdexcept>
#include <filesystem>
#include <algorithm>
#include <utility>



int TileMap::Index(int col, int row) const{
	return row * cols + col;
}

int TileMap::IndexToRow(int index) const{
	return index / cols;
}

int TileMap::IndexToCol(int index) const{
	return index % cols;
}

bool TileMap::isInside(int col, int row) const{
	return col >= 0 && col < cols && row >= 0 && row < rows;
}



int TileMap::tileAt(int layer, int col, int row) const{
	if(!isInside(col, row)){
		return emptyTile;
	}

	if (layer < 0 || layer >= LayerCount()) {
		return emptyTile;
	}

	return layers[layer].ids[Index(col, row)];
}

void TileMap::SetTile(int layer, int col, int row, int tileId) {
	if (!isInside(col, row)){
		return;
	}

	if (layer < 0 || layer >= LayerCount()) {
		return;
	}

	if (tileId < emptyTile || tileId >= tileIdCount) {
		return;
	}

	layers[layer].ids[Index(col, row)] = static_cast<std::int16_t>(tileId);
	RecomputeRuleCell(col, row);
}

double TileMap::SpeedMultiplierAt(int col, int row) const {

	if (!isInside(col, row)){
		return 1;
	}
	int tileId = RuleTileAt(col, row);

	if (tileId == emptyTile) {
		return 1;
	}

	return speedMultipliers[tileId];
}

double TileMap::MaxSpeedMultiplier() const {
	double highest = 1.0;
	for (auto multiplier : speedMultipliers) {
		if (multiplier > highest) {
			highest = multiplier;
		}
	}
	return highest;
}

double TileMap::FrictionAt(int col, int row) const{
	if (!isInside(col, row))
	{
		return 1;
	}

	int tileId = RuleTileAt(col, row);

	if (tileId == emptyTile) {
		return 1;
	}

	return frictions[tileId];
}


double TileMap::AccelerationAt(int col, int row) const{
	if (!isInside(col, row))
	{
		return 0.0;
	}
	int tileId = RuleTileAt(col, row);

	if (tileId == emptyTile) {
		return 0.0;
	}

	return accelerations[tileId];
}

const std::string& TileMap::StepSoundAt(int col, int row) const {
	static const std::string empty;
	if (!isInside(col, row))
	{
		return empty;
	}
	int tileId = RuleTileAt(col, row);

	if (tileId == emptyTile) {
		return empty;
	}

	return stepSounds[tileId];
}


void TileMap::setBlockMask(int tileId, int mask) {

	if(tileId >= 0 && tileId < tileIdCount)
	{
		blockMasks[tileId] = mask;
	}

	else
	{
		Logger::Err("Tile ID is out of range 0-" + std::to_string(tileIdCount - 1) + ": " + std::to_string(tileId));
	}
}

void TileMap::setSpeedMultiplier(int tileId, double speedMultiplier) {

	if (tileId >= 0 && tileId < tileIdCount)
	{
		speedMultipliers[tileId] = speedMultiplier;
	}

	else
	{
		Logger::Err("Tile ID is out of range 0-" + std::to_string(tileIdCount - 1) + ": " + std::to_string(tileId) + " for speed mulitplier");
	}
}

void TileMap::setFriction(int tileId, double friction) {
	if (tileId >= 0 && tileId < tileIdCount){
		frictions[tileId] = friction;
	}

	else{
		Logger::Err("Tile ID is out of range 0-" + std::to_string(tileIdCount - 1) + ": " + std::to_string(tileId) + " for friction");
	}
}


void TileMap::setAcceleration(int tileId, double acceleration){
	if (tileId >= 0 && tileId < tileIdCount){
		accelerations[tileId] = acceleration;
	}

	else{
		Logger::Err("Tile ID is out of range 0-" + std::to_string(tileIdCount - 1) + ": " + std::to_string(tileId) + " for acceleration");
	}
}

void TileMap::setTextureAssetId(const std::string& id) {
	textureAssetId = id;
}

void TileMap::setStepSound(int tileId, const std::string& id) {
	if (tileId >= 0 && tileId < tileIdCount) {
		stepSounds[tileId] = id;
	}
	else {
		Logger::Warn("Tile ID is out of range 0-" + std::to_string(tileIdCount - 1) + ": " + std::to_string(tileId) + " for step sounds");
	}

}



int TileMap::colAt(double worldX) const{
	return static_cast<int>(std::floor(worldX / tileWorldSize));
}



int TileMap::rowAt(double worldY) const{
	return static_cast<int>(std::floor(worldY / tileWorldSize));
}



bool TileMap::isBlocked(int col, int row, int movementType) const{
	if (!isInside(col, row)){
		return true;
	}

	int tileId = RuleTileAt(col, row);

	if (tileId == emptyTile) {
		return false;
	}

	if(tileId < 0 || tileId >= tileIdCount){
		return true;
	}

	return (blockMasks[tileId] & movementType) != 0;
}

bool TileMap::isBlockedAtWorld(double worldX, double worldY, int movementType) const{
	int col = colAt(worldX);
	int row = rowAt(worldY);
	return isBlocked(col, row, movementType);
}

double TileMap::SpeedMultiplierAtWorld(double worldX, double worldY) const {
	int col = colAt(worldX);
	int row = rowAt(worldY);
	return SpeedMultiplierAt(col, row);
}

std::string TileMap::StepSoundAtWorld(double worldX, double worldY) const {
	int col = colAt(worldX);
	int row = rowAt(worldY);
	return StepSoundAt(col, row);
}



struct ParsedLayer {
	TileLayerOptions options;
	std::vector<std::vector<int>> rows;
};

void TileMap::load(const std::string& filePath, int mapTileSize, double mapTileScale){
	
	tileSize = mapTileSize;
	tileScale = mapTileScale;
	tileWorldSize = tileSize * tileScale;

	for (int i = 0; i < tileIdCount; ++i) {
		speedMultipliers[i] = 1.0;
		frictions[i] = 1.0;
		accelerations[i] = 0.0;
	}

	std::ifstream mapFile(filePath);

	if (!mapFile.is_open()){
		Logger::Err("Failed to open map file: " + filePath);
		return;
	}


	std::vector<ParsedLayer> parsedLayers;
	std::string line;
	int lineNumber = 0;

	while (std::getline(mapFile, line)) {		 // reads one line, returns false at the end of the file
		lineNumber++;
		if (line.ends_with("\r")) {
			line.pop_back();					//  \r appares when file is made on windows
		}

		if (line.empty()) {
			continue;							//trailing newline at the end of the file
		}

		if (line.starts_with("layer")) {
			if (static_cast<int>(parsedLayers.size()) == maxLayers) {
				Logger::Err(filePath + " line " + std::to_string(lineNumber) + ": more than "+std::to_string(maxLayers)+ " layers");
				return;
			}

			ParsedLayer layer;
			std::stringstream words(line);
			std::string keyword = "layer";
			words >> keyword;
			words >> layer.options.name;

			if (layer.options.name.empty()) {
				layer.options.name = "layer" + std::to_string(parsedLayers.size());
			}

			std::string flag;
			while (words >> flag) {
				if (flag == "above") {
					layer.options.aboveEntities = true;
				}
				else if (flag == "visual") {
					layer.options.affectsTheRules = false;
				}
				else {
					Logger::Warn(filePath + " line " + std::to_string(lineNumber) + ": unknown layer flag '" + flag + "'");
				}
			}

			parsedLayers.push_back(std::move(layer));
			continue;
		}

		if (parsedLayers.empty()) {
			ParsedLayer ground;
			ground.options.name = "ground";
			parsedLayers.push_back(std::move(ground));
		}


		std::vector<int> values;
		std::stringstream lineStream(line);
		std::string token;
		
		try {
			while (std::getline(lineStream, token, ',')) {		// third argument = stop at ',' instead of '\n'
				const int tileId = std::stoi(token);

				if (tileId < emptyTile || tileId >= tileIdCount) {
					Logger::Err(filePath + " line " + std::to_string(lineNumber) + ": tile id " + std::to_string(tileId)
						+ " is out of range "+std::to_string(emptyTile)+" to " + std::to_string(tileIdCount - 1));
					return;
				}
				values.push_back(tileId);
			}
		}

		catch (const std::exception&){
			Logger::Err(filePath + " line " + std::to_string(lineNumber) + ": '" + token + "' is not a tile id");
			return;
		}

		const auto& firstLayerRows = parsedLayers[0].rows;
		if (!firstLayerRows.empty() && values.size() != firstLayerRows[0].size()) {
			Logger::Err(filePath + " line" + std::to_string(lineNumber) + ": " + std::to_string(values.size()) + " tiles, expected: " 
				+ std::to_string(firstLayerRows[0].size())+ " in layer: " + parsedLayers.back().options.name);
			return;
		}
		parsedLayers.back().rows.push_back(std::move(values));

	}

	if (parsedLayers.empty()) {
		Logger::Err("Map file is empty: " + filePath);
		return;
	}

	if (parsedLayers[0].rows.empty()) {
		Logger::Err("layer: " +parsedLayers[0].options.name + " has no rows in file: " + filePath);
		return;
	}

	const int parsedRows = static_cast<int>(parsedLayers[0].rows.size());
	const int parsedCols = static_cast<int>(parsedLayers[0].rows[0].size());

	for (const auto& parsed : parsedLayers) {
		if (static_cast<int>(parsed.rows.size()) != parsedRows) {
			Logger::Err(filePath + ": layer '" + parsed.options.name + "' has: " + std::to_string(parsed.rows.size()) + " rows, expected: " + std::to_string(parsedRows));
			return;
		}
	}

	if (parsedCols > maxMapSize || parsedRows > maxMapSize) {
		Logger::Err(filePath + ": map "+std::to_string(parsedCols)+" x "+std::to_string(parsedRows)+" exceeds the limit " + std::to_string(maxMapSize) + ", raise TileMap::maxMapSize");
		return;
	}
	
	rows = parsedRows;
	cols = parsedCols;
	fileName = std::filesystem::path(filePath).filename().string();

	layers.clear();
	for (auto& parsed : parsedLayers) {
		TileLayerOptions layer = std::move(parsed.options);
		layer.ids.assign(rows* cols, static_cast<std::int16_t>(emptyTile));

		for (int y = 0; y < rows; ++y) {
			for (int x = 0; x < cols; ++x) {
				layer.ids[Index(x, y)] = static_cast<std::int16_t>(parsed.rows[y][x]);
			}
		}
		layers.push_back(std::move(layer));
	}
	
	RebuildAllRules();
}

bool TileMap::Save(const std::string& filePath) const {
	std::ofstream mapFile(filePath);

	if (!mapFile.is_open()) {
		Logger::Err("Failed to open map file: " + filePath);
		return false;
	}

	const int rowsNum = Rows();
	const int colsNum = Cols();
	const int layerCount = LayerCount();
	
	for (int layer = 0; layer < layerCount; ++layer) {
		const TileLayerOptions& options = layers[layer];

		if (layer > 0) {
			mapFile << '\n';	//end last row of prevois layer
		}

		mapFile << "layer " << options.name;

		if (options.aboveEntities) {
			mapFile << " above";
		}

		if (!options.affectsTheRules) {
			mapFile << " visual";
		}

		mapFile << '\n';	//rows starts next line

		for (int row = 0; row < rowsNum; ++row) {
			for (int col = 0; col < colsNum; ++col) {
				if (col > 0) {
					mapFile << ',';
				}
				mapFile << tileAt(layer, col, row);
			}
			if (row < rowsNum - 1) {
				mapFile << '\n';
			}
		}
	}

	return true;
}


void TileMap::Resize(int newCols, int newRows, int fillId, int offsetCol, int offsetRow) {
	

	if (fillId < 0 || fillId >= tileIdCount) {
		return;
	}

	if (newCols <= 0 || newRows <= 0 || newCols > maxMapSize || newRows > maxMapSize) {
		return;
	}

	int layerCount = LayerCount();
	
	for (int layer = 0; layer < layerCount; ++layer) {

		int idToFill = (layer == 0) ? fillId : emptyTile;
		std::vector<std::int16_t> newIds(newCols * newRows, static_cast<std::int16_t>(idToFill));

		for (int row = 0; row < Rows(); ++row) {				// walk the OLD map
			const int newRow = row + offsetRow;
			if (newRow < 0 || newRow >= newRows) {
				continue;										// this row is cut off
			}
			for (int col = 0; col < Cols(); ++col) {
				const int newCol = col + offsetCol;
				if (newCol < 0 || newCol >= newCols) {
					continue;
				}
				newIds[newRow * newCols + newCol] = layers[layer].ids[Index(col, row)];
			}
		}

		layers[layer].ids = std::move(newIds);
	}

	cols = newCols;
	rows = newRows;
	RebuildAllRules();
}



int TileMap::RuleTileAt(int col, int row) const {
	return isInside(col, row) ? ruleIds[Index(col, row)] : emptyTile;
}



const TileLayerOptions& TileMap::TileLayer(int layer) const {
	static const TileLayerOptions empty;
	if (layer < 0 || layer >= LayerCount()) {
		return empty;
	}
	return layers[layer];
}



bool TileMap::AddLayer(int insertAt, const std::string& name) {
	if (LayerCount() >= maxLayers || name.find(' ') != std::string::npos || name.empty()) {
		return false;
	}

	if (insertAt < 0 || insertAt > LayerCount()) {
		return false;
	}


	TileLayerOptions newLayer;
	newLayer.name = name;
	newLayer.ids.assign(Cols() * Rows(), static_cast<std::int16_t>(emptyTile));
	
	layers.insert(layers.begin() + insertAt, std::move(newLayer));
	RebuildAllRules();
	return true;
}



bool TileMap::RemoveLayer(int layer) {
	if (layer < 0 || layer >= LayerCount()) {
		return false;
	}

	if (LayerCount() == 1) {
		return false;
	}

	layers.erase(layers.begin() + layer);
	RebuildAllRules();
	return true;
}



void TileMap::SetLayerFlags(int layer, bool above, bool rules, bool visible) {
	if (layer < 0 || layer >= LayerCount()) {
		return;
	}

	layers[layer].aboveEntities = above;
	layers[layer].affectsTheRules = rules;
	layers[layer].visible = visible;
	RebuildAllRules();
}



void TileMap::RecomputeRuleCell(int col, int row) {
	if (!isInside(col, row)) {
		return;
	}

	int layerCount = LayerCount() - 1;
	const int index = Index(col, row);

	for (int layer = layerCount; layer >= 0; --layer) {
		if (!layers[layer].affectsTheRules) {
			continue;
		}
		int id = layers[layer].ids[index];
		if (id != emptyTile) {
			ruleIds[index] = static_cast<std::int16_t>(id);
			return;
		}
	}
	ruleIds[index] = static_cast<std::int16_t>(emptyTile);
}



void TileMap::RebuildAllRules() {
	int layersCount = LayerCount();
	int cellCount = Cols() * Rows();
	ruleIds.assign(cellCount, static_cast<std::int16_t>(emptyTile));

	for (int layer = 0; layer < layersCount; ++layer) {
		if (!layers[layer].affectsTheRules) {
			continue;
		}
		const auto& ids = layers[layer].ids;
		for (int index = 0; index < cellCount; ++index) {
			if (ids[index] != emptyTile) {
				ruleIds[index] = ids[index];
			}
		}
	}
	return;
}



bool TileMap::RestoreLayerTiles(const std::vector<std::vector<std::int16_t>>& snapshot) {
	if (snapshot.size() != layers.size()) {
		return false;
	}
	int layerCount = LayerCount();
	int cellCount = Cols() * Rows();
	for (int layer = 0; layer < layerCount; ++layer) {
		if (static_cast<int>(snapshot[layer].size()) != cellCount) {
			return false;
		}
	}

	for (int layer = 0; layer < layerCount; ++layer) {
		layers[layer].ids = snapshot[layer];
	}
	RebuildAllRules();
	return true;
}