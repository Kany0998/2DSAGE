#ifndef EDITORSTATE_H
#define EDITORSTATE_H

#include "EditorCommand.h"
#include "PlacedEntry.h"
#include <memory>
#include <vector>
#include <string>


enum class EditorTool {
	Paint,
	Fill,
	Pick,
	Erase,
	EraseFill,
	Place,
	Select
};

struct EditorState {
	int selectedTileId = 0;					//first tile form the tilesheet
	std::string selectedPrefab;				//slected entity
	EditorTool tool = EditorTool::Paint;	//default tool paint(brush)
	int hoveredCol = -1;
	int hoveredRow = -1;
	double hoveredWorldX = 0.0;
	double hoveredWorldY = 0.0;
	int fillLimit = 100000;
	std::string message;
	char saveFileName[128] = "";
	bool saveRequested = false;
	int resizeLeft = 0;
	int resizeRight = 0;
	int resizeTop = 0;
	int resizeBottom = 0;
	bool resizeRequested = false;

	int activeLayer = 0;
	char newLayerName[32] = "";
	bool addLayerRequest = false;
	bool addLayerBellowRequest = false;
	bool removeLayerRequest = false;
	struct {
		bool requested = false;
		int layer = 0;
		bool above = false;
		bool rules = true;
		bool visible = true;
	} flagRequest;

	//Place enetites
	std::vector<PlacedEntry> placed;
	int nextPlacedId = 1;
	std::vector<PlaceableInfo> placeables;
	std::string placedFileName;

	std::vector<std::unique_ptr<EditorCommand>> undoStack;
	std::vector<std::unique_ptr<EditorCommand>> redoStack;

	int selectedPlaceId = 0;
	bool deleteRequest = false;
};

#endif // !EDITORSTATE_H
