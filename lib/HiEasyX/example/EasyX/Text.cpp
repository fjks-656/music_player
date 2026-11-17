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
 * \file Text.cpp
 * \brief The example of the usage of text control
 */

#include <include/hex.h>
#include <include/impl/EasyX/hex_impl_easyx.h>

int main() {
	initgraph(1240, 480);

	BeginBatchDraw();

	HX::HXInitForEasyX();
	HX::ApplyModernTheme();
	HX::SetBuffer(GetWorkingImage());

	setbkcolor(RGB(28, 28, 30));

	HX::WindowProfile windowProfile;
	windowProfile.Size = {1200, 400};

	while (true) {
		cleardevice();

		HX::HXBegin();

		ExMessage message{};
		while (peekmessage(&message)) {
			HX::PushMessage(HX::GetHXMessage(&message));
		}

		HX::Window(HXStr("文本框控件示例"), windowProfile);

		HX::BeginSameLine();
		HX::Text(HXStr("普通文本，宽高自动调整"));
		HX::Text(HXStr("普通文本，宽高自动调整"));
		HX::Text(HXStr("普通文本，宽高自动调整"));
		HX::Text(HXStr("普通文本，宽高自动调整"));
		HX::EndSameLine();

		HX::BeginSameLine();
		HX::TextProfile styledFont;
		styledFont.Font.Family = L"SongTi";
		styledFont.Font.Style  = HXFontStyle::Bold;
		styledFont.Height      = 30;

		HX::Text(HXStr("样式文本变体，宽高自动调整"), styledFont);

		styledFont.Height = 20;

		HX::Text(HXStr("样式文本变体，宽高自动调整"), styledFont);
		HX::Text(HXStr("普通文本，宽高自动调整"));
		HX::Text(HXStr("普通文本，宽高自动调整"));
		HX::EndSameLine();

		styledFont.Color = HXColor{ 255, 0, 0, 255 };

		HX::BeginSameLine();

		styledFont.Height = 30;
		HX::Text(HXStr("样式文本变体，宽高自动调整，关闭自动对齐"), styledFont, false);
		styledFont.Height = 20;
		HX::Text(HXStr("样式文本变体，宽高自动调整，关闭自动对齐"), styledFont, false);
		HX::Text(HXStr("普通文本，宽高自动调整，关闭自动对齐"), false);
		HX::Text(HXStr("普通文本，宽高自动调整，关闭自动对齐"), false);
		HX::EndSameLine();

		HX::End();
		HX::Render();

		FlushBatchDraw();

		Sleep(1);
	}

	return 0;
}
