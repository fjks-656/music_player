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
 * \file EngineEditorDemo.cpp
 * \brief Engine editor workspace demo
 */


#include <include/hex.h>
#include <include/hex_blueprint.h>
#include <include/hex_dockspace.h>
#include <include/hex_treeview.h>
#include <include/hex_viewport.h>
#include <include/hex_menu.h>
#include <include/hex_animation.h>
#include <include/hex_colorpicker.h>
#include <include/impl/EasyX/hex_impl_easyx.h>

#include <cmath>
#include <vector>

#undef min
#undef max

// ─── 3D scene data for the viewport ──────────────────────────────────────

static float G_CubeAngle = 0.0f;

static void DrawCubeScene(HXBufferPainter *painter, int w, int h) {
	// Simple wireframe cube projected to 2D — dynamically scales to fill viewport
	struct Vec3 { float x, y, z; };
	Vec3 verts[8] = {
		{-1, -1, -1}, {1, -1, -1}, {1, 1, -1}, {-1, 1, -1},
		{-1, -1,  1}, {1, -1,  1}, {1, 1,  1}, {-1, 1,  1}
	};
	int edges[12][2] = {
		{0,1},{1,2},{2,3},{3,0},
		{4,5},{5,6},{6,7},{7,4},
		{0,4},{1,5},{2,6},{3,7}
	};

	float c = std::cos(G_CubeAngle);
	float s = std::sin(G_CubeAngle);

	// First pass: rotate & project all vertices to find exact bounds
	float minX = 1e9f, maxX = -1e9f, minY = 1e9f, maxY = -1e9f;
	Vec3 rot[8];
	for (int i = 0; i < 8; ++i) {
		float x1 = verts[i].x * c - verts[i].z * s;
		float z1 = verts[i].x * s + verts[i].z * c;
		float y1 = verts[i].y;
		float x2 = x1;
		float y2 = y1 * c - z1 * s;
		float z2 = y1 * s + z1 * c;
		rot[i] = {x2, y2, z2};
		float p = 3.0f / (3.0f + z2);
		float px = x2 * p;
		float py = y2 * p;
		if (px < minX) minX = px;
		if (px > maxX) maxX = px;
		if (py < minY) minY = py;
		if (py > maxY) maxY = py;
	}

	// Also sample edge midpoints so diagonal edges touch the border too
	for (auto &e : edges) {
		for (int step = 1; step <= 3; ++step) {
			float t = step / 4.0f;
			float mx = rot[e[0]].x + (rot[e[1]].x - rot[e[0]].x) * t;
			float my = rot[e[0]].y + (rot[e[1]].y - rot[e[0]].y) * t;
			float mz = rot[e[0]].z + (rot[e[1]].z - rot[e[0]].z) * t;
			float p = 3.0f / (3.0f + mz);
			float px = mx * p;
			float py = my * p;
			if (px < minX) minX = px;
			if (px > maxX) maxX = px;
			if (py < minY) minY = py;
			if (py > maxY) maxY = py;
		}
	}

	float rangeX = maxX - minX;
	float rangeY = maxY - minY;
	if (rangeX < 0.001f) rangeX = 1.0f;
	if (rangeY < 0.001f) rangeY = 1.0f;

	// Compute scale & offset so the cube EXACTLY fills the viewport (no blank space)
	float margin = 0.0f;  // user wants zero visible blank
	float availW = w - margin * 2.0f;
	float availH = h - margin * 2.0f;
	float scale = std::min(availW / rangeX, availH / rangeY);
	float cx = margin + (availW - rangeX * scale) * 0.5f - minX * scale;
	float cy = margin + (availH - rangeY * scale) * 0.5f - minY * scale;

	// Second pass: draw
	HXPoint proj[8];
	for (int i = 0; i < 8; ++i) {
		float p = 3.0f / (3.0f + rot[i].z);
		proj[i] = {static_cast<HXGInt>(cx + rot[i].x * p * scale),
		           static_cast<HXGInt>(cy + rot[i].y * p * scale)};
	}

	painter->Begin();
	HXColor lineCol{100, 200, 255, 255};
	for (auto &e : edges) {
		painter->DrawLine(proj[e[0]], proj[e[1]], lineCol);
	}
	painter->End();
}

// ─── Asset tree data ─────────────────────────────────────────────────────

static std::vector<HX::HXTreeNode> BuildAssetTree() {
	return {
		{HXStr("Assets"), true, false, {
			{HXStr("Meshes"), true, false, {
				{HXStr("player.fbx"), false, false, {}},
				{HXStr("enemy.fbx"), false, false, {}},
				{HXStr("terrain.obj"), false, false, {}}
			}},
			{HXStr("Textures"), true, false, {
				{HXStr("diffuse.png"), false, false, {}},
				{HXStr("normal.png"), false, false, {}},
				{HXStr("roughness.png"), false, false, {}}
			}},
			{HXStr("Materials"), true, false, {
				{HXStr("mat_hero.mat"), false, false, {}},
				{HXStr("mat_ground.mat"), false, false, {}}
			}},
			{HXStr("Scripts"), true, false, {
				{HXStr("PlayerController.cs"), false, false, {}},
				{HXStr("GameManager.cs"), false, false, {}}
			}},
			{HXStr("Scenes"), true, false, {
				{HXStr("MainLevel.scene"), false, false, {}},
				{HXStr("Menu.scene"), false, false, {}}
			}}
		}}
	};
}

// ─── Blueprint graph data ────────────────────────────────────────────────

static HX::HXNodeGraph G_MaterialGraph;


static HX::HXNode MakeTextureSampleNode(const HXPoint &pos) {
	return HX::HXNode{
		HX::MakeBlueprintNodeId(HXStr("tex")), HXStr("Texture Sample"), HXStr("\u25A0"), HX::HXNodeCategory::Material, pos, {0, 0},
		{HX::HXNodePin{HXStr(""), HXStr("UV"), HX::HXPinType::Vector, HX::HXPinDirection::Input, HXStr(""), false}},
		{HX::HXNodePin{HXStr(""), HXStr("RGB"), HX::HXPinType::Vector, HX::HXPinDirection::Output, HXStr(""), false},
		 HX::HXNodePin{HXStr(""), HXStr("A"), HX::HXPinType::Float, HX::HXPinDirection::Output, HXStr(""), false}},
		{}, false
	};
}

static HX::HXNode MakeMultiplyNode(const HXPoint &pos) {
	return HX::HXNode{
		HX::MakeBlueprintNodeId(HXStr("mult")), HXStr("Multiply"), HXStr("\u00D7"), HX::HXNodeCategory::Math, pos, {0, 0},
		{
			HX::HXNodePin{HXStr(""), HXStr("A"), HX::HXPinType::Vector, HX::HXPinDirection::Input, HXStr(""), false},
			HX::HXNodePin{HXStr(""), HXStr("B"), HX::HXPinType::Float, HX::HXPinDirection::Input, HXStr("0.5"), false}
		},
		{HX::HXNodePin{HXStr(""), HXStr("Result"), HX::HXPinType::Vector, HX::HXPinDirection::Output, HXStr(""), false}},
		{}, false
	};
}

static HX::HXNode MakeMaterialOutputNode(const HXPoint &pos) {
	return HX::HXNode{
		HX::MakeBlueprintNodeId(HXStr("out")), HXStr("Material Output"), HXStr("\u25B6"), HX::HXNodeCategory::Output, pos, {0, 0},
		{
			HX::HXNodePin{HXStr(""), HXStr("Base Color"), HX::HXPinType::Vector, HX::HXPinDirection::Input, HXStr(""), false},
			HX::HXNodePin{HXStr(""), HXStr("Roughness"), HX::HXPinType::Float, HX::HXPinDirection::Input, HXStr("0.5"), false}
		},
		{}, {}, false
	};
}

static HX::HXNode MakeConstantNode(const HXPoint &pos) {
	return HX::HXNode{
		HX::MakeBlueprintNodeId(HXStr("const")), HXStr("Constant"), HXStr("\u25CF"), HX::HXNodeCategory::Variable, pos, {0, 0},
		{},
		{HX::HXNodePin{HXStr(""), HXStr("Value"), HX::HXPinType::Float, HX::HXPinDirection::Output, HXStr(""), false}},
		{HX::HXNodeValue{HXStr("Value"), HXStr("1.0"), HX::HXPinType::Float}},
		false
	};
}

static void InitMaterialGraph() {
	if (!G_MaterialGraph.Nodes.empty()) return;

	auto tex = MakeTextureSampleNode({50, 80});
	tex.Icon = HXStr("\u25A0");  // ■
	tex.Outputs[0].Id = HXStr("tex.rgb");
	tex.Outputs[1].Id = HXStr("tex.a");
	tex.Inputs[0].Id  = HXStr("tex.uv");

	auto mult = MakeMultiplyNode({350, 80});
	mult.Icon = HXStr("\u00D7");  // ×
	mult.Inputs[0].Id  = HXStr("mult.a");
	mult.Inputs[1].Id  = HXStr("mult.b");
	mult.Outputs[0].Id = HXStr("mult.out");

	auto out = MakeMaterialOutputNode({650, 120});
	out.Icon = HXStr("\u25B6");  // ▶
	out.Inputs[0].Id = HXStr("out.base");
	out.Inputs[1].Id = HXStr("out.rough");

	auto con = MakeConstantNode({350, 250});
	con.Icon = HXStr("\u25CF");  // ●
	con.Outputs[0].Id = HXStr("const.val");

	auto textureNode = HX::HXNode{
		HX::MakeBlueprintNodeId(HXStr("texnode")), HXStr("Texture"), HXStr("\u25A0"), HX::HXNodeCategory::Material, {500, 300}, {0, 0},
		{},
		{HX::HXNodePin{HXStr("tex.out"), HXStr("Texture"), HX::HXPinType::Texture, HX::HXPinDirection::Output, HXStr(""), false}},
		{HX::HXNodeValue{HXStr("Texture"), HXStr("./diffuse.png"), HX::HXPinType::Texture}}, false
	};

	G_MaterialGraph.Nodes.push_back(tex);
	G_MaterialGraph.Nodes.push_back(mult);
	G_MaterialGraph.Nodes.push_back(out);
	G_MaterialGraph.Nodes.push_back(con);
	G_MaterialGraph.Nodes.push_back(textureNode);

	G_MaterialGraph.Links.push_back(HX::HXNodeLink{HXStr("tex.rgb"), HXStr("mult.a")});
	G_MaterialGraph.Links.push_back(HX::HXNodeLink{HXStr("mult.out"), HXStr("out.base")});
	G_MaterialGraph.Links.push_back(HX::HXNodeLink{HXStr("const.val"), HXStr("mult.b")});
}

// ─── Main ────────────────────────────────────────────────────────────────

int main() {
	initgraph(1600, 900);
	BeginBatchDraw();
	HX::HXInitForEasyX();
	HX::ApplyModernTheme();
	HX::SetBuffer(GetWorkingImage());

	InitMaterialGraph();
	static auto assetTree = BuildAssetTree();

	static HX::BlueprintProfile bp{};
	bp.Graph = &G_MaterialGraph;

	static HX::DockSpaceProfile dsp{};
	dsp.AvailableRect = HXRect{0, 0, 1600, 900};
	dsp.LeftRatio   = 0.18f;
	dsp.RightRatio  = 0.25f;
	dsp.BottomRatio = 0.22f;

	static HX::ViewportProfile vp{};
	vp.Size = {0, 0};  // auto-fill dock slot

	static HX::TreeViewProfile tvProfile{};
	tvProfile.RowHeight = 22;
	tvProfile.Size      = {0, 0};  // auto-fill dock slot

	while (true) {
		cleardevice();
		HX::HXBegin();

		ExMessage msg{};
		while (peekmessage(&msg)) {
			HX::PushMessage(HX::GetHXMessage(&msg));
		}

		// ─── Main window ─────────────────────────────────────────────
		static HX::WindowProfile winProfile;
		winProfile.Size     = {1600, 900};
		winProfile.Position = {0, 0};
		winProfile.Movable  = false;
		winProfile.Sizable  = false;
		HX::Window(HXStr("Engine Editor"), winProfile);

		// ─── Menu Bar ────────────────────────────────────────────────
		HX::BeginMenuBar();
		if (HX::BeginMenu(HXStr("File"))) {
			if (HX::MenuItem(HXStr("New Project")))  { }
			if (HX::MenuItem(HXStr("Open")))        { }
			if (HX::MenuItem(HXStr("Save")))        { }
			HX::MenuSeparator();
			if (HX::MenuItem(HXStr("Exit")))        { }
			HX::EndMenu();
		}
		if (HX::BeginMenu(HXStr("Edit"))) {
			if (HX::MenuItem(HXStr("Undo")))        { }
			if (HX::MenuItem(HXStr("Redo")))        { }
			HX::MenuSeparator();
			if (HX::MenuItem(HXStr("Cut")))         { }
			if (HX::MenuItem(HXStr("Copy")))        { }
			if (HX::MenuItem(HXStr("Paste")))       { }
			HX::EndMenu();
		}
		if (HX::BeginMenu(HXStr("View"))) {
			if (HX::MenuItem(HXStr("Scene")))       { }
			if (HX::MenuItem(HXStr("Game")))        { }
			HX::MenuSeparator();
			if (HX::MenuItem(HXStr("Fullscreen")))  { }
			HX::EndMenu();
		}
		if (HX::BeginMenu(HXStr("Build"))) {
			if (HX::MenuItem(HXStr("Build")))       { }
			if (HX::MenuItem(HXStr("Rebuild")))     { }
			HX::MenuSeparator();
			if (HX::MenuItem(HXStr("Build Settings"), false, false)) { }
			HX::EndMenu();
		}
		HX::EndMenuBar();

		// ─── DockSpace ───────────────────────────────────────────────
		HX::BeginDockSpace(HXStr("workspace"), dsp);

		// Left slot — Scene & Layers tabs
		if (HX::BeginDockSlot(HXStr("workspace"), HX::HXDockSlot::Left, HXStr("Scene"))) {
			HX::Text(HXStr("Hierarchy"));
			HX::Separator();
			static float exposure = 0.5f;
			static HX::SliderProfile1f sp{};
			HX::Slider1f(HXStr("Exposure"), exposure, sp);
			static bool bloom = true;
			static HX::CheckboxProfile cp{};
			HX::Checkbox(HXStr("Bloom"), cp);
			bloom = cp.Checked;
			HX::EndDockSlot();
		}
		if (HX::BeginDockSlot(HXStr("workspace"), HX::HXDockSlot::Left, HXStr("Layers"))) {
			HX::Text(HXStr("Layers"));
			HX::Separator();
			static bool vis1 = true, vis2 = true, vis3 = false;
			static HX::CheckboxProfile cp1{}, cp2{}, cp3{};
			cp1.Checked = vis1; HX::Checkbox(HXStr("Player"), cp1); vis1 = cp1.Checked;
			cp2.Checked = vis2; HX::Checkbox(HXStr("Enemies"), cp2); vis2 = cp2.Checked;
			cp3.Checked = vis3; HX::Checkbox(HXStr("UI"), cp3); vis3 = cp3.Checked;
			HX::EndDockSlot();
		}

		// Center slot — 3D Viewport
		if (HX::BeginDockSlot(HXStr("workspace"), HX::HXDockSlot::Center)) {
			if (HX::BeginViewport(vp)) {
				// Clear to dark background
				auto *sub = HX::CurrentPainter();
				sub->Begin();
				sub->Clear(HXColor{21, 22, 23, 255});
				sub->End();

				// Draw 3D scene
				auto vpSize = sub->GetSize();
				DrawCubeScene(sub, vpSize.X, vpSize.Y);

				HX::EndViewport(vp);
			}
			HX::EndDockSlot();
		}

		// Right slot — Material & Inspector tabs
		if (HX::BeginDockSlot(HXStr("workspace"), HX::HXDockSlot::Right, HXStr("Material"))) {
			if (HX::BeginBlueprint(HXStr("material"), bp)) {
				HX::EndBlueprint();
			}
			HX::EndDockSlot();
		}
		if (HX::BeginDockSlot(HXStr("workspace"), HX::HXDockSlot::Right, HXStr("Inspector"))) {
			HX::Text(HXStr("Selected Object"));
			HX::Separator();
			static HX::TextInputProfile tip{};
			static bool tipInit = false;
			if (!tipInit) { tip.Text = L"HeroMesh"; tipInit = true; }
			HX::TextInput(tip);
			HX::Separator();
			static HX::ColorPickerProfile cpProfile{};
			cpProfile.Color = {100, 200, 255, 255};
			HX::ColorPicker(HXStr("obj_color"), cpProfile);
			HX::EndDockSlot();
		}

		// Bottom slot — Asset browser
		if (HX::BeginDockSlot(HXStr("workspace"), HX::HXDockSlot::Bottom)) {
			HX::TreeView(HXStr("assets"), assetTree, tvProfile);
			HX::EndDockSlot();
		}

		HX::EndDockSpace(HXStr("workspace"), dsp);

		// ─── Frame end ───────────────────────────────────────────────
		HX::End();
		HX::Render();
		FlushBatchDraw();

		// Animate cube
		G_CubeAngle += 0.015f;
		Sleep(1);
	}

	return 0;
}
