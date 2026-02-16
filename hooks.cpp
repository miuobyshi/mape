#include <pch.h>
#include <base.h>
#include "../custom.h"

mem::process_t Base::Data::g_TargetProcess;

BOOL CALLBACK EnumWindowsCallback(HWND handle, LPARAM lParam);
HWND GetProcessWindow();
bool GetDXGISwapChainVTable(void** pTable, size_t Size);

bool Base::Hooks::Init()
{
    if (GetDXGISwapChainVTable((void**)Data::pSwapChainTable, 18))
    {
#if defined(MEM_86)
        mem::detour_t detour_method = mem::MEM_DT_M1;
#elif defined(MEM_64)
        mem::detour_t detour_method = mem::MEM_DT_M0;
#endif
        Data::g_TargetProcess.pid    = GetCurrentProcessId();
        Data::g_TargetProcess.handle = GetCurrentProcess();

        // IDXGISwapChain::Present is at vtable index 8
        Data::pPresent = Data::pSwapChainTable[8];
        Data::oPresent = (Present_t)mem::in::detour_trampoline(
            (mem::voidptr_t)Data::pPresent,
            (mem::voidptr_t)Hooks::Present,
            Data::szPresent);

        Data::oWndProc = (WndProc_t)SetWindowLongPtr(Data::hWindow, WNDPROC_INDEX, (LONG_PTR)Hooks::WndProc);
    }
    return true;
}

bool Base::Hooks::Shutdown()
{
    if (Data::InitImGui)
    {
        ImGui_ImplDX11_Shutdown();
        ImGui_ImplWin32_Shutdown();
        ImGui::DestroyContext();
    }
    if (Data::mainRenderTargetView) { Data::mainRenderTargetView->Release(); Data::mainRenderTargetView = nullptr; }
    if (Data::pContext)             { Data::pContext->Release();             Data::pContext  = nullptr; }
    if (Data::pDevice11)            { Data::pDevice11->Release();            Data::pDevice11 = nullptr; }

    mem::in::detour_restore(Data::pPresent, (mem::byte_t*)Data::oPresent, Data::szPresent);
    SetWindowLongPtr(Data::hWindow, WNDPROC_INDEX, (LONG_PTR)Data::oWndProc);
    return true;
}

BOOL CALLBACK EnumWindowsCallback(HWND handle, LPARAM lParam)
{
    DWORD wndProcId = 0;
    GetWindowThreadProcessId(handle, &wndProcId);
    if (GetCurrentProcessId() != wndProcId)
        return TRUE;
    Base::Data::hWindow = handle;
    return FALSE;
}

HWND GetProcessWindow()
{
    Base::Data::hWindow = (HWND)NULL;
    EnumWindows(EnumWindowsCallback, NULL);
    return Base::Data::hWindow;
}

bool GetDXGISwapChainVTable(void** pTable, size_t Size)
{
    if (!pTable) return false;
    Size *= sizeof(void*);

    DXGI_SWAP_CHAIN_DESC sd = {};
    sd.BufferCount                        = 1;
    sd.BufferDesc.Format                  = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.BufferDesc.RefreshRate.Numerator   = 60;
    sd.BufferDesc.RefreshRate.Denominator = 1;
    sd.BufferUsage                        = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.OutputWindow                       = GetProcessWindow();
    sd.SampleDesc.Count                   = 1;
    sd.SampleDesc.Quality                 = 0;
    sd.Windowed                           = TRUE;
    sd.SwapEffect                         = DXGI_SWAP_EFFECT_DISCARD;

    D3D_FEATURE_LEVEL featureLevel = D3D_FEATURE_LEVEL_11_0;
    ID3D11Device*      pDummyDevice    = nullptr;
    IDXGISwapChain*    pDummySwapChain = nullptr;
    ID3D11DeviceContext* pDummyCtx    = nullptr;

    HRESULT hr = D3D11CreateDeviceAndSwapChain(
        nullptr,
        D3D_DRIVER_TYPE_HARDWARE,
        nullptr,
        0,
        &featureLevel,
        1,
        D3D11_SDK_VERSION,
        &sd,
        &pDummySwapChain,
        &pDummyDevice,
        nullptr,
        &pDummyCtx);

    if (FAILED(hr))
        return false;

    memcpy(pTable, *reinterpret_cast<void***>(pDummySwapChain), Size);

    pDummyCtx->Release();
    pDummySwapChain->Release();
    pDummyDevice->Release();
    return true;
}
