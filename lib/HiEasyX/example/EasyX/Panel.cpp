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
 * \file Panel.cpp
 * \brief Panel container demo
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
	static HX::PanelProfile p1;
	p1.Size = {250, 150};
	p1.BackgroundColor = {40, 40, 45, 255};
	p1.BorderColor = {100, 100, 110, 255};
	p1.ClipContent = true;

	static HX::PanelProfile p2;
	p2.Size = {250, 150};
	p2.BackgroundColor = {45, 40, 40, 255};
	p2.BorderColor = {110, 100, 100, 255};

	int frames = 0;
	while (frames < 60) {
		cleardevice();
		HX::HXBegin();
		ExMessage msg{};
		while (peekmessage(&msg)) HX::PushMessage(HX::GetHXMessage(&msg));
		HX::Window(HXStr("Panel Test"), wp);
		if (HX::BeginPanel(HXStr("P1"), p1)) {
			HX::Text(HXStr("Panel 1 content"));
			HX::EndPanel(p1);
		}
		if (HX::BeginPanel(HXStr("P2"), p2)) {
			HX::Text(HXStr("Panel 2 content"));
			HX::EndPanel(p2);
		}
		HX::End();
		HX::Render();
		FlushBatchDraw();
		Sleep(1);
		++frames;
	}
	return 0;
}
