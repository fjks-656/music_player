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
 * \file HelloWorld.cpp
 * \brief The hello world example of HiEasyX
 */

#include <include/hex.h>
#include <include/impl/EasyX/hex_impl_easyx.h>

int main() {
	initgraph(640, 480);

	BeginBatchDraw();

	HX::HXInitForEasyX();
	HX::ApplyModernTheme();
	HX::SetBuffer(GetWorkingImage());

	setbkcolor(RGB(28, 28, 30));

	HX::WindowProfile windowProfile;
	windowProfile.Size     = {400, 250};
	windowProfile.Position = {getwidth() / 2 - windowProfile.Size.X / 2, getheight() / 2 - windowProfile.Size.Y / 2};

	while (true) {
		cleardevice();

		HX::HXBegin();

		ExMessage message{};
		while (peekmessage(&message)) {
			HX::PushMessage(HX::GetHXMessage(&message));
		}

		HX::Window(HXStr("Hello World!"), windowProfile);
		HX::Text(HXStr("Hello HiEasyX!"));

		static int               count = 0;
		static HX::ButtonProfile buttonProfile;
		HX::BeginSameLine();
		if (HX::Button(HXStr("Hello Button"), buttonProfile)) {
			++count;
		}
		HX::Text(HXStr("Count : ") + ToHXString(count));
		HX::EndSameLine();

		static HX::SliderProfile1f sliderProfile{};
		sliderProfile.MinValue = 0;
		sliderProfile.MaxValue = 1;
		static float               value = 0;
		HX::Slider1f(HXStr("Float Slider"), value, sliderProfile);
		static HX::TextInputProfile textInputProfile{ HXStr("这是一个文本输入框"), {windowProfile.Size.X - 10, 70} };

		HX::TextInput(textInputProfile);

		HX::End();
		HX::Render();

		FlushBatchDraw();

		Sleep(1);
	}

	return 0;
}