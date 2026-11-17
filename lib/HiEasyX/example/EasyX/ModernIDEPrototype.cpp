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
 * \file ModernIDEPrototype.cpp
 * \brief Modern IDE workspace demo
 */


#include <graphics.h>

#include <include/hex.h>
#include <include/hex_popup.h>
#include <include/impl/EasyX/hex_impl_easyx.h>

#include <algorithm>
#include <map>
#include <vector>

#undef max
#undef min

static std::vector<HX::HXTreeNode> MakeProjectTree() {
	return {
		{HXStr("workspace"), true, false, {
			{HXStr("src"), true, false, {
				{HXStr("main.cpp"), false, true, {}},
				{HXStr("renderer.cpp"), false, false, {}},
				{HXStr("ui_shell.cpp"), false, false, {}},
				{HXStr("shader_compiler.cpp"), false, false, {}},
				{HXStr("physics_engine.cpp"), false, false, {}},
				{HXStr("audio_mixer.cpp"), false, false, {}},
				{HXStr("network_client.cpp"), false, false, {}},
				{HXStr("asset_loader.cpp"), false, false, {}}
			}},
			{HXStr("include"), true, false, {
				{HXStr("app.h"), false, false, {}},
				{HXStr("theme.h"), false, false, {}},
				{HXStr("renderer.h"), false, false, {}},
				{HXStr("physics.h"), false, false, {}},
				{HXStr("audio.h"), false, false, {}}
			}},
			{HXStr("assets"), true, false, {
				{HXStr("icons"), true, false, {}},
				{HXStr("fonts"), true, false, {}},
				{HXStr("textures"), true, false, {}}
			}},
			{HXStr("CMakeLists.txt"), false, false, {}}
		}}
	};
}

int main() {
	initgraph(1600, 900);
	BeginBatchDraw();

	HX::EnableEasyXWindowEnhance();
	HX::HXInitForEasyX();
	HX::SetBuffer(HX::GetHXBuffer(GetWorkingImage()));
	HX::SetThemeMode(HX::HXThemeMode::ModernDark);

	static bool dimTheme = false;
	static HXString status = HXStr("Ready");
	static HXString activeFile = HXStr("main.cpp");
	static std::vector<HXString> openFiles = {HXStr("main.cpp")};

	static auto projectTree = MakeProjectTree();
	static HX::TextEditorProfile editorProfile;
	editorProfile.Size = {-1, -1};
	editorProfile.ShowLineNumbers = true;
	editorProfile.ScrollbarSize = 12;
	static auto fileBuffers = []() {
		std::map<HXString, std::vector<HXString>> files;
		files[HXStr("main.cpp")] = {
			HXStr("#include <hieasyx.h>"),
			HXStr("#include \"app.h\""),
			HXStr(""),
			HXStr("int main() {"),
			HXStr("    auto app = CreateApplication(\"HiEasyX Studio\");"),
			HXStr("    app.SetTheme(HX::HXThemeMode::ModernDark);"),
			HXStr("    app.RegisterPanel(\"Explorer\", PanelRole::Left);"),
			HXStr("    app.RegisterPanel(\"Inspector\", PanelRole::Right);"),
			HXStr("    app.RegisterPanel(\"Problems\", PanelRole::Bottom);"),
			HXStr("    app.Run();"),
			HXStr("    return 0;"),
			HXStr("}")
		};
		files[HXStr("renderer.cpp")] = {
			HXStr("#include \"renderer.h\""),
			HXStr(""),
			HXStr("void Renderer::DrawFrame(Scene& scene) {"),
			HXStr("    BeginFrame();"),
			HXStr("    DrawGrid(scene.Camera);"),
			HXStr("    DrawSelection(scene.Selection);"),
			HXStr("    DrawGizmos(scene.Camera, scene.Selection);"),
			HXStr("    EndFrame();"),
			HXStr("}"),
			HXStr(""),
			HXStr("void Renderer::DrawLongPipelineNameForHorizontalScrollInspection() {"),
			HXStr("    auto command = BuildDeferredLightingPassWithCascadedShadowMapsAndEditorSelectionOverlay();"),
			HXStr("    Submit(command);"),
			HXStr("}")
		};
		files[HXStr("ui_shell.cpp")] = {
			HXStr("#include \"ui_shell.h\""),
			HXStr(""),
			HXStr("void UIShell::Build() {"),
			HXStr("    BuildMainMenu();"),
			HXStr("    BuildProjectExplorer();"),
			HXStr("    BuildCentralEditor();"),
			HXStr("    BuildInspector();"),
			HXStr("    BuildProblems();"),
			HXStr("}")
		};
		for (int i = 10; i <= 92; ++i) {
			files[HXStr("ui_shell.cpp")].push_back(HXStr("    // editor workspace layout row ") + std::to_wstring(i));
		}
		files[HXStr("app.h")] = {
			HXStr("#pragma once"),
			HXStr(""),
			HXStr("class Application {"),
			HXStr("public:"),
			HXStr("    void SetTheme(int mode);"),
			HXStr("    void RegisterPanel(const wchar_t* name, int role);"),
			HXStr("    void Run();"),
			HXStr("};")
		};
		files[HXStr("theme.h")] = {
			HXStr("#pragma once"),
			HXStr(""),
			HXStr("namespace Theme {"),
			HXStr("    constexpr int Surface0 = 0x0E1116;"),
			HXStr("    constexpr int Surface1 = 0x12171E;"),
			HXStr("    constexpr int Surface2 = 0x19202A;"),
			HXStr("    constexpr int Accent = 0x58D2F5;"),
			HXStr("    constexpr int Text = 0xECF1F8;"),
			HXStr("    constexpr int Muted = 0x94A3B8;"),
			HXStr("    constexpr int Warning = 0xF6C177;"),
			HXStr("    constexpr int Success = 0x8BD17C;"),
			HXStr("    constexpr bool ModernDim = true;"),
			HXStr("}")
		};
		files[HXStr("shader_compiler.cpp")] = {
			HXStr("#include \"shader_compiler.h\""),
			HXStr(""),
			HXStr("void ShaderCompiler::CompileAll() {"),
			HXStr("    for (auto &shader : shaders) {"),
			HXStr("        Compile(shader);"),
			HXStr("    }"),
			HXStr("}")
		};
		files[HXStr("physics_engine.cpp")] = {
			HXStr("#include \"physics.h\""),
			HXStr(""),
			HXStr("void PhysicsEngine::Step(float dt) {"),
			HXStr("    world.Step(dt);"),
			HXStr("    SyncTransforms();"),
			HXStr("}")
		};
		files[HXStr("audio_mixer.cpp")] = {
			HXStr("#include \"audio.h\""),
			HXStr(""),
			HXStr("void AudioMixer::PlaySound(const char* name) {"),
			HXStr("    auto clip = LoadClip(name);"),
			HXStr("    channels[0].Play(clip);"),
			HXStr("}")
		};
		files[HXStr("network_client.cpp")] = {
			HXStr("#include \"network.h\""),
			HXStr(""),
			HXStr("void NetworkClient::Connect(const char* host) {"),
			HXStr("    socket.Connect(host, 8080);"),
			HXStr("    handshake.Send();"),
			HXStr("}")
		};
		files[HXStr("asset_loader.cpp")] = {
			HXStr("#include \"asset_loader.h\""),
			HXStr(""),
			HXStr("void AssetLoader::LoadScene(const char* path) {"),
			HXStr("    auto json = ReadFile(path);"),
			HXStr("    ParseEntities(json);"),
			HXStr("}")
		};
		files[HXStr("renderer.h")] = {
			HXStr("#pragma once"),
			HXStr(""),
			HXStr("class Renderer {"),
			HXStr("public:"),
			HXStr("    void DrawFrame();"),
			HXStr("    void Submit(const Command& cmd);"),
			HXStr("};"),
		};
		files[HXStr("physics.h")] = {
			HXStr("#pragma once"),
			HXStr(""),
			HXStr("class PhysicsEngine {"),
			HXStr("public:"),
			HXStr("    void Step(float dt);"),
			HXStr("    void SyncTransforms();"),
			HXStr("};"),
		};
		files[HXStr("audio.h")] = {
			HXStr("#pragma once"),
			HXStr(""),
			HXStr("class AudioMixer {"),
			HXStr("public:"),
			HXStr("    void PlaySound(const char* name);"),
			HXStr("};"),
		};
		files[HXStr("CMakeLists.txt")] = {
			HXStr("cmake_minimum_required(VERSION 3.26)"),
			HXStr("project(HiEasyXStudio)"),
			HXStr("add_executable(studio src/main.cpp src/renderer.cpp src/ui_shell.cpp)")
		};
		return files;
	}();
	auto openFile = [&](const HXString &file, int line) {
		auto it = fileBuffers.find(file);
		if (it == fileBuffers.end()) {
			status = HXStr("No editor buffer for ") + file;
			return;
		}
		openFiles.erase(std::remove(openFiles.begin(), openFiles.end(), file), openFiles.end());
		openFiles.push_back(file);
		activeFile = file;
		HX::SetDockSlotActivePanel(HXStr("ide_dock"), HX::HXDockSlot::Center, file);
		editorProfile.JumpToLine = std::max(0, line);
		editorProfile.JumpToColumn = 0;
		status = HXStr("Opened ") + file;
	};

	static HX::WindowProfile mainWindow;
	mainWindow.Size = {1600, 900};
	mainWindow.Position = {0, 0};
	mainWindow.Movable = false;
	mainWindow.Sizable = false;

	static HX::DockSpaceProfile dock;
	dock.AvailableRect = {0, 0, 1600, 900};
	dock.LeftRatio = 0.18f;
	dock.RightRatio = 0.22f;
	dock.BottomRatio = 0.24f;
	dock.TopRatio = 0.0f;

	static HX::TreeViewProfile projectProfile;
	projectProfile.Size = {270, 660};
	projectProfile.RowHeight = 24;
	projectProfile.MultiSelect = true;

	static HX::TableProfile problemsTable;
	problemsTable.Size = {1240, 180};
	problemsTable.RowHeight = 24;
	problemsTable.MultiSelect = true;
	problemsTable.Resizable = true;
	problemsTable.Columns = {
		{HXStr("Severity"), 90},
		{HXStr("File"), 160},
		{HXStr("Line"), 60},
		{HXStr("Message"), 520}
	};

	static std::vector<HX::PropertyItem> props = {
		{HXStr("Project"), HXStr("HiEasyX Studio"), false, 0.0f, 0, HX::PropertyType::String},
		{HXStr("Auto Save"), HXStr(""), true, 0.0f, 0, HX::PropertyType::Bool},
		{HXStr("Font Size"), HXStr(""), false, 18.0f, 0, HX::PropertyType::Float},
		{HXStr("Build Config"), HXStr("Debug"), false, 0.0f, 0, HX::PropertyType::Enum,
			{HXStr("Debug"), HXStr("Release"), HXStr("Profile")}}
	};
	static HX::PropertyGridProfile propProfile;
	propProfile.Size = {330, 260};

	static HX::PopupMenuProfile treeMenu;
	treeMenu.Width = 170;
	treeMenu.Items = {
		{HXStr("Open")},
		{HXStr("Reveal in Explorer")},
		{HXStr("Rename")}
	};
	static HXString treeMenuTarget;

	struct ProblemRow {
		HXString Severity;
		HXString File;
		int      Line;
		HXString Message;
	};
	static std::vector<ProblemRow> problems = {
		{HXStr("Info"), HXStr("main.cpp"), 4, HXStr("Application entry point resolved")},
		{HXStr("Hint"), HXStr("theme.h"), 12, HXStr("ModernDim theme available")},
		{HXStr("Warn"), HXStr("ui_shell.cpp"), 88, HXStr("Panel command uses a default handler")}
	};

	while (true) {
		cleardevice();
		HX::HXBegin();

		ExMessage msg{};
		while (peekmessage(&msg)) {
			HX::PushMessage(HX::GetHXMessage(&msg));
		}

		HX::SetThemeMode(dimTheme ? HX::HXThemeMode::ModernDim : HX::HXThemeMode::ModernDark);

		HX::Window(HXStr("HiEasyX Studio"), mainWindow);

		HX::BeginMenuBar();
		if (HX::BeginMenu(HXStr("File"))) {
			if (HX::MenuItem(HXStr("New File"))) status = HXStr("Created new file");
			if (HX::MenuItem(HXStr("Open Workspace"))) status = HXStr("Workspace opened");
			if (HX::MenuItem(HXStr("Save All"))) status = HXStr("Saved all files");
			HX::MenuSeparator();
			HX::MenuItem(HXStr("Exit"));
			HX::EndMenu();
		}
		if (HX::BeginMenu(HXStr("Edit"))) {
			HX::MenuItem(HXStr("Undo"), false, false);
			HX::MenuItem(HXStr("Redo"), false, false);
			HX::MenuSeparator();
			HX::MenuItem(HXStr("Find in Files"));
			HX::EndMenu();
		}
		if (HX::BeginMenu(HXStr("View"))) {
			if (HX::MenuItem(HXStr("Modern Dark"), !dimTheme)) dimTheme = false;
			if (HX::MenuItem(HXStr("Modern Dim"), dimTheme)) dimTheme = true;
			HX::EndMenu();
		}
		if (HX::BeginMenu(HXStr("Run"))) {
			if (HX::MenuItem(HXStr("Build"))) status = HXStr("Build queued");
			if (HX::MenuItem(HXStr("Run Tests"))) status = HXStr("Tests running");
			HX::EndMenu();
		}
		HX::EndMenuBar();

		HX::BeginDockSpace(HXStr("ide_dock"), dock);

		if (HX::BeginDockSlot(HXStr("ide_dock"), HX::HXDockSlot::Left, HXStr("Explorer"), false)) {
			HX::Text(HXStr("Project"));
			HX::Separator();
			HX::TreeView(HXStr("project_tree"), projectTree, projectProfile);
			if (projectProfile.Activated) {
				openFile(projectProfile.ActivatedLabel, 0);
			}
			if (projectProfile.ContextMenuRequested) {
				treeMenuTarget = projectProfile.ContextMenuLabel;
				HX::OpenPopupMenu(treeMenu, projectProfile.ContextMenuPos);
			}
			int treeAction = HX::PopupMenu(treeMenu);
			if (treeAction == 0) {
				openFile(treeMenuTarget, 0);
			} else if (treeAction == 1) {
				status = HXStr("Reveal: ") + treeMenuTarget;
			} else if (treeAction == 2) {
				status = HXStr("Rename queued: ") + treeMenuTarget;
			}
			HX::EndDockSlot();
		}
		if (HX::BeginDockSlot(HXStr("ide_dock"), HX::HXDockSlot::Left, HXStr("Search"), false)) {
			static HX::TextInputProfile search;
			search.Size = {260, 34};
			search.Text = search.Text.empty() ? HXStr("renderer") : search.Text;
			HX::Text(HXStr("Search"));
			HX::TextInput(search);
			HX::Separator();
			HX::Text(HXStr("renderer.cpp"));
			HX::Text(HXStr("ui_shell.cpp"));
			HX::EndDockSlot();
		}

		for (const auto &file : openFiles) {
			if (HX::BeginDockSlot(HXStr("ide_dock"), HX::HXDockSlot::Center, file)) {
				activeFile = file;
				HX::TextEditor(HXStr("editor_") + file, fileBuffers[file], editorProfile);
				HX::EndDockSlot();
			}
		}
		if (openFiles.empty()) {
			if (HX::BeginDockSlot(HXStr("ide_dock"), HX::HXDockSlot::Center, HXStr("Welcome"), false)) {
				HX::Text(HXStr("HiEasyX Studio"));
				HX::Separator();
				HX::Text(HXStr("Open a file from Explorer or click a diagnostic in Problems."));
				static HX::ButtonProfile openEditor;
				if (HX::Button(HXStr("Open main.cpp"), openEditor)) openFile(HXStr("main.cpp"), 0);
				HX::EndDockSlot();
			}
		}

		if (HX::BeginDockSlot(HXStr("ide_dock"), HX::HXDockSlot::Right, HXStr("Inspector"), false)) {
			HX::Text(HXStr("Properties"));
			HX::Separator();
			HX::PropertyGrid(HXStr("ide_props"), props, propProfile);
			HX::EndDockSlot();
		}
		if (HX::BeginDockSlot(HXStr("ide_dock"), HX::HXDockSlot::Right, HXStr("Outline"), false)) {
			HX::Text(HXStr("Outline"));
			HX::Separator();
			HX::Text(HXStr("main()"));
			HX::Text(HXStr("CreateApplication()"));
			HX::Text(HXStr("SetTheme()"));
			HX::EndDockSlot();
		}

		if (HX::BeginDockSlot(HXStr("ide_dock"), HX::HXDockSlot::Bottom, HXStr("Problems"), false)) {
			HX::TableBegin(HXStr("problems"), problemsTable);
			for (int i = 0; i < static_cast<int>(problems.size()); ++i) {
				if (HX::TableRow(i)) {
					HX::TableCell(problems[i].Severity);
					HX::TableCell(problems[i].File);
					HX::TableCell(std::to_wstring(problems[i].Line));
					HX::TableCell(problems[i].Message);
				}
			}
			HX::TableEnd();
			if (problemsTable.ActivatedRow >= 0 && problemsTable.ActivatedRow < static_cast<int>(problems.size())) {
				const auto &problem = problems[problemsTable.ActivatedRow];
				openFile(problem.File, problem.Line - 1);
				status = problem.File + HXStr(":") + std::to_wstring(problem.Line) + HXStr(" - ") + problem.Message;
			}
			HX::EndDockSlot();
		}
		if (HX::BeginDockSlot(HXStr("ide_dock"), HX::HXDockSlot::Bottom, HXStr("Terminal"), false)) {
			HX::Text(HXStr("> cmake --build ."));
			HX::Text(HXStr("[100%] Built target HiEasyXLib"));
			HX::Text(HXStr("> ") + status);
			HX::EndDockSlot();
		}

		HX::EndDockSpace(HXStr("ide_dock"), dock);

		// Handle tab close buttons
		HXString closedFile = HX::GetDockSlotClosedPanel(HXStr("ide_dock"), HX::HXDockSlot::Center);
		if (!closedFile.empty()) {
			auto it = std::find(openFiles.begin(), openFiles.end(), closedFile);
			if (it != openFiles.end()) {
				openFiles.erase(it);
				if (activeFile == closedFile) {
					if (!openFiles.empty()) {
						activeFile = openFiles.back();
						HX::SetDockSlotActivePanel(HXStr("ide_dock"), HX::HXDockSlot::Center, activeFile);
					} else {
						activeFile = HXStr("Welcome");
						HX::SetDockSlotActivePanel(HXStr("ide_dock"), HX::HXDockSlot::Center, HXStr("Welcome"));
					}
				}
			}
		}

		HX::End();
		HX::Render();
		FlushBatchDraw();
		Sleep(1);
	}
}
