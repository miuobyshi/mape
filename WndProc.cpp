#include <pch.h>
#include <base.h>
#include <imgui/imgui_impl_win32.h>

extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

LRESULT CALLBACK Base::Hooks::WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    if (uMsg == WM_KEYDOWN || uMsg == WM_KEYUP)
        Data::WmKeys[wParam] = uMsg;

    if (uMsg == WM_KEYDOWN)
    {
        switch (wParam)
        {
        case Data::Keys::ToggleMenu:
            Data::ShowMenu = !Data::ShowMenu;
            if (Data::ShowMenu)
            {
                ShowCursor(TRUE);
                RECT rect;
                if (GetClientRect(Data::hWindow, &rect))
                {
                    POINT center;
                    center.x = (rect.right - rect.left) / 2;
                    center.y = (rect.bottom - rect.top) / 2;
                    ClientToScreen(Data::hWindow, &center);
                    SetCursorPos(center.x, center.y);
                }
            }
            else
            {
                ShowCursor(FALSE);
            }
            break;
        case Data::Keys::DetachDll:
            Data::ToDetach = true;
            break;
        }
    }
    ImGui_ImplWin32_WndProcHandler(hWnd, uMsg, wParam, lParam);
    return CallWindowProc(Data::oWndProc, hWnd, uMsg, wParam, lParam);
}
