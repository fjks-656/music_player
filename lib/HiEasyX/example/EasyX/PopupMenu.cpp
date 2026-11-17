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
 * \file PopupMenu.cpp
 * \brief Demonstration of popup menus and context menus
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

	// Context menu for the canvas area
	static HX::PopupMenuProfile canvasMenu;
	canvasMenu.Items = {
		HX::PopupMenuItem{HXStr("复制")},
		HX::PopupMenuItem{HXStr("粘贴")},
		HX::PopupMenuItem{HXStr("剪切")},
		HX::PopupMenuItem{HXStr(""), false, true}, // separator
		HX::PopupMenuItem{HXStr("删除"), true},
		HX::PopupMenuItem{HXStr("属性")},
	};

	// Button-triggered popup menu
	static HX::PopupMenuProfile buttonMenu;
	buttonMenu.Items = {
		HX::PopupMenuItem{HXStr("新建文件")},
		HX::PopupMenuItem{HXStr("打开文件")},
		HX::PopupMenuItem{HXStr("保存文件")},
		HX::PopupMenuItem{HXStr(""), false, true}, // separator
		HX::PopupMenuItem{HXStr("退出")},
	};

	static HXString statusText = HXStr("在窗口内点击右键打开菜单，或点击按钮打开菜单");

	while (true) {
		cleardevice();

		HX::HXBegin();

		ExMessage message{};
		while (peekmessage(&message)) {
			HX::PushMessage(HX::GetHXMessage(&message));
		}

		HX::Window(HXStr("弹出层 / 右键菜单演示"), windowProfile);

		HX::Text(HXStr("状态: ") + statusText);

		// Button to open a popup menu
		static HX::ButtonProfile menuBtn;
		if (HX::Button(HXStr("打开文件菜单"), menuBtn)) {
			// Position the menu below the button
			HX::OpenPopupMenu(buttonMenu, {windowProfile.Position.X + 10, windowProfile.Position.Y + 80});
		}

		// Process button popup menu
		HXGInt btnClicked = HX::PopupMenu(buttonMenu);
		if (btnClicked >= 0) {
			statusText = HXStr("点击了文件菜单: ") + buttonMenu.Items[btnClicked].Label;
		}

		HX::Text(HXStr("在下方灰色区域点击右键打开上下文菜单:"));

		// A canvas-like area where right-click opens a context menu
		HX::Canvas({600, 400}, [](HXBufferPainter *painter, HXPoint size) {
			painter->Begin();
			painter->Clear(HXColor{42, 55, 89, 255});
			painter->End();
		});

		// Detect right-click inside canvas to open context menu
		for (auto &msg : HX::GetContext().MessageQuery) {
			if (msg.MouseRightPressed) {
				HXPoint mouse{msg.MouseX, msg.MouseY};
				// Simple check: if inside the window area roughly
				HXRect canvasRect{
					windowProfile.Position.X + 10,
					windowProfile.Position.Y + 120,
					windowProfile.Position.X + 10 + 600,
					windowProfile.Position.Y + 120 + 400
				};
				if (canvasRect.PointInside(mouse)) {
					HX::OpenPopupMenu(canvasMenu, mouse);
				}
			}
		}

		// Process canvas context menu
		HXGInt canvasClicked = HX::PopupMenu(canvasMenu);
		if (canvasClicked >= 0) {
			statusText = HXStr("点击了右键菜单: ") + canvasMenu.Items[canvasClicked].Label;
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
