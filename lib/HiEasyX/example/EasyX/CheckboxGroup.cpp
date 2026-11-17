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
 * \file CheckboxGroup.cpp
 * \brief The example of the usage of checkbox group control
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
	windowProfile.Size = { 600, 400 };

	while (true) {
		cleardevice();

		HX::HXBegin();

		ExMessage message{};
		while (peekmessage(&message)) {
			HX::PushMessage(HX::GetHXMessage(&message));
		}

		HX::Window(HXStr("单选框组控件示例"), windowProfile);

		{
			static HX::CheckboxGroupProfile profile;
			profile.MappingStatus.insert({HXStr("单选框 1"), HX::CheckboxProfile{}}),
			profile.MappingStatus.insert({HXStr("单选框 2"), HX::CheckboxProfile{}}),
			profile.MappingStatus.insert({HXStr("单选框 3"), HX::CheckboxProfile{}}),
			profile.MappingStatus.insert({HXStr("单选框 4"), HX::CheckboxProfile{}}),
			HX::CheckboxGroupSingle(HXStr("单选框组，但是你只被允许选一个，而且单选框同列"), profile, true);
		}
		{
			static HX::CheckboxGroupProfile profile;
			profile.MappingStatus.insert({HXStr("单选框 1"), HX::CheckboxProfile{}}),
			profile.MappingStatus.insert({HXStr("单选框 2"), HX::CheckboxProfile{}}),
			profile.MappingStatus.insert({HXStr("单选框 3"), HX::CheckboxProfile{}}),
			profile.MappingStatus.insert({HXStr("单选框 4"), HX::CheckboxProfile{}}),
			HX::CheckboxGroupSingle(HXStr("单选框组，但是你只被允许选一个，而且单选框不同列"), profile, false);
		}
		{
			static HX::CheckboxGroupProfile profile;
			profile.MappingStatus.insert({HXStr("单选框 1"), HX::CheckboxProfile{}}),
			profile.MappingStatus.insert({HXStr("单选框 2"), HX::CheckboxProfile{}}),
			profile.MappingStatus.insert({HXStr("单选框 3"), HX::CheckboxProfile{}}),
			profile.MappingStatus.insert({HXStr("单选框 4"), HX::CheckboxProfile{}}),
			HX::CheckboxGroup(HXStr("单选框组，但是你被允许选多个，而且单选框同列"), profile, true);
		}
		{
			static HX::CheckboxGroupProfile profile;
			profile.MappingStatus.insert({HXStr("单选框 1"), HX::CheckboxProfile{}}),
			profile.MappingStatus.insert({HXStr("单选框 2"), HX::CheckboxProfile{}}),
			profile.MappingStatus.insert({HXStr("单选框 3"), HX::CheckboxProfile{}}),
			profile.MappingStatus.insert({HXStr("单选框 4"), HX::CheckboxProfile{}}),
			HX::CheckboxGroup(HXStr("单选框组，但是你被允许选多个，而且单选框不同列"), profile, false);
		}

		HX::End();
		HX::Render();

		FlushBatchDraw();

		Sleep(1);
	}

	return 0;
}