#include <graphics.h>
#include <include/hex.h>
#include <include/impl/EasyX/hex_impl_easyx.h>

int main()
{
    initgraph(800, 600);
    BeginBatchDraw();

    HX::HXInitForEasyX();
    HX::ApplyModernTheme();
    HX::SetBuffer(HX::GetHXBuffer(GetWorkingImage()));

    while (true)
    {
        cleardevice();
        HX::HXBegin();

        ExMessage msg{};
        while (peekmessage(&msg))
            HX::PushMessage(HX::GetHXMessage(&msg));

        HX::WindowProfile wp;
        HX::Window(HXStr("Hello"), wp);
        HX::Text(HXStr("Hello HiEasyX!"));

        static HX::ButtonProfile bp;
        if (HX::Button(HXStr("Click me"), bp))
        {
            // handle click
        }

        HX::End();
        HX::Render();
        FlushBatchDraw();
    }
}