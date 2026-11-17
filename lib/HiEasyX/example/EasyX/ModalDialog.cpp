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
 * \file ModalDialog.cpp
 * \brief Demonstration of modal dialogs
 */

#include <graphics.h>
#include <include/hex.h>
#include <include/impl/EasyX/hex_impl_easyx.h>

int main() {
	initgraph(1280, 720);
	BeginBatchDraw();

	HX::EnableEasyXWindowEnhance();
	HX::HXInitForEasyX();
	HX::ApplyModernTheme();
	if (!HX::Wined()) {
		printf("HX error : %ls!\n", HX::GetLastError().c_str());
		return -1;
	}

	HX::SetBuffer(HX::GetHXBuffer(GetWorkingImage()));
	setbkcolor(RGB(28, 28, 30));

	HX::WindowProfile windowProfile;
	windowProfile.Size = {1200, 700};
	windowProfile.Position = {40, 10};

	static HX::ModalProfile confirmModal;
	confirmModal.Size = {360, 180};
	confirmModal.Title = HXStr("确认操作");
	confirmModal.CloseOnClickOutside = true;
	confirmModal.CloseButton = true;

	static HX::ModalProfile settingsModal;
	settingsModal.Size = {500, 400};
	settingsModal.Title = HXStr("设置");
	settingsModal.CloseOnClickOutside = true;
	settingsModal.CloseButton = true;

	static HXString statusText = HXStr("点击按钮打开模态对话框");
	static float sliderValue = 50.0f;
	static bool checkValue = false;

	while (true) {
		cleardevice();

		HX::HXBegin();

		ExMessage message{};
		while (peekmessage(&message)) {
			HX::PushMessage(HX::GetHXMessage(&message));
		}

		HX::Window(HXStr("模态对话框演示"), windowProfile);

		HX::Text(HXStr("状态: ") + statusText);

		HX::BeginSameLine();
		static HX::ButtonProfile openConfirmBtn;
		if (HX::Button(HXStr("打开确认对话框"), openConfirmBtn)) {
			HX::OpenModal(HXStr("confirm"));
		}

		static HX::ButtonProfile openSettingsBtn;
		if (HX::Button(HXStr("打开设置对话框"), openSettingsBtn)) {
			HX::OpenModal(HXStr("settings"));
		}
		HX::EndSameLine();

		// Some background controls to demonstrate message blocking
		static HX::SliderProfile1f bgSlider;
		bgSlider.MinValue = 0.0f;
		bgSlider.MaxValue = 100.0f;
		HX::Slider1f(HXStr("背景滑块（模态时不可操作）"), sliderValue, bgSlider);

		static HX::CheckboxProfile bgCheck;
		HX::Checkbox(HXStr("背景复选框（模态时不可操作）"), bgCheck);

		// --- Confirm Modal ---
		if (HX::BeginModal(HXStr("confirm"), confirmModal)) {
			HX::Text(HXStr("你确定要执行此操作吗？"));
			HX::Text(HXStr("此操作不可撤销。"));

			HX::BeginSameLine();
			static HX::ButtonProfile okBtn;
			if (HX::Button(HXStr("确定"), okBtn)) {
				statusText = HXStr("操作已确认！");
				HX::CloseModal(HXStr("confirm"));
			}

			static HX::ButtonProfile cancelBtn;
			if (HX::Button(HXStr("取消"), cancelBtn)) {
				statusText = HXStr("操作已取消。");
				HX::CloseModal(HXStr("confirm"));
			}
			HX::EndSameLine();

			HX::EndModal();
		}

		// --- Settings Modal ---
		if (HX::BeginModal(HXStr("settings"), settingsModal)) {
			HX::Text(HXStr("音量"));
			static float volume = 80.0f;
			static HX::SliderProfile1f volumeSlider;
			volumeSlider.MinValue = 0.0f;
			volumeSlider.MaxValue = 100.0f;
			HX::Slider1f(HXStr(""), volume, volumeSlider);

			HX::Text(HXStr("画质"));
			static HX::DropdownProfile qualityDropdown;
			qualityDropdown.Items = {
				HX::Item{HXStr("低")},
				HX::Item{HXStr("中")},
				HX::Item{HXStr("高")},
				HX::Item{HXStr("极高")}
			};
			HX::Dropdown(qualityDropdown);

			static HX::ButtonProfile saveBtn;
			if (HX::Button(HXStr("保存并关闭"), saveBtn)) {
				statusText = HXStr("设置已保存。");
				HX::CloseModal(HXStr("settings"));
			}

			HX::EndModal();
		}

		HX::End();
		HX::Render();

		FlushBatchDraw();
		Sleep(16);
	}

	EndBatchDraw();
	closegraph();
	return 0;
}
