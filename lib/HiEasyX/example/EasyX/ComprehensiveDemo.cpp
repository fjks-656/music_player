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
 * \file ComprehensiveDemo.cpp
 * \brief Comprehensive demonstration of HiEasyX features
 */


#include <graphics.h>
#include <include/hex.h>
#include <include/impl/EasyX/hex_impl_easyx.h>
#include <include/hex_animation.h>
#include <include/hex_popup.h>
#include <include/hex_modal.h>
#include <include/hex_dockspace.h>

#include <string>

int main() {
    initgraph(1600, 900);
    BeginBatchDraw();

    HX::EnableEasyXWindowEnhance();
    HX::HXInitForEasyX();
	HX::ApplyModernTheme();
    if (!HX::Wined()) {
        printf("HX error : %ls!\n", HX::GetLastError().c_str());
        return -1;
    }

    HX::SetBuffer(HX::GetHXBuffer(GetWorkingImage()));

    HX::WindowProfile mainWindow;
    mainWindow.Size     = {1600, 900};
    mainWindow.Position = {0, 0};
    mainWindow.Movable  = false;
    mainWindow.Sizable  = false;

    // --- Animation state ---
    static HX::HXAnimationFloat floatAnim;
    floatAnim.Start      = 0.0f;
    floatAnim.End        = 100.0f;
    floatAnim.DurationMs = 800.0f;
    floatAnim.Ease       = HX::HXEaseType::EaseOutBack;

    static HX::HXAnimationColor colorAnim;
    colorAnim.Start      = HXColor{32, 50, 77, 255};
    colorAnim.End        = HXColor{10, 132, 255, 255};
    colorAnim.DurationMs = 1200.0f;
    colorAnim.Ease       = HX::HXEaseType::EaseInOutSine;
    colorAnim.Loop       = true;
    colorAnim.PingPong   = true;

    // --- Popup menus ---
    static HX::PopupMenuProfile contextMenu;
    contextMenu.Items = {
        HX::PopupMenuItem{HXStr("复制")},
        HX::PopupMenuItem{HXStr("粘贴")},
        HX::PopupMenuItem{HXStr("剪切")},
        HX::PopupMenuItem{HXStr(""), true, true},
        HX::PopupMenuItem{HXStr("删除"), true},
    };

    static HX::PopupMenuProfile toolsMenu;
    toolsMenu.Items = {
        HX::PopupMenuItem{HXStr("新建")},
        HX::PopupMenuItem{HXStr("打开")},
        HX::PopupMenuItem{HXStr("保存")},
        HX::PopupMenuItem{HXStr(""), true, true},
        HX::PopupMenuItem{HXStr("退出")},
    };

    // --- Modal profiles ---
    static HX::ModalProfile aboutModal;
    aboutModal.Size                = {400, 220};
    aboutModal.Title               = HXStr("关于 HiEasyX");
    aboutModal.CloseOnClickOutside = true;
    aboutModal.CloseButton         = true;

    static HX::ModalProfile settingsModal;
    settingsModal.Size                = {480, 360};
    settingsModal.Title               = HXStr("设置");
    settingsModal.CloseOnClickOutside = true;
    settingsModal.CloseButton         = true;

    // --- Demo state ---
    static HXString statusText = HXStr("就绪 - 综合演示运行中");
    static float    volume     = 75.0f;
    static float    brightness = 50.0f;
    static int      clickCount = 0;

    while (true) {
        cleardevice();

        HX::HXBegin();

        ExMessage message{};
        while (peekmessage(&message)) {
            HX::PushMessage(HX::GetHXMessage(&message));
        }

        // Global right-click context menu
        for (auto &msg : HX::GetContext().MessageQuery) {
            if (msg.MouseRightPressed) {
                HX::OpenPopupMenu(contextMenu, {msg.MouseX, msg.MouseY});
            }
        }

        HX::Window(HXStr("HiEasyX 综合演示"), mainWindow);

        // --------------------------------------------------------------
        // DockSpace: split the window into regions
        // --------------------------------------------------------------
        HX::DockSpaceProfile dsp{};
        dsp.AvailableRect = HXRect{
            mainWindow.Position.X,
            mainWindow.Position.Y,
            mainWindow.Position.X + mainWindow.Size.X,
            mainWindow.Position.Y + mainWindow.Size.Y
        };
        dsp.LeftRatio  = 0.22f;
        dsp.RightRatio = 0.25f;
        dsp.TopRatio   = 0.0f;
        dsp.BottomRatio= 0.0f;
        HX::BeginDockSpace(HXStr("workspace"), dsp);

        // -------- Left Panel: Controls --------
        if (HX::BeginDockSlot(HXStr("workspace"), HX::HXDockSlot::Left)) {
            HX::Text(HXStr("工具箱"));
            HX::Separator();

            static HX::ButtonProfile newBtn;
            if (HX::Button(HXStr("新建项目"), newBtn)) {
                statusText = HXStr("操作: 新建项目");
                ++clickCount;
            }

            static HX::ButtonProfile openBtn;
            if (HX::Button(HXStr("打开文件"), openBtn)) {
                HX::OpenPopupMenu(toolsMenu, {
                    mainWindow.Position.X + 10,
                    mainWindow.Position.Y + 80
                });
            }

            static HX::ButtonProfile settingsBtn;
            if (HX::Button(HXStr("打开设置"), settingsBtn)) {
                HX::OpenModal(HXStr("settings"));
            }

            static HX::ButtonProfile aboutBtn;
            if (HX::Button(HXStr("关于"), aboutBtn)) {
                HX::OpenModal(HXStr("about"));
            }

            HX::Separator();

            static HX::CheckboxProfile check1;
            HX::Checkbox(HXStr("启用特效"), check1);
            static HX::CheckboxProfile check2;
            HX::Checkbox(HXStr("显示网格"), check2);
            static HX::CheckboxProfile check3;
            HX::Checkbox(HXStr("自动保存"), check3);

            HX::Separator();

            static HX::SliderProfile1f volSlider;
            volSlider.MinValue = 0.0f;
            volSlider.MaxValue = 100.0f;
            HX::Slider1f(HXStr("音量"), volume, volSlider);

            static HX::SliderProfile1f brightSlider;
            brightSlider.MinValue = 0.0f;
            brightSlider.MaxValue = 100.0f;
            HX::Slider1f(HXStr("亮度"), brightness, brightSlider);

            HX::Separator();
            HX::Text(HXStr("按钮点击次数: ") + ToHXString(clickCount));

            HX::EndDockSlot();
        }

        // -------- Right Panel: Animations --------
        if (HX::BeginDockSlot(HXStr("workspace"), HX::HXDockSlot::Right)) {
            HX::Text(HXStr("动画演示"));
            HX::Separator();

            static HX::ButtonProfile playBtn;
            if (HX::Button(HXStr("播放 Float 动画"), playBtn)) {
                HX::ResetAnimation(floatAnim);
                HX::StartAnimation(floatAnim);
            }

            static HX::ButtonProfile resetBtn;
            if (HX::Button(HXStr("重置"), resetBtn)) {
                HX::StopAnimation(floatAnim);
                HX::ResetAnimation(floatAnim);
            }

            float currentVal = HX::Animate(floatAnim, 16.0f);
            static HX::SliderProfile1f animSlider;
            animSlider.MinValue = 0.0f;
            animSlider.MaxValue = 100.0f;
            HX::Slider1f(HXStr("动画值"), currentVal, animSlider);

            HX::Text(HXString(HXStr("状态: "))
                     + (HX::IsAnimationRunning(floatAnim)
                            ? HXString(HXStr("运行中"))
                            : HXString(HXStr("已停止"))));

            HX::Separator();

            HXColor pulse = HX::Animate(colorAnim, 16.0f);
            HX::TextProfile pulseText;
            pulseText.Color  = pulse;
            pulseText.Height = 20;
            HX::Text(HXStr("颜色呼吸 (Loop+PingPong)"), pulseText);

            HX::EndDockSlot();
        }

        // -------- Center Panel: Canvas + Status --------
        if (HX::BeginDockSlot(HXStr("workspace"), HX::HXDockSlot::Center)) {
            HX::Text(HXStr("主画布"));
            HX::Separator();

            // Auto-fit canvas to Center slot width minus padding
            HXGInt canvasW = HX::CurrentLayout()->AvailableRegion.CalWidth() - 10;
            HXGInt canvasH = 500;
            if (canvasW < 200) canvasW = 200;
            HX::Canvas({canvasW, canvasH}, [](HXBufferPainter *painter, HXPoint size) {
                painter->Begin();
                painter->Clear(HXColor{22, 22, 24, 255});

                // Draw a grid
                HXColor gridColor{60, 75, 110, 255};
                for (int x = 0; x < size.X; x += 40) {
                    painter->DrawLine({x, 0}, {x, size.Y}, gridColor);
                }
                for (int y = 0; y < size.Y; y += 40) {
                    painter->DrawLine({0, y}, {size.X, y}, gridColor);
                }

                // Draw a moving orbiting circle using animation
                static HX::HXAnimationPoint orbit;
                orbit.Start      = {100, 250};
                orbit.End        = {800, 250};
                orbit.DurationMs = 2000.0f;
                orbit.Ease       = HX::HXEaseType::EaseInOutCubic;
                orbit.Loop       = true;
                orbit.PingPong   = true;

                HXPoint pos = HX::Animate(orbit, 16.0f);
                painter->DrawFilledRectangle(
                    {pos.X - 15, pos.Y - 15, pos.X + 15, pos.Y + 15},
                    HXColor{240, 240, 245, 255},
                    HXColor{10, 132, 255, 255});

                painter->End();
            });

            HX::Separator();
            HX::TextProfile statusTp;
            statusTp.Color = HXColor{152, 152, 157, 255};
            HX::Text(HXStr("状态: ") + statusText, statusTp);

            HX::EndDockSlot();
        }

        HX::EndDockSpace(HXStr("workspace"), dsp);

        // --------------------------------------------------------------
        // Popup menus
        // --------------------------------------------------------------
        HXGInt toolsClicked = HX::PopupMenu(toolsMenu);
        if (toolsClicked >= 0) {
            statusText = HXStr("文件菜单: ") + toolsMenu.Items[toolsClicked].Label;
            if (toolsMenu.Items[toolsClicked].Label == HXStr("退出")) {
                break;
            }
        }

        HXGInt ctxClicked = HX::PopupMenu(contextMenu);
        if (ctxClicked >= 0) {
            statusText = HXStr("右键菜单: ") + contextMenu.Items[ctxClicked].Label;
        }

        // --------------------------------------------------------------
        // Modals
        // --------------------------------------------------------------
        if (HX::BeginModal(HXStr("about"), aboutModal)) {
            HX::Text(HXStr("HiEasyX 综合演示"));
            HX::Text(HXStr("版本: Preview 2025"));
            HX::Text(HXStr("特性:"));
            HX::Text(HXStr("  - 动画系统 (26 种缓动曲线)"));
            HX::Text(HXStr("  - 弹出层 / 右键菜单"));
            HX::Text(HXStr("  - 模态对话框"));
            HX::Text(HXStr("  - DockSpace 分栏布局"));
            HX::Text(HXStr("  - IME 中文输入支持"));

            static HX::ButtonProfile closeAboutBtn;
            if (HX::Button(HXStr("关闭"), closeAboutBtn)) {
                HX::CloseModal(HXStr("about"));
            }
            HX::EndModal();
        }

        if (HX::BeginModal(HXStr("settings"), settingsModal)) {
            HX::Text(HXStr("应用设置"));
            HX::Separator();

            static float sVolume = 75.0f;
            static HX::SliderProfile1f sVolSlider;
            sVolSlider.MinValue = 0.0f;
            sVolSlider.MaxValue = 100.0f;
            HX::Slider1f(HXStr("音量"), sVolume, sVolSlider);

            static float sBright = 50.0f;
            static HX::SliderProfile1f sBrightSlider;
            sBrightSlider.MinValue = 0.0f;
            sBrightSlider.MaxValue = 100.0f;
            HX::Slider1f(HXStr("亮度"), sBright, sBrightSlider);

            static HX::DropdownProfile qualityDrop;
            qualityDrop.Items = {
                HX::Item{HXStr("低")},
                HX::Item{HXStr("中")},
                HX::Item{HXStr("高")},
                HX::Item{HXStr("极高")}
            };
            HX::Dropdown(qualityDrop);

            HX::Separator();
            static HX::ButtonProfile saveSettingsBtn;
            if (HX::Button(HXStr("保存并关闭"), saveSettingsBtn)) {
                volume     = sVolume;
                brightness = sBright;
                statusText = HXStr("设置已保存");
                HX::CloseModal(HXStr("settings"));
            }
            HX::EndModal();
        }

        HX::End();
        HX::Render();

        FlushBatchDraw();
        Sleep(1);
    }

    EndBatchDraw();
    closegraph();
    return 0;
}
