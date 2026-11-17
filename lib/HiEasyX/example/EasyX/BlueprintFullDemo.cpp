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
 * \file BlueprintFullDemo.cpp
 * \brief Blueprint execution demo with Branch and Variable nodes
 */


#include <include/hex.h>
#include <include/hex_blueprint.h>
#include <include/hex_dockspace.h>
#include <include/hex_text_input.h>
#include <include/impl/EasyX/hex_impl_easyx.h>

#include <cmath>
#include <vector>

static int		G_IdCounter = 0;
static HXString MakeId(const HXString &base) {
	return base + HXStr("_") + std::to_wstring(++G_IdCounter);
}

static HX::HXNodePin MakePin(const HXString &base, const HXString &label, HX::HXPinType type, HX::HXPinDirection dir,
							 const HXString &defVal = HXStr("")) {
	return HX::HXNodePin{MakeId(base), label, type, dir, defVal, false};
}

static HX::HXNode MakeStartNode(HXPoint pos) {
	HX::HXNode n;
	n.Id	   = MakeId(HXStr("start"));
	n.Title	   = HXStr("Start");
	n.TypeName = HXStr("Start");
	n.Category = HX::HXNodeCategory::Event;
	n.Position = pos;
	n.Outputs.push_back(MakePin(HXStr("out"), HXStr("Out"), HX::HXPinType::Flow, HX::HXPinDirection::Output));
	return n;
}

// ------------------------------------------------------------------
// Build the demo graph using library factory API
// ------------------------------------------------------------------

static void BuildDemoGraph(HX::HXNodeGraph &graph) {
	if (!graph.Nodes.empty())
		return;

	auto nStart				= MakeStartNode({50, 300});
	auto nVarRes			= HX::MakeBlueprintNode(HXStr("Variable"), {250, 120});
	nVarRes.Title			= HXStr("Result");
	nVarRes.Values[0].Value = HXStr("Result");
	auto nVarN				= HX::MakeBlueprintNode(HXStr("Variable"), {250, 520});
	nVarN.Title				= HXStr("N");
	nVarN.Values[0].Value	= HXStr("N");
	auto nSetRes			= HX::MakeBlueprintNode(HXStr("Set Variable"), {450, 180});
	auto nSetN				= HX::MakeBlueprintNode(HXStr("Set Variable"), {450, 420});
	auto nFloat1			= HX::MakeBlueprintNode(HXStr("Float"), {450, 260});
	{
		wchar_t buf[32];
		swprintf(buf, 32, L"%.2f", 1.0f);
		nFloat1.Values[0].Value = HXString(buf);
	}
	auto nFloat5 = HX::MakeBlueprintNode(HXStr("Float"), {450, 500});
	{
		wchar_t buf[32];
		swprintf(buf, 32, L"%.2f", 5.0f);
		nFloat5.Values[0].Value = HXString(buf);
	}
	auto nGetN				= HX::MakeBlueprintNode(HXStr("Get Variable"), {650, 360});
	auto nGt				= HX::MakeBlueprintNode(HXStr("Greater Than"), {850, 360});
	auto nBranch			= HX::MakeBlueprintNode(HXStr("Branch"), {1050, 300});
	auto nForLoop			= HX::MakeBlueprintNode(HXStr("ForLoop"), {1300, 180});
	auto nInt1				= HX::MakeBlueprintNode(HXStr("Int"), {1300, 320});
	nInt1.Values[0].Value	= HXStr("1");
	auto nInt6				= HX::MakeBlueprintNode(HXStr("Int"), {1300, 420});
	nInt6.Values[0].Value	= HXStr("6"); // exclusive end -> loop 1..5
	auto nGetRes1			= HX::MakeBlueprintNode(HXStr("Get Variable"), {1550, 120});
	auto nI2F				= HX::MakeBlueprintNode(HXStr("Int to Float"), {1550, 220});
	auto nMult				= HX::MakeBlueprintNode(HXStr("Multiply"), {1800, 170});
	auto nSetRes2			= HX::MakeBlueprintNode(HXStr("Set Variable"), {2050, 170});
	auto nGetRes2			= HX::MakeBlueprintNode(HXStr("Get Variable"), {1800, 320});
	auto nF2S				= HX::MakeBlueprintNode(HXStr("Float to String"), {2050, 320});
	auto nPrint				= HX::MakeBlueprintNode(HXStr("Print"), {2300, 220});
	auto nErrStr			= HX::MakeBlueprintNode(HXStr("String"), {1300, 520});
	nErrStr.Values[0].Value = HXStr("N must be positive");
	auto	 nPrintErr		= HX::MakeBlueprintNode(HXStr("Print"), {1550, 520});

	// IDs
	HXString startOut		= nStart.Outputs[0].Id;

	HXString varResRef		= nVarRes.Outputs[0].Id;
	HXString varNRef		= nVarN.Outputs[0].Id;

	HXString setResIn		= nSetRes.Inputs[0].Id;
	HXString setResTarget	= nSetRes.Inputs[1].Id;
	HXString setResVal		= nSetRes.Inputs[2].Id;
	HXString setResOut		= nSetRes.Outputs[0].Id;

	HXString setNIn			= nSetN.Inputs[0].Id;
	HXString setNTarget		= nSetN.Inputs[1].Id;
	HXString setNVal		= nSetN.Inputs[2].Id;
	HXString setNOut		= nSetN.Outputs[0].Id;

	HXString float1Out		= nFloat1.Outputs[0].Id;
	HXString float5Out		= nFloat5.Outputs[0].Id;

	HXString getNTarget		= nGetN.Inputs[0].Id;
	HXString getNOut		= nGetN.Outputs[0].Id;

	HXString gtA			= nGt.Inputs[0].Id;
	HXString gtB			= nGt.Inputs[1].Id;
	HXString gtOut			= nGt.Outputs[0].Id;

	HXString branchIn		= nBranch.Inputs[0].Id;
	HXString branchCond		= nBranch.Inputs[1].Id;
	HXString branchTrue		= nBranch.Outputs[0].Id;
	HXString branchFalse	= nBranch.Outputs[1].Id;

	HXString forIn			= nForLoop.Inputs[0].Id;
	HXString forStart		= nForLoop.Inputs[1].Id;
	HXString forEnd			= nForLoop.Inputs[2].Id;
	HXString forLoop		= nForLoop.Outputs[0].Id;
	HXString forIdx			= nForLoop.Outputs[1].Id;
	HXString forDone		= nForLoop.Outputs[2].Id;

	HXString int1Out		= nInt1.Outputs[0].Id;
	HXString int6Out		= nInt6.Outputs[0].Id;

	HXString getRes1Target	= nGetRes1.Inputs[0].Id;
	HXString getRes1Out		= nGetRes1.Outputs[0].Id;

	HXString i2fIn			= nI2F.Inputs[0].Id;
	HXString i2fOut			= nI2F.Outputs[0].Id;

	HXString multA			= nMult.Inputs[0].Id;
	HXString multB			= nMult.Inputs[1].Id;
	HXString multOut		= nMult.Outputs[0].Id;

	HXString setRes2In		= nSetRes2.Inputs[0].Id;
	HXString setRes2Target	= nSetRes2.Inputs[1].Id;
	HXString setRes2Val		= nSetRes2.Inputs[2].Id;

	HXString getRes2Target	= nGetRes2.Inputs[0].Id;
	HXString getRes2Out		= nGetRes2.Outputs[0].Id;

	HXString f2sIn			= nF2S.Inputs[0].Id;
	HXString f2sOut			= nF2S.Outputs[0].Id;

	HXString printIn		= nPrint.Inputs[0].Id;
	HXString printMsg		= nPrint.Inputs[1].Id;

	HXString errStrOut		= nErrStr.Outputs[0].Id;
	HXString printErrIn		= nPrintErr.Inputs[0].Id;
	HXString printErrMsg	= nPrintErr.Inputs[1].Id;

	// Push nodes
	graph.Nodes.push_back(std::move(nStart));
	graph.Nodes.push_back(std::move(nVarRes));
	graph.Nodes.push_back(std::move(nVarN));
	graph.Nodes.push_back(std::move(nSetRes));
	graph.Nodes.push_back(std::move(nSetN));
	graph.Nodes.push_back(std::move(nFloat1));
	graph.Nodes.push_back(std::move(nFloat5));
	graph.Nodes.push_back(std::move(nGetN));
	graph.Nodes.push_back(std::move(nGt));
	graph.Nodes.push_back(std::move(nBranch));
	graph.Nodes.push_back(std::move(nForLoop));
	graph.Nodes.push_back(std::move(nInt1));
	graph.Nodes.push_back(std::move(nInt6));
	graph.Nodes.push_back(std::move(nGetRes1));
	graph.Nodes.push_back(std::move(nI2F));
	graph.Nodes.push_back(std::move(nMult));
	graph.Nodes.push_back(std::move(nSetRes2));
	graph.Nodes.push_back(std::move(nGetRes2));
	graph.Nodes.push_back(std::move(nF2S));
	graph.Nodes.push_back(std::move(nPrint));
	graph.Nodes.push_back(std::move(nErrStr));
	graph.Nodes.push_back(std::move(nPrintErr));

	// Control flow
	graph.Links.push_back(HX::HXNodeLink{startOut, setResIn});
	graph.Links.push_back(HX::HXNodeLink{setResOut, setNIn});
	graph.Links.push_back(HX::HXNodeLink{setNOut, branchIn});
	graph.Links.push_back(HX::HXNodeLink{branchTrue, forIn});
	graph.Links.push_back(HX::HXNodeLink{forLoop, setRes2In});
	graph.Links.push_back(HX::HXNodeLink{forDone, printIn});
	graph.Links.push_back(HX::HXNodeLink{branchFalse, printErrIn});

	// Data flow
	graph.Links.push_back(HX::HXNodeLink{varResRef, setResTarget});
	graph.Links.push_back(HX::HXNodeLink{float1Out, setResVal});
	graph.Links.push_back(HX::HXNodeLink{varNRef, setNTarget});
	graph.Links.push_back(HX::HXNodeLink{float5Out, setNVal});
	graph.Links.push_back(HX::HXNodeLink{varNRef, getNTarget});
	graph.Links.push_back(HX::HXNodeLink{getNOut, gtA});
	graph.Links.push_back(HX::HXNodeLink{gtOut, branchCond});
	graph.Links.push_back(HX::HXNodeLink{int1Out, forStart});
	graph.Links.push_back(HX::HXNodeLink{int6Out, forEnd});
	graph.Links.push_back(HX::HXNodeLink{varResRef, getRes1Target});
	graph.Links.push_back(HX::HXNodeLink{getRes1Out, multA});
	graph.Links.push_back(HX::HXNodeLink{forIdx, i2fIn});
	graph.Links.push_back(HX::HXNodeLink{i2fOut, multB});
	graph.Links.push_back(HX::HXNodeLink{multOut, setRes2Val});
	graph.Links.push_back(HX::HXNodeLink{varResRef, setRes2Target});
	graph.Links.push_back(HX::HXNodeLink{varResRef, getRes2Target});
	graph.Links.push_back(HX::HXNodeLink{getRes2Out, f2sIn});
	graph.Links.push_back(HX::HXNodeLink{f2sOut, printMsg});
	graph.Links.push_back(HX::HXNodeLink{errStrOut, printErrMsg});
}

// ------------------------------------------------------------------
// Register custom nodes (user extension demo)
// ------------------------------------------------------------------

static void RegisterCustomNodes() {
	// 1. Register a custom data node: Abs (absolute value)
	HX::RegisterBlueprintDataNode(HXStr("Abs"),
								  [](HX::HXNodeGraph *g, HX::HXNode &node, const HXString &outPinId,
									 HX::HXBlueprintRuntime &runtime) -> HX::HXBlueprintValue {
									  HX::HXBlueprintValue result;
									  result.Type = HX::HXPinType::Float;
									  if (!node.Inputs.empty()) {
										  auto val		 = HX::EvaluateBlueprintPin(g, node.Inputs[0].Id, runtime);
										  result.AsFloat = std::abs(val.AsFloat);
									  }
									  return result;
								  });

	// 2. Register its UI template so it appears in the context menu
	HX::HXBlueprintNodeTemplate tmpl;
	tmpl.Category	  = HXStr("Custom");
	tmpl.Title		  = HXStr("Abs");
	tmpl.TypeName	  = HXStr("Abs");
	tmpl.NodeCategory = HX::HXNodeCategory::Math;
	tmpl.DefaultSize  = {160, 70};
	tmpl.Inputs.push_back(HX::HXNodePin{HXStr("abs.in"), HXStr("Value"), HX::HXPinType::Float,
										HX::HXPinDirection::Input, HXStr("0"), false});
	tmpl.Outputs.push_back(HX::HXNodePin{HXStr("abs.out"), HXStr("Result"), HX::HXPinType::Float,
										 HX::HXPinDirection::Output, HXStr(""), false});
	HX::RegisterBlueprintNodeTemplate(tmpl);
}

// ------------------------------------------------------------------
// Main
// ------------------------------------------------------------------

int main() {
	initgraph(1280, 720);
	BeginBatchDraw();
	HX::HXInitForEasyX();
	HX::ApplyModernTheme();
	HX::SetBuffer(GetWorkingImage());

	RegisterCustomNodes();

	static HX::HXNodeGraph graph;
	BuildDemoGraph(graph);

	// Add a small custom-node test chain next to the factorial graph
	// Start2 -> Print( Abs(-3.14) )
	{
		auto nStart2 = MakeStartNode({50, 600});
		auto nNeg	 = HX::MakeBlueprintNode(HXStr("Float"), {250, 650});
		{
			wchar_t buf[32];
			swprintf(buf, 32, L"%.2f", -3.14f);
			nNeg.Values[0].Value = HXString(buf);
		}
		auto nAbs	  = HX::HXNode{};
		nAbs.Id		  = MakeId(HXStr("abs"));
		nAbs.Title	  = HXStr("Abs");
		nAbs.TypeName = HXStr("Abs");
		nAbs.Category = HX::HXNodeCategory::Math;
		nAbs.Position = {450, 600};
		nAbs.Inputs.push_back(
			MakePin(HXStr("abs.in"), HXStr("Value"), HX::HXPinType::Float, HX::HXPinDirection::Input, HXStr("0")));
		nAbs.Outputs.push_back(
			MakePin(HXStr("abs.out"), HXStr("Result"), HX::HXPinType::Float, HX::HXPinDirection::Output));
		auto	 nPrintAbs	 = HX::MakeBlueprintNode(HXStr("Print"), {700, 600});

		HXString start2Out	 = nStart2.Outputs[0].Id;
		HXString negOut		 = nNeg.Outputs[0].Id;
		HXString absIn		 = nAbs.Inputs[0].Id;
		HXString absOut		 = nAbs.Outputs[0].Id;
		HXString printAbsIn	 = nPrintAbs.Inputs[0].Id;
		HXString printAbsMsg = nPrintAbs.Inputs[1].Id;

		graph.Nodes.push_back(std::move(nStart2));
		graph.Nodes.push_back(std::move(nNeg));
		graph.Nodes.push_back(std::move(nAbs));
		graph.Nodes.push_back(std::move(nPrintAbs));

		graph.Links.push_back(HX::HXNodeLink{start2Out, printAbsIn});
		graph.Links.push_back(HX::HXNodeLink{negOut, absIn});
		graph.Links.push_back(HX::HXNodeLink{absOut, printAbsMsg});
	}

	static HX::BlueprintProfile bp{};
	bp.Graph = &graph;

	static HX::HXBlueprintRuntime runtime;
	static HXString				  executionLog = HXStr("(Click Run to execute)");

	while (true) {
		cleardevice();
		HX::HXBegin();

		ExMessage msg;
		while (peekmessage(&msg)) {
			HX::PushMessage(HX::GetHXMessage(&msg));
		}

		static HX::WindowProfile winProfile;
		winProfile.Size		= {1280, 720};
		winProfile.Position = {0, 0};
		HX::Window(HXStr("Blueprint Full Demo — Factorial with Branch & Variable Nodes"), winProfile);

		HX::DockSpaceProfile dsp{};
		dsp.AvailableRect = HXRect{0, 0, 1280, 720};
		dsp.LeftRatio	  = 0.0f;
		dsp.RightRatio	  = 0.28f;
		HX::BeginDockSpace(HXStr("main"), dsp);

		if (HX::BeginDockSlot(HXStr("main"), HX::HXDockSlot::Center, HXStr("Graph"))) {
			if (HX::BeginBlueprint(HXStr("bp1"), bp)) {
				HX::EndBlueprint();
			}
			HX::EndDockSlot();
		}

		if (HX::BeginDockSlot(HXStr("main"), HX::HXDockSlot::Right, HXStr("Execution"))) {
			static HX::TextInputProfile logProfile;
			logProfile.ReadOnly = true;
			logProfile.Size		= {330, 520};
			logProfile.Text		= executionLog;
			HX::TextInput(logProfile);

			HX::ButtonProfile runBtn;
			if (HX::Button(HXStr("Run Graph"), runBtn)) {
				HX::ExecuteBlueprint(&graph, runtime);
				executionLog = runtime.Log;
			}

			HX::ButtonProfile clearBtn;
			if (HX::Button(HXStr("Clear Log"), clearBtn)) {
				executionLog = HXStr("(Click Run to execute)");
			}

			HX::ButtonProfile saveBtn;
			if (HX::Button(HXStr("Save Graph"), saveBtn)) {
				HX::SaveBlueprint(graph, bp.Zoom, bp.Offset, HXStr("demo_graph.bp"));
				executionLog = HXStr("Graph saved to demo_graph.bp\n") + executionLog;
			}

			HX::ButtonProfile loadBtn;
			if (HX::Button(HXStr("Load Graph"), loadBtn)) {
				if (HX::LoadBlueprint(graph, bp.Zoom, bp.Offset, HXStr("demo_graph.bp"))) {
					executionLog = HXStr("Graph loaded from demo_graph.bp\n") + executionLog;
				} else {
					executionLog = HXStr("Failed to load demo_graph.bp\n") + executionLog;
				}
			}

			HX::EndDockSlot();
		}

		HX::EndDockSpace(HXStr("main"), dsp);

		HX::End();
		HX::Render();
		FlushBatchDraw();
		Sleep(1);
	}

	return 0;
}
