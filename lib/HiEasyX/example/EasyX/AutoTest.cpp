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
 * \file AutoTest.cpp
 * \brief Automated smoke test suite
 */


#include <include/hex.h>
#include <include/impl/EasyX/hex_impl_easyx.h>

#include <iostream>
#include <fstream>
#include <cassert>
#include <cwchar>

// ------------------------------------------------------------------
// Helpers for injecting synthetic messages
// ------------------------------------------------------------------
static void InjectMousePress(int x, int y) {
	HXMessage msg{};
	msg.MouseAction      = true;
	msg.MouseLeftPressed = true;
	msg.MouseX           = x;
	msg.MouseY           = y;
	HX::GetContext().MessageQuery.push_back(msg);
}

static void InjectMouseRelease(int x, int y) {
	HXMessage msg{};
	msg.MouseAction      = true;
	msg.MouseLeftRelease = true;
	msg.MouseX           = x;
	msg.MouseY           = y;
	HX::GetContext().MessageQuery.push_back(msg);
}

static void InjectMouseClick(int x, int y) {
	InjectMousePress(x, y);
	InjectMouseRelease(x, y);
}

static void InjectChar(wchar_t ch) {
	HXMessage msg{};
	msg.InputChar = true;
	msg.Char      = ch;
	HX::GetContext().MessageQuery.push_back(msg);
}

static void InjectKeyDown(int vk) {
	HXMessage msg{};
	msg.KeyPressed = true;
	msg.KeyCode    = vk;
	HX::GetContext().MessageQuery.push_back(msg);
}

// ------------------------------------------------------------------
// Screenshot verification (BMP must exist and have non-zero size)
// ------------------------------------------------------------------
static bool VerifyScreenshotExists(const wchar_t *path) {
	std::ifstream file(path, std::ios::binary | std::ios::ate);
	if (!file.is_open()) {
		return false;
	}
	auto size = file.tellg();
	file.close();
	return size > 0;
}

// ------------------------------------------------------------------
// Main automated test
// ------------------------------------------------------------------
int main() {
	initgraph(640, 480);
	BeginBatchDraw();

	HX::HXInitForEasyX();
	HX::ApplyModernTheme();
	HX::SetBuffer(GetWorkingImage());
	setbkcolor(RGB(28, 28, 30));

	HX::WindowProfile windowProfile;
	windowProfile.Size     = {600, 400};
	windowProfile.Position = {20, 20};

	static HX::TextInputProfile textInputProfile;
	textInputProfile.Size = {400, 80};

	static HX::ButtonProfile buttonProfile;
	buttonProfile.Size = {120, 40};

	static HX::CheckboxProfile checkboxProfile;

	int  passCount    = 0;
	int  failCount    = 0;
	auto assertOrFail = [&](bool condition, const wchar_t *desc) {
		if (condition) {
			++passCount;
			std::wcout << L"[PASS] " << desc << std::endl;
		} else {
			++failCount;
			std::wcout << L"[FAIL] " << desc << std::endl;
		}
	};

	// ================================================================
	// Frame 1: Mouse click inside text input => focus should be true
	// ================================================================
	cleardevice();
	HX::HXBegin();
	InjectMouseClick(80, 100);  // inside text-input area (window at 20,20 + baseline 40)
	HX::Window(HXStr("自动化测试"), windowProfile);
	HX::TextInput(textInputProfile);
	HX::End();
	HX::Render();
	FlushBatchDraw();

	assertOrFail(textInputProfile.OnFocus, L"TextInput gains focus after mouse click");

	// ================================================================
	// Frame 2: Type 'H' => text should contain 'H'
	// ================================================================
	cleardevice();
	HX::HXBegin();
	InjectChar(L'H');
	HX::Window(HXStr("自动化测试"), windowProfile);
	HX::TextInput(textInputProfile);
	HX::End();
	HX::Render();
	FlushBatchDraw();

	assertOrFail(textInputProfile.Text.find(L'H') != HXString::npos,
	             L"TextInput contains 'H' after typing");

	// ================================================================
	// Frame 3: Type 'i' => text should contain 'Hi'
	// ================================================================
	cleardevice();
	HX::HXBegin();
	InjectChar(L'i');
	HX::Window(HXStr("自动化测试"), windowProfile);
	HX::TextInput(textInputProfile);
	HX::End();
	HX::Render();
	FlushBatchDraw();

	assertOrFail(textInputProfile.Text.find(L"Hi") != HXString::npos,
	             L"TextInput contains 'Hi' after second char");

	// ================================================================
	// Frame 4: Click outside => focus should be lost
	// ================================================================
	cleardevice();
	HX::HXBegin();
	InjectMouseClick(10, 10);  // outside text input (outside window area)
	HX::Window(HXStr("自动化测试"), windowProfile);
	HX::TextInput(textInputProfile);
	HX::End();
	HX::Render();
	FlushBatchDraw();

	assertOrFail(!textInputProfile.OnFocus, L"TextInput loses focus after clicking outside");

	// ================================================================
	// Frame 5: Button hover / click simulation
	// ================================================================
	cleardevice();
	HX::HXBegin();
	InjectMouseClick(80, 80);   // inside button area
	HX::Window(HXStr("自动化测试"), windowProfile);
	HX::Button(HXStr("测试按钮"), buttonProfile);
	HX::End();
	HX::Render();
	FlushBatchDraw();

	assertOrFail(buttonProfile.OnPressed || buttonProfile.OnHover,
	             L"Button receives mouse interaction");

	// ================================================================
	// Frame 6: Checkbox toggle
	// ================================================================
	cleardevice();
	HX::HXBegin();
	InjectMouseClick(80, 80);   // inside checkbox area
	HX::Window(HXStr("自动化测试"), windowProfile);
	HX::Checkbox(HXStr("测试复选框"), checkboxProfile);
	HX::End();
	HX::Render();
	FlushBatchDraw();

	assertOrFail(checkboxProfile.Checked, L"Checkbox toggles on after click");

	// ================================================================
	// Screenshot test: save current frame and verify file non-empty
	// ================================================================
	const wchar_t *shotPath = L"autotest_result.bmp";
	saveimage(shotPath);
	assertOrFail(VerifyScreenshotExists(shotPath),
	             L"Screenshot saved and non-empty");

	// ================================================================
	// Summary
	// ================================================================
	std::wcout << L"\n========== AutoTest Summary ==========" << std::endl;
	std::wcout << L"Passed: " << passCount << std::endl;
	std::wcout << L"Failed: " << failCount << std::endl;
	std::wcout << L"======================================" << std::endl;

	closegraph();
	return failCount > 0 ? 1 : 0;
}
