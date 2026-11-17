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
 * \file Horizontal.cpp
 * \brief Horizontal layout demo
 */

#include <include/hex.h>
#include <include/hex_container.h>
#include <include/impl/EasyX/hex_impl_easyx.h>

int main() {
	initgraph(640, 480);
	BeginBatchDraw();
	HX::HXInitForEasyX();
	HX::ApplyModernTheme();
	HX::SetBuffer(GetWorkingImage());
	setbkcolor(RGB(28, 28, 30));

	HX::WindowProfile wp;
	wp.Size = {600, 440};
	wp.Position = {20, 20};
	static HX::ButtonProfile b1, b2, b3;
	int frames = 0;
	while (frames < 60) {
		cleardevice();
		HX::HXBegin();
		ExMessage msg{};
		while (peekmessage(&msg)) HX::PushMessage(HX::GetHXMessage(&msg));
		HX::Window(HXStr("Horizontal Test"), wp);
		HX::BeginHorizontal();
		HX::Button(HXStr("A"), b1);
		HX::Spacer({10, 0});
		HX::Button(HXStr("B"), b2);
		HX::Button(HXStr("C"), b3);
		HX::EndHorizontal();
		HX::Separator();
		HX::Text(HXStr("After horizontal row"));
		HX::End();
		HX::Render();
		FlushBatchDraw();
		Sleep(1);
		++frames;
	}
	return 0;
}
