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
 * \file Animation.cpp
 * \brief Demonstration of the HiEasyX animation system
 */

#include <graphics.h>
#include <include/hex.h>
#include <include/impl/EasyX/hex_impl_easyx.h>

#include <array>
#include <string>

int main() {
	initgraph(1280, 720);
	BeginBatchDraw();

	HX::EnableEasyXWindowEnhance();
	HX::HXInitForEasyX();
	HX::ApplyModernTheme();
	setbkcolor(RGB(28, 28, 30));
	if (!HX::Wined()) {
		printf("HX error : %ls!\n", HX::GetLastError().c_str());
		return -1;
	}

	HX::SetBuffer(HX::GetHXBuffer(GetWorkingImage()));

	// Window profile
	HX::WindowProfile windowProfile;
	windowProfile.Size = {1200, 700};
	windowProfile.Position = {40, 10};

	// Animation demo state
	static bool  animating = false;
	static float deltaMs   = 16.0f;

	// 1) Float animation: moving a slider value smoothly
	static HX::HXAnimationFloat sliderAnim;
	sliderAnim.Start = 0.0f;
	sliderAnim.End = 100.0f;
	sliderAnim.DurationMs = 800.0f;
	sliderAnim.Ease = HX::HXEaseType::EaseOutElastic;

	// 2) Color animation: background pulse
	static HX::HXAnimationColor colorAnim;
	colorAnim.Start = HXColor{32, 50, 77, 255};
	colorAnim.End   = HXColor{66, 149, 249, 255};
	colorAnim.DurationMs = 1200.0f;
	colorAnim.Ease = HX::HXEaseType::EaseInOutSine;
	colorAnim.Loop = true;
	colorAnim.PingPong = true;

	// 3) Point animation: orbiting icon
	static HX::HXAnimationPoint orbitAnim;
	orbitAnim.Start = HXPoint{100, 100};
	orbitAnim.End   = HXPoint{300, 100};
	orbitAnim.DurationMs = 1000.0f;
	orbitAnim.Ease = HX::HXEaseType::EaseInOutCubic;
	orbitAnim.Loop = true;
	orbitAnim.PingPong = true;

	// 4) Rect animation: expanding panel
	static HX::HXAnimationRect panelAnim;
	panelAnim.Start = HXRect{0, 0, 50, 50};
	panelAnim.End   = HXRect{0, 0, 300, 200};
	panelAnim.DurationMs = 500.0f;
	panelAnim.Ease = HX::HXEaseType::EaseOutBack;

	std::array<const wchar_t *, 28> easeNames = {
		L"Linear",
		L"EaseInQuad", L"EaseOutQuad", L"EaseInOutQuad",
		L"EaseInCubic", L"EaseOutCubic", L"EaseInOutCubic",
		L"EaseInQuart", L"EaseOutQuart", L"EaseInOutQuart",
		L"EaseInSine", L"EaseOutSine", L"EaseInOutSine",
		L"EaseInCirc", L"EaseOutCirc", L"EaseInOutCirc",
		L"EaseInExpo", L"EaseOutExpo", L"EaseInOutExpo",
		L"EaseInBack", L"EaseOutBack", L"EaseInOutBack",
		L"EaseInElastic", L"EaseOutElastic", L"EaseInOutElastic",
		L"EaseInBounce", L"EaseOutBounce", L"EaseInOutBounce"
	};

	static int selectedEase = 1; // EaseOutQuad

	while (true) {
		cleardevice();

		HX::HXBegin();

		ExMessage message{};
		while (peekmessage(&message)) {
			HX::PushMessage(HX::GetHXMessage(&message));
		}

		HX::Window(HXStr("动画系统演示"), windowProfile);

		// --- Section: Easing selector ---
		HX::Text(HXStr("选择缓动曲线:"));
		static HX::DropdownProfile easeDropdown;
		easeDropdown.Items.clear();
		for (auto name : easeNames) {
			easeDropdown.Items.push_back(HX::Item{HXString(name)});
		}
		HX::Dropdown(easeDropdown);
		if (easeDropdown.SelectingItem >= 0) {
			selectedEase = static_cast<int>(easeDropdown.SelectingItem);
		}

		HX::BeginSameLine();
		static HX::ButtonProfile playBtn;
		if (HX::Button(HXStr("播放"), playBtn)) {
			animating = true;
			sliderAnim.Ease = static_cast<HX::HXEaseType>(selectedEase);
			HX::ResetAnimation(sliderAnim);
			HX::StartAnimation(sliderAnim);
		}
		static HX::ButtonProfile resetBtn;
		if (HX::Button(HXStr("重置"), resetBtn)) {
			animating = false;
			HX::ResetAnimation(sliderAnim);
		}
		HX::EndSameLine();

		// --- Demo 1: Animated slider ---
		float currentValue = HX::Animate(sliderAnim, deltaMs);
		static float sliderValue = 0.0f;
		sliderValue = currentValue;
		static HX::SliderProfile1f valueSlider;
		valueSlider.MinValue = 0.0f;
		valueSlider.MaxValue = 100.0f;
		HX::Slider1f(HXStr("弹性插值"), sliderValue, valueSlider);

		// --- Demo 2: Color pulse ---
		HXColor pulseColor = HX::Animate(colorAnim, deltaMs);
		HX::TextProfile pulseLabel;
		pulseLabel.Color = pulseColor;
		pulseLabel.Height = 24;
		HX::Text(HXStr("颜色呼吸动画 (Loop + PingPong)"), pulseLabel);

		// --- Demo 3: Orbiting point ---
		HXPoint orbitPos = HX::Animate(orbitAnim, deltaMs);
		HX::Text(HXStr("轨道位置: ") + ToHXString(orbitPos.X) + HXStr(", ") + ToHXString(orbitPos.Y));

		// --- Demo 4: Expanding rect ---
		static HX::ButtonProfile expandBtn;
		if (HX::Button(HXStr("展开/收起面板"), expandBtn)) {
			std::swap(panelAnim.Start, panelAnim.End);
			HX::ResetAnimation(panelAnim);
			HX::StartAnimation(panelAnim);
		}
		HXRect panelRect = HX::Animate(panelAnim, deltaMs);
		HX::Text(HXStr("面板尺寸: ") + ToHXString(panelRect.Right - panelRect.Left)
		         + HXStr(" x ") + ToHXString(panelRect.Bottom - panelRect.Top));

		// --- Animation status ---
		HX::Text(HXStr("---"));
		HX::Text(HXString(HXStr("Slider 动画状态: "))
		         + (HX::IsAnimationRunning(sliderAnim) ? HXString(HXStr("运行中")) : HXString(HXStr("已停止"))));
		HX::Text(HXString(HXStr("Color 动画状态: "))
		         + (HX::IsAnimationRunning(colorAnim) ? HXString(HXStr("运行中")) : HXString(HXStr("已停止"))));

		HX::End();
		HX::Render();

		FlushBatchDraw();
		Sleep(16);
	}

	EndBatchDraw();
	closegraph();
	return 0;
}
