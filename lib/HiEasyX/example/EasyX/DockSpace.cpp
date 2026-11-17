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
 * \file DockSpace.cpp
 * \brief DockSpace split-panel layout example
 */


#include <graphics.h>
#include <include/hex.h>
#include <include/impl/EasyX/hex_impl_easyx.h>
#include <include/hex_dockspace.h>

int main() {
    initgraph(1024, 768);
    BeginBatchDraw();

    HX::EnableEasyXWindowEnhance();
    HX::HXInitForEasyX();
	HX::ApplyModernTheme();
    if (!HX::Wined()) {
        printf("HX error : %ls!", HX::GetLastError().c_str());
        exit(-1);
    }

    HX::SetBuffer(HX::GetHXBuffer(GetWorkingImage()));

    HX::WindowProfile windowProfile;
    windowProfile.Size     = {1024, 768};
    windowProfile.Position = {0, 0};

    HX::DockSpaceProfile Dsp{};
    Dsp.AvailableRect = HXRect{0, 0, 1024, 768};
    Dsp.LeftRatio     = 0.25f;
    Dsp.RightRatio    = 0.25f;
    Dsp.TopRatio      = 0.3f;
    Dsp.BottomRatio   = 0.3f;

    while (true) {
        cleardevice();

        HX::HXBegin();

        ExMessage message{};
        while (peekmessage(&message)) {
            HX::PushMessage(HX::GetHXMessage(&message));
        }

        HX::Window(HXStr("DockSpace Demo"), windowProfile);

        HX::BeginDockSpace(HXStr("main"), Dsp);

        // Left panel
        if (HX::BeginDockSlot(HXStr("main"), HX::HXDockSlot::Left)) {
            HX::Text(HXStr("Left Panel"));
            static HX::CheckboxProfile cp1{};
            HX::Checkbox(HXStr("Option A"), cp1);
            static HX::CheckboxProfile cp2{};
            HX::Checkbox(HXStr("Option B"), cp2);
            HX::Text(HXStr("Content..."));
            HX::EndDockSlot();
        }

        // Right panel
        if (HX::BeginDockSlot(HXStr("main"), HX::HXDockSlot::Right)) {
            HX::Text(HXStr("Right Panel"));
            HX::Text(HXStr("Some info"));
            HX::EndDockSlot();
        }

        // Top panel
        if (HX::BeginDockSlot(HXStr("main"), HX::HXDockSlot::Top)) {
            HX::Text(HXStr("Top Panel"));
            static float speed = 0.5f;
            static HX::SliderProfile1f sp{};
            HX::Slider1f(HXStr("Value"), speed, sp);
            HX::EndDockSlot();
        }

        // Bottom panel
        if (HX::BeginDockSlot(HXStr("main"), HX::HXDockSlot::Bottom)) {
            HX::Text(HXStr("Bottom Panel"));
            static HX::ButtonProfile bp1{};
            HX::Button(HXStr("Action 1"), bp1);
            static HX::ButtonProfile bp2{};
            HX::Button(HXStr("Action 2"), bp2);
            HX::EndDockSlot();
        }

        // Center panel
        if (HX::BeginDockSlot(HXStr("main"), HX::HXDockSlot::Center)) {
            HX::Text(HXStr("Center Panel"));
            static HX::TextInputProfile textProfile{};
            textProfile.Size = {300, 30};
            HX::TextInput(textProfile);
            HX::EndDockSlot();
        }

        HX::EndDockSpace(HXStr("main"), Dsp);

        HX::End();
        HX::Render();

        FlushBatchDraw();
        Sleep(1);
    }

    return 0;
}
