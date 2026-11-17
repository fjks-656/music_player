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
 * \file ModernUI.cpp
 * \brief Modern UI theme showcase
 */


#include <graphics.h>
#include <include/hex.h>
#include <include/hex_modal.h>
#include <include/impl/EasyX/hex_impl_easyx.h>

#undef max
#undef min

int main() {
	initgraph(1400, 900);
	BeginBatchDraw();

	HX::EnableEasyXWindowEnhance();
	HX::HXInitForEasyX();
	HX::SetBuffer(HX::GetHXBuffer(GetWorkingImage()));
	HX::ApplyModernTheme(HX::HXThemeMode::ModernDark);

	static int themeIndex = 0;
	static float sliderValue = 50.0f;
	static int sliderInt = 30;
	static bool checkA = true;
	static bool checkB = false;
	static HXString inputText = HXStr("Hello Modern UI");
	static float progress = 0.65f;
	static bool modalOpen = false;

	while (true) {
		HX::HXBegin();

		// Theme switcher shortcuts
		for (auto &msg : HX::GetContext().MessageQuery) {
			if (msg.KeyPressed) {
				if (msg.KeyCode == '1') { themeIndex = 0; HX::ApplyModernTheme(HX::HXThemeMode::ModernDark); }
				if (msg.KeyCode == '2') { themeIndex = 1; HX::ApplyModernTheme(HX::HXThemeMode::ModernDim); }
				if (msg.KeyCode == '3') { themeIndex = 2; HX::ApplyModernTheme(HX::HXThemeMode::ModernLight); }
			}
		}

		// Main showcase window
		HX::WindowProfile wp;
		wp.Size = {1350, 850};
		wp.Position = {25, 25};
		wp.TitleBarHeight = 40;
		HX::Window(HXStr("HiEasyX Modern UI"), wp);
		HX::Text(HXStr("Press 1=Dark  2=Dim  3=Light"));

		HX::SetControlGap(24);
		HX::SetBaseLine(24);

		// Theme buttons
		HX::ButtonProfile bp;
		bp.FontSize = 13;
		if (HX::Button(HXStr("Modern Dark"), bp)) {
			themeIndex = 0;
			HX::ApplyModernTheme(HX::HXThemeMode::ModernDark);
		}
		if (HX::Button(HXStr("Modern Dim"), bp)) {
			themeIndex = 1;
			HX::ApplyModernTheme(HX::HXThemeMode::ModernDim);
		}
		if (HX::Button(HXStr("Modern Light"), bp)) {
			themeIndex = 2;
			HX::ApplyModernTheme(HX::HXThemeMode::ModernLight);
		}

		HX::SetControlGap(24);
		HX::Text(HXStr(""));

		// Sliders
		HX::SliderProfile1f sp1;
		sp1.Width = 300;
		sp1.FontSize = 13;
		HX::Slider1f(HXStr("Opacity"), sliderValue, sp1);

		HX::SliderProfile1i sp2;
		sp2.Width = 300;
		sp2.FontSize = 13;
		sp2.MinValue = 0;
		sp2.MaxValue = 100;
		HX::Slider1i(HXStr("Count"), sliderInt, sp2);

		HX::SetControlGap(24);
		HX::Text(HXStr(""));

		// Checkboxes
		HX::CheckboxProfile cp;
		cp.FontSize = 13;
		cp.Checked = checkA;
		HX::Checkbox(HXStr("Enable shadows"), cp);
		checkA = cp.Checked;

		HX::CheckboxProfile cp2;
		cp2.FontSize = 13;
		cp2.Checked = checkB;
		HX::Checkbox(HXStr("Auto-save"), cp2);
		checkB = cp2.Checked;

		HX::SetControlGap(24);
		HX::Text(HXStr(""));

		// Text input
		HX::TextInputProfile tip;
		tip.Size = {320, 36};
		tip.FontSize = 13;
		tip.Text = inputText;
		HX::TextInput(tip);
		inputText = tip.Text;

		HX::SetControlGap(24);
		HX::Text(HXStr(""));

		// Progress
		HX::ProgressBarProfile pp;
		pp.FontSize = 14;
		pp.Height = 8;
		HX::ProgressBar(HXStr("Loading"), progress, {300, 8}, pp);

		HX::SetControlGap(24);
		HX::Text(HXStr(""));

		// Modal trigger
		HX::ButtonProfile modalBtn;
		modalBtn.FontSize = 13;
		if (HX::Button(HXStr("Open Modal"), modalBtn)) {
			modalOpen = true;
			HX::OpenModal(HXStr("confirm"));
		}

		HX::End();

		// Modal
		if (modalOpen) {
			HX::ModalProfile mp;
			mp.Size = {400, 200};
			mp.Title = HXStr("Confirm Action");
			mp.CloseOnClickOutside = true;
			if (HX::BeginModal(HXStr("confirm"), mp)) {
				HX::Text(HXStr("Are you sure you want to proceed?"));
				HX::SetControlGap(16);
				HX::ButtonProfile yesBtn;
				yesBtn.FontSize = 14;
				if (HX::Button(HXStr("Yes"), yesBtn)) {
					modalOpen = false;
					HX::CloseModal(HXStr("confirm"));
				}
				HX::ButtonProfile noBtn;
				noBtn.FontSize = 14;
				if (HX::Button(HXStr("No"), noBtn)) {
					modalOpen = false;
					HX::CloseModal(HXStr("confirm"));
				}
				HX::EndModal();
			} else {
				modalOpen = false;
			}
		}

		HX::Render();
		FlushBatchDraw();
	}

	return 0;
}
