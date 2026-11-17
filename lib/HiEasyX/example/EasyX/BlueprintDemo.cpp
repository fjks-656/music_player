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
 * \file BlueprintDemo.cpp
 * \brief Blueprint Canvas interaction demo
 */


#include <include/hex.h>
#include <include/hex_blueprint.h>
#include <include/impl/EasyX/hex_impl_easyx.h>
#include <cmath>

int main() {
	initgraph(1280, 720);
	BeginBatchDraw();
	HX::HXInitForEasyX();
	HX::ApplyModernTheme();
	HX::SetBuffer(GetWorkingImage());

	static HX::HXNodeGraph graph;
	if (graph.Nodes.empty()) {
		graph.Nodes.push_back(HX::HXNode{
			HXStr("n1"), HXStr("Add Float"), HXStr(""), HX::HXNodeCategory::Math, {100, 100}, {0, 0},
			{
				HX::HXNodePin{HXStr("n1.in.a"), HXStr("A"), HX::HXPinType::Float, HX::HXPinDirection::Input, HXStr("0"), false},
				HX::HXNodePin{HXStr("n1.in.b"), HXStr("B"), HX::HXPinType::Float, HX::HXPinDirection::Input, HXStr("0"), false}
			},
			{
				HX::HXNodePin{HXStr("n1.out"), HXStr("Result"), HX::HXPinType::Float, HX::HXPinDirection::Output, HXStr(""), false}
			},
			{}, false
		});

		graph.Nodes.push_back(HX::HXNode{
			HXStr("n2"), HXStr("Print"), HXStr(""), HX::HXNodeCategory::Function, {400, 150}, {0, 0},
			{
				HX::HXNodePin{HXStr("n2.in"), HXStr("Value"), HX::HXPinType::Float, HX::HXPinDirection::Input, HXStr(""), false}
			},
			{
				HX::HXNodePin{HXStr("n2.out"), HXStr("Flow"), HX::HXPinType::Flow, HX::HXPinDirection::Output, HXStr(""), false}
			},
			{}, false
		});

		graph.Nodes.push_back(HX::HXNode{
			HXStr("n3"), HXStr("Branch"), HXStr(""), HX::HXNodeCategory::FlowControl, {400, 300}, {0, 0},
			{
				HX::HXNodePin{HXStr("n3.in.flow"), HXStr("In"), HX::HXPinType::Flow, HX::HXPinDirection::Input, HXStr(""), false},
				HX::HXNodePin{HXStr("n3.in.cond"), HXStr("Condition"), HX::HXPinType::Bool, HX::HXPinDirection::Input, HXStr(""), false}
			},
			{
				HX::HXNodePin{HXStr("n3.out.true"), HXStr("True"), HX::HXPinType::Flow, HX::HXPinDirection::Output, HXStr(""), false},
				HX::HXNodePin{HXStr("n3.out.false"), HXStr("False"), HX::HXPinType::Flow, HX::HXPinDirection::Output, HXStr(""), false}
			},
			{}, false
		});

		graph.Nodes.push_back(HX::HXNode{
			HXStr("n4"), HXStr("Multiply"), HXStr(""), HX::HXNodeCategory::Math, {100, 300}, {0, 0},
			{
				HX::HXNodePin{HXStr("n4.in.a"), HXStr("A"), HX::HXPinType::Float, HX::HXPinDirection::Input, HXStr("1"), false},
				HX::HXNodePin{HXStr("n4.in.b"), HXStr("B"), HX::HXPinType::Float, HX::HXPinDirection::Input, HXStr("1"), false}
			},
			{
				HX::HXNodePin{HXStr("n4.out"), HXStr("Result"), HX::HXPinType::Float, HX::HXPinDirection::Output, HXStr(""), false}
			},
			{}, false
		});

		graph.Links.push_back(HX::HXNodeLink{HXStr("n1.out"), HXStr("n2.in")});
	}

	static HX::BlueprintProfile bp{};
	bp.Graph = &graph;

	while (true) {
		cleardevice();
		HX::HXBegin();
		ExMessage msg;
		while (peekmessage(&msg)) {
			HX::PushMessage(HX::GetHXMessage(&msg));
		}

		static HX::WindowProfile winProfile;
		winProfile.Size = {1280, 720};
		winProfile.Position = {0, 0};
		HX::Window(HXStr("Blueprint Canvas — LeftClick=Select/Drag, Ctrl+Click=Multi, PinDrag=Link, Del=Delete, RightDrag=Pan, Wheel=Zoom"), winProfile);

		if (HX::BeginBlueprint(HXStr("bp1"), bp)) {
			HX::EndBlueprint();
		}

		HX::End();
		HX::Render();
		FlushBatchDraw();
		Sleep(1);
	}

	return 0;
}
