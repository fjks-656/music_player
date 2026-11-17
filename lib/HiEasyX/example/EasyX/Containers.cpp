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
 * \file Containers.cpp
 * \brief Demonstrates Panel, Group, Horizontal layout, Separator, Spacer
 */

#include <include/hex.h>
#include <include/hex_container.h>
#include <include/impl/EasyX/hex_impl_easyx.h>

int main() {
	initgraph(800, 600);
	BeginBatchDraw();

	HX::HXInitForEasyX();
	HX::ApplyModernTheme();
	HX::SetBuffer(GetWorkingImage());

	setbkcolor(RGB(28, 28, 30));

	HX::WindowProfile windowProfile;
	windowProfile.Size     = {760, 560};
	windowProfile.Position = {20, 20};

	static HX::ButtonProfile buttonProfile;
	static HX::SliderProfile1f sliderProfile{ .MinValue = 0.f, .MaxValue = 100.f };
	static float sliderValue = 50.f;
	static HX::CheckboxProfile check1;
	static HX::CheckboxProfile check2;

	while (true) {
		cleardevice();

		HX::HXBegin();

		ExMessage message{};
		while (peekmessage(&message)) {
			HX::PushMessage(HX::GetHXMessage(&message));
		}

		HX::Window(HXStr("Container Demo"), windowProfile);

		// Horizontal row of buttons
		HX::BeginHorizontal();
		if (HX::Button(HXStr("Button A"), buttonProfile)) {
			sliderValue = 0;
		}
		HX::Spacer({10, 0});
		if (HX::Button(HXStr("Button B"), buttonProfile)) {
			sliderValue = 50;
		}
		if (HX::Button(HXStr("Button C"), buttonProfile)) {
			sliderValue = 100;
		}
		HX::EndHorizontal();

		HX::Separator();

		// A Group with vertical content
		static HX::GroupProfile groupProfile;
		if (HX::BeginGroup(HXStr("Settings Group"), groupProfile)) {
			HX::Text(HXStr("This is inside a Group container."));
			HX::Slider1f(HXStr("Value"), sliderValue, sliderProfile);
			HX::Checkbox(HXStr("Enable Feature 1"), check1);
			HX::Checkbox(HXStr("Enable Feature 2"), check2);
			HX::EndGroup(groupProfile);
		}

		HX::Separator();

		// Two Panels side-by-side using Horizontal layout
		HX::BeginHorizontal();
		{
			static HX::PanelProfile panel1;
			panel1.Size               = {350, 200};
			panel1.BackgroundColor    = HXColor{40, 40, 45, 255};
			panel1.BorderColor        = HXColor{100, 100, 110, 255};
			panel1.ClipContent        = true;
			if (HX::BeginPanel(HXStr("PanelLeft"), panel1)) {
				HX::Text(HXStr("Panel with clipped content."));
				HX::Text(HXStr("Line 2 inside panel."));
				HX::Text(HXStr("Line 3 inside panel."));
				HX::EndPanel(panel1);
			}
		}
		HX::Spacer({20, 0});
		{
			static HX::PanelProfile panel2;
			panel2.Size               = {350, 200};
			panel2.BackgroundColor    = HXColor{45, 40, 40, 255};
			panel2.BorderColor        = HXColor{110, 100, 100, 255};
			if (HX::BeginPanel(HXStr("PanelRight"), panel2)) {
				HX::Text(HXStr("Another panel."));
				static HX::ButtonProfile innerBtn;
				HX::Button(HXStr("Inner Button"), innerBtn);
				HX::EndPanel(panel2);
			}
		}
		HX::EndHorizontal();

		HX::End();
		HX::Render();

		FlushBatchDraw();
		Sleep(1);
	}

	return 0;
}
