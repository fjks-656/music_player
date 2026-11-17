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
 * \file Viewport.cpp
 * \brief Viewport multi-window demonstration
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
    windowProfile.Size     = {1200, 700};
    windowProfile.Position = {40, 10};

    while (true) {
        cleardevice();

        HX::HXBegin();

        ExMessage message{};
        while (peekmessage(&message)) {
            HX::PushMessage(HX::GetHXMessage(&message));
        }

        HX::Window(HXStr("Viewport 多视口演示"), windowProfile);

        HX::Text(HXStr("下方是两个独立的 Viewport，各自包含独立的控件："));

        // -------- Viewport 1: Controls --------
        HX::ViewportProfile vp1{};
        vp1.Size = {560, 280};
        if (HX::BeginViewport(vp1)) {
            HX::Text(HXStr("视口 A"));
            HX::Separator();

            static float val1 = 30.0f;
            static HX::SliderProfile1f sp1;
            sp1.MinValue = 0.0f;
            sp1.MaxValue = 100.0f;
            HX::Slider1f(HXStr("滑块 A"), val1, sp1);

            static HX::CheckboxProfile cp1;
            HX::Checkbox(HXStr("选项 1"), cp1);
            static HX::CheckboxProfile cp2;
            HX::Checkbox(HXStr("选项 2"), cp2);

            static HX::ButtonProfile btn1;
            if (HX::Button(HXStr("按钮 A"), btn1)) {
                // clicked
            }

            HX::EndViewport(vp1);
        }

        HX::BeginSameLine();

        // -------- Viewport 2: More controls --------
        HX::ViewportProfile vp2{};
        vp2.Size = {560, 280};
        if (HX::BeginViewport(vp2)) {
            HX::Text(HXStr("视口 B"));
            HX::Separator();

            static float val2 = 60.0f;
            static HX::SliderProfile1f sp2;
            sp2.MinValue = 0.0f;
            sp2.MaxValue = 100.0f;
            HX::Slider1f(HXStr("滑块 B"), val2, sp2);

            static HX::TextInputProfile tip{};
            tip.Size = {300, 30};
            HX::TextInput(tip);

            static HX::ButtonProfile btn2;
            if (HX::Button(HXStr("按钮 B"), btn2)) {
                // clicked
            }

            HX::EndViewport(vp2);
        }

        HX::EndSameLine();

        HX::Text(HXStr("---"));
        HX::Text(HXStr("Viewport 支持嵌套 Scroller 和其他容器。"));

        HX::End();
        HX::Render();

        FlushBatchDraw();
        Sleep(1);
    }

    EndBatchDraw();
    closegraph();
    return 0;
}
