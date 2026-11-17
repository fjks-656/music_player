/*
 * Copyright (c) 2025 HiEasyX
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

/**
 * \file ModernEnginePrototype.cpp
 * \brief Modern game engine workspace demo
 */


#include <graphics.h>

#include <include/hex.h>
#include <include/impl/EasyX/hex_impl_easyx.h>

#include <cmath>
#include <vector>

#undef max
#undef min

static float G_Rotation = 0.0f;

static std::vector<HX::HXTreeNode> MakeSceneTree() {
	return {
		{HXStr("SampleScene"), true, false, {
			{HXStr("Main Camera"), false, true, {}},
			{HXStr("Directional Light"), false, false, {}},
			{HXStr("Player"), true, false, {
				{HXStr("Mesh"), false, false, {}},
				{HXStr("Controller"), false, false, {}}
			}},
			{HXStr("Environment"), true, false, {
				{HXStr("Terrain"), false, false, {}},
				{HXStr("Sky"), false, false, {}},
				{HXStr("Reflection Probe"), false, false, {}}
			}}
		}}
	};
}

static void DrawSceneViewport(HXBufferPainter *painter, int w, int h, bool playing) {
	painter->Begin();
	painter->Clear({9, 13, 18, 255});

	for (int x = 0; x < w; x += 48) {
		painter->DrawLine({x, 0}, {x, h}, {24, 34, 46, 255});
	}
	for (int y = 0; y < h; y += 48) {
		painter->DrawLine({0, y}, {w, y}, {24, 34, 46, 255});
	}

	int cx = w / 2;
	int cy = h / 2;
	int radius = std::min(w, h) / 5;
	float c = std::cos(G_Rotation);
	float s = std::sin(G_Rotation);
	HXPoint pts[4] = {
		{static_cast<int>(cx + (-radius * c - -radius * s)), static_cast<int>(cy + (-radius * s + -radius * c))},
		{static_cast<int>(cx + ( radius * c - -radius * s)), static_cast<int>(cy + ( radius * s + -radius * c))},
		{static_cast<int>(cx + ( radius * c -  radius * s)), static_cast<int>(cy + ( radius * s +  radius * c))},
		{static_cast<int>(cx + (-radius * c -  radius * s)), static_cast<int>(cy + (-radius * s +  radius * c))}
	};

	std::vector<HXPoint> poly = {pts[0], pts[1], pts[2], pts[3]};
	painter->DrawFilledPolygon(poly, {45, 212, 191, 255}, {20, 115, 155, 80});
	for (int i = 0; i < 4; ++i) {
		painter->DrawLine(pts[i], pts[(i + 1) % 4], {78, 200, 236, 255});
	}
	painter->DrawText(playing ? HXStr("PLAYING") : HXStr("EDIT MODE"), HXFont{}, {16, 14},
	                  playing ? HXColor{52, 211, 153, 255} : HXColor{148, 163, 184, 255}, 18);
	painter->End();
}

static void InitMaterialGraph(HX::HXNodeGraph &graph) {
	if (!graph.Nodes.empty()) return;
	auto texture = HX::MakeBlueprintNode(HXStr("Texture"), {40, 90});
	auto sample = HX::MakeBlueprintNode(HXStr("Sample Texture 2D"), {330, 80});
	auto tint = HX::MakeBlueprintNode(HXStr("Color"), {330, 260});
	auto blend = HX::MakeBlueprintNode(HXStr("Color Multiply"), {650, 120});
	auto output = HX::MakeBlueprintNode(HXStr("Material Output"), {950, 140});
	graph.Nodes = {texture, sample, tint, blend, output};
	if (!texture.Outputs.empty() && !sample.Inputs.empty()) {
		graph.Links.push_back({texture.Outputs[0].Id, sample.Inputs[0].Id});
	}
	if (!sample.Outputs.empty() && !blend.Inputs.empty()) {
		graph.Links.push_back({sample.Outputs[0].Id, blend.Inputs[0].Id});
	}
	if (!tint.Outputs.empty() && blend.Inputs.size() > 1) {
		graph.Links.push_back({tint.Outputs[0].Id, blend.Inputs[1].Id});
	}
	if (!blend.Outputs.empty() && !output.Inputs.empty()) {
		graph.Links.push_back({blend.Outputs[0].Id, output.Inputs[0].Id});
	}
}

int main() {
	initgraph(1600, 900);
	BeginBatchDraw();

	HX::EnableEasyXWindowEnhance();
	HX::HXInitForEasyX();
	HX::SetBuffer(HX::GetHXBuffer(GetWorkingImage()));
	HX::SetThemeMode(HX::HXThemeMode::ModernDark);

	static bool dimTheme = false;
	static bool playing = false;
	static float exposure = 1.0f;
	static float cameraSpeed = 5.0f;
	static HXString status = HXStr("Scene loaded");

	static auto sceneTree = MakeSceneTree();
	static HX::HXNodeGraph materialGraph;
	InitMaterialGraph(materialGraph);

	static HX::BlueprintProfile blueprint;
	blueprint.Graph = &materialGraph;
	blueprint.Size = {520, 460};

	static HX::WindowProfile mainWindow;
	mainWindow.Size = {1600, 900};
	mainWindow.Position = {0, 0};
	mainWindow.Movable = false;
	mainWindow.Sizable = false;

	static HX::DockSpaceProfile dock;
	dock.AvailableRect = {0, 0, 1600, 900};
	dock.LeftRatio = 0.18f;
	dock.RightRatio = 0.30f;
	dock.BottomRatio = 0.24f;
	dock.TopRatio = 0.0f;

	static HX::TreeViewProfile sceneProfile;
	sceneProfile.Size = {270, 650};
	sceneProfile.RowHeight = 24;
	sceneProfile.MultiSelect = true;

	static HX::ViewportProfile viewport;
	viewport.Size = {760, 610};

	static HX::TableProfile assetTable;
	assetTable.Size = {900, 170};
	assetTable.RowHeight = 24;
	assetTable.Resizable = true;
	assetTable.MultiSelect = true;
	assetTable.Columns = {
		{HXStr("Name"), 220},
		{HXStr("Type"), 110},
		{HXStr("Size"), 90},
		{HXStr("Path"), 460}
	};

	static std::vector<HX::PropertyItem> inspector = {
		{HXStr("Name"), HXStr("Main Camera"), false, 0.0f, 0, HX::PropertyType::String},
		{HXStr("Enabled"), HXStr(""), true, 0.0f, 0, HX::PropertyType::Bool},
		{HXStr("Exposure"), HXStr(""), false, 1.0f, 0, HX::PropertyType::Float},
		{HXStr("Render Path"), HXStr("Deferred"), false, 0.0f, 0, HX::PropertyType::Enum,
			{HXStr("Forward"), HXStr("Deferred"), HXStr("Path Traced")}}
	};
	static HX::PropertyGridProfile inspectorProfile;
	inspectorProfile.Size = {420, 260};

	while (true) {
		cleardevice();
		HX::HXBegin();

		ExMessage msg{};
		while (peekmessage(&msg)) {
			HX::PushMessage(HX::GetHXMessage(&msg));
		}

		HX::SetThemeMode(dimTheme ? HX::HXThemeMode::ModernDim : HX::HXThemeMode::ModernDark);

		HX::Window(HXStr("HiEasyX Forge - Modern Engine Prototype"), mainWindow);

		HX::BeginMenuBar();
		if (HX::BeginMenu(HXStr("File"))) {
			if (HX::MenuItem(HXStr("New Scene"))) status = HXStr("New scene created");
			if (HX::MenuItem(HXStr("Save Scene"))) status = HXStr("Scene saved");
			HX::EndMenu();
		}
		if (HX::BeginMenu(HXStr("Project"))) {
			if (HX::MenuItem(HXStr("Build"))) status = HXStr("Build queued");
			if (HX::MenuItem(HXStr("Package"))) status = HXStr("Package queued");
			HX::EndMenu();
		}
		if (HX::BeginMenu(HXStr("Theme"))) {
			if (HX::MenuItem(HXStr("Modern Dark"), !dimTheme)) dimTheme = false;
			if (HX::MenuItem(HXStr("Modern Dim"), dimTheme)) dimTheme = true;
			HX::EndMenu();
		}
		HX::EndMenuBar();

		HX::BeginDockSpace(HXStr("engine_dock"), dock);

		if (HX::BeginDockSlot(HXStr("engine_dock"), HX::HXDockSlot::Left, HXStr("Hierarchy"))) {
			HX::Text(HXStr("Scene Hierarchy"));
			HX::Separator();
			HX::TreeView(HXStr("scene_tree"), sceneTree, sceneProfile);
			HX::EndDockSlot();
		}

		if (HX::BeginDockSlot(HXStr("engine_dock"), HX::HXDockSlot::Center, HXStr("Scene"))) {
			static HX::ButtonProfile playButton;
			if (HX::Button(playing ? HXStr("Stop") : HXStr("Play"), playButton)) {
				playing = !playing;
				status = playing ? HXStr("Play mode entered") : HXStr("Edit mode resumed");
			}
			static HX::SliderProfile1f exposureSlider;
			exposureSlider.MinValue = 0.1f;
			exposureSlider.MaxValue = 2.0f;
			HX::Slider1f(HXStr("Exposure"), exposure, exposureSlider);
			if (HX::BeginViewport(viewport)) {
				auto *painter = HX::CurrentPainter();
				auto size = painter->GetSize();
				DrawSceneViewport(painter, size.X, size.Y, playing);
				HX::EndViewport(viewport);
			}
			HX::EndDockSlot();
		}

		if (HX::BeginDockSlot(HXStr("engine_dock"), HX::HXDockSlot::Right, HXStr("Inspector"))) {
			HX::Text(HXStr("Inspector"));
			HX::Separator();
			HX::PropertyGrid(HXStr("engine_inspector"), inspector, inspectorProfile);
			HX::Separator();
			static HX::SliderProfile1f speedSlider;
			speedSlider.MinValue = 0.0f;
			speedSlider.MaxValue = 20.0f;
			HX::Slider1f(HXStr("Camera Speed"), cameraSpeed, speedSlider);
			HX::EndDockSlot();
		}

		if (HX::BeginDockSlot(HXStr("engine_dock"), HX::HXDockSlot::Right, HXStr("Material Graph"))) {
			if (HX::BeginBlueprint(HXStr("engine_material_graph"), blueprint)) {
				HX::EndBlueprint();
			}
			HX::EndDockSlot();
		}

		if (HX::BeginDockSlot(HXStr("engine_dock"), HX::HXDockSlot::Bottom, HXStr("Assets"))) {
			HX::TableBegin(HXStr("engine_assets"), assetTable);
			const HXString rows[][4] = {
				{HXStr("hero.fbx"), HXStr("Mesh"), HXStr("2.4 MB"), HXStr("Assets/Meshes/hero.fbx")},
				{HXStr("mat_hero.mat"), HXStr("Material"), HXStr("4 KB"), HXStr("Assets/Materials/mat_hero.mat")},
				{HXStr("albedo.png"), HXStr("Texture"), HXStr("1.8 MB"), HXStr("Assets/Textures/albedo.png")},
				{HXStr("MainLevel.scene"), HXStr("Scene"), HXStr("28 KB"), HXStr("Assets/Scenes/MainLevel.scene")}
			};
			for (int i = 0; i < 4; ++i) {
				if (HX::TableRow(i)) {
					HX::TableCell(rows[i][0]);
					HX::TableCell(rows[i][1]);
					HX::TableCell(rows[i][2]);
					HX::TableCell(rows[i][3]);
				}
			}
			HX::TableEnd();
			HX::EndDockSlot();
		}

		if (HX::BeginDockSlot(HXStr("engine_dock"), HX::HXDockSlot::Bottom, HXStr("Console"))) {
			HX::Text(HXStr("[Info] ") + status);
			HX::Text(HXStr("[Render] Frame graph compiled"));
			HX::Text(HXStr("[Assets] 4 assets indexed"));
			HX::EndDockSlot();
		}

		HX::EndDockSpace(HXStr("engine_dock"), dock);

		HX::End();
		HX::Render();
		FlushBatchDraw();

		G_Rotation += playing ? 0.035f : 0.012f;
		Sleep(1);
	}
}
