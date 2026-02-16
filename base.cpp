#include <pch.h>
#include <base.h>

///
DWORD WINAPI Base::ExitThreadProc(LPVOID lpParameter)
{
    return 0;
}

DWORD WINAPI Base::MainThread(LPVOID lpThreadParameter)
{
    return 0;
}


// Data definitions
HMODULE                  Base::Data::hModule                = (HMODULE)NULL;
IDXGISwapChain*          Base::Data::pSwapChain             = nullptr;
ID3D11Device*            Base::Data::pDevice11              = nullptr;
ID3D11DeviceContext*     Base::Data::pContext               = nullptr;
ID3D11RenderTargetView*  Base::Data::mainRenderTargetView   = nullptr;
void*                    Base::Data::pSwapChainTable[18]    = {};
HWND                     Base::Data::hWindow                = (HWND)NULL;
mem::voidptr_t           Base::Data::pPresent               = (mem::voidptr_t)NULL;
Present_t                Base::Data::oPresent               = (Present_t)NULL;
WndProc_t                Base::Data::oWndProc               = (WndProc_t)NULL;
#if defined(MEM_86)
mem::size_t              Base::Data::szPresent              = 7;
#elif defined(MEM_64)
mem::size_t              Base::Data::szPresent              = 15;
#endif

UINT              Base::Data::WmKeys[0xFF];
bool              Base::Data::Detached       = false;
bool              Base::Data::ToDetach       = false;
bool              Base::Data::ShowMenu       = true;
bool              Base::Data::InitImGui      = false;
bool              Base::Data::bEnableCRC     = false;
bool              Base::Data::bAutoPot       = false;
bool              Base::Data::bAutoHP        = false;
bool              Base::Data::bAutoMP        = false;
bool              Base::Data::bAutoBuff      = false;
bool              Base::Data::bAutoAttack    = false;
int               Base::Data::iAttackDelay   = 162;
int               Base::Data::iAttackKey     = 0;
bool              Base::Data::bNextMapCC     = false;
int               Base::Data::iEvasionType   = 0;
bool              Base::Data::bKamiLoot      = false;
int               Base::Data::iKamiX         = 0;
int               Base::Data::iKamiY         = 0;
int               Base::Data::iHPValue       = 0;
int               Base::Data::iMPValue       = 0;
int               Base::Data::iKamiType      = 0;
int               Base::Data::iSkillDelay    = 0;
int               Base::Data::iSkillType     = 0;
bool              Base::Data::bSkillInjection = false;
int               Base::Data::iSkillID       = 0;
bool              Base::Data::bAutoBlueBoxes = false;
bool              Base::Data::bAutoLogin     = false;
bool              Base::Data::bAutoNPC       = false;
bool              Base::Data::bAutoPetFeed   = false;
bool              Base::Data::bAutoRune      = false;
bool              Base::Data::bAutoAP        = false;
bool              Base::Data::bEvasion       = false;
bool              Base::Data::bFMA           = false;
bool              Base::Data::bRodolfo       = false;
bool              Base::Data::bGodmode       = false;
bool              Base::Data::bKami          = false;
bool              Base::Data::bMobAggro      = false;
bool              Base::Data::bMobDisarm     = false;
bool              Base::Data::bMobFreeze     = false;
bool              Base::Data::bNoDelay       = false;
bool              Base::Data::bPetLoot       = false;
bool              Base::Data::bPetSpeed      = false;
bool              Base::Data::bRushByLevel   = false;
bool              Base::Data::bRusher        = false;
bool              Base::Data::bSetSpawnPoint = false;
bool              Base::Data::bUnlimitedAttack = false;


bool Base::Init()
{
    Hooks::Init();
    return true;
}

bool Base::Shutdown()
{
    Hooks::Shutdown();
    return true;
}

bool Base::Detach()
{
    Base::Shutdown();
    CreateThread(nullptr, 0, ExitThread, Data::hModule, 0, nullptr);
    return true;
}
