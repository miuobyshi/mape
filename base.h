#pragma once
#ifndef BASE_H
#define BASE_H

#if defined(MEM_86)
#define WNDPROC_INDEX GWL_WNDPROC
#elif defined(MEM_64)
#define WNDPROC_INDEX GWLP_WNDPROC
#endif

#include "pch.h"
#include <d3d11.h>
#include <dxgi.h>

typedef HRESULT(__stdcall* Present_t)(IDXGISwapChain*, UINT, UINT);
typedef LRESULT(CALLBACK* WndProc_t)(HWND, UINT, WPARAM, LPARAM);

DWORD WINAPI MainThread(LPVOID lpThreadParameter);
DWORD WINAPI ExitThread(LPVOID lpThreadParameter);

namespace Base
{
    bool Init();
    bool Shutdown();
    bool Detach();
    namespace Data
    {
        extern HMODULE                  hModule;
        extern IDXGISwapChain*          pSwapChain;
        extern ID3D11Device*            pDevice11;
        extern ID3D11DeviceContext*     pContext;
        extern ID3D11RenderTargetView*  mainRenderTargetView;
        extern void*                    pSwapChainTable[18];
        extern HWND                     hWindow;
        extern mem::voidptr_t           pPresent;
        extern Present_t                oPresent;
        extern WndProc_t                oWndProc;
        extern mem::process_t           g_TargetProcess;
        extern mem::size_t              szPresent;
        extern UINT                     WmKeys[0xFF];
        extern bool                     Detached;
        extern bool                     ToDetach;
        extern bool                     InitImGui;
        extern bool                     ShowMenu;
        extern bool                     bEnableCRC;

        extern bool              bAutoPot;
        extern bool              bAutoHP;
        extern bool              bAutoMP;
        extern bool              bAutoBuff;
        extern bool              bAutoAttack;
        extern int               iAttackDelay;
        extern int               iHPValue;
        extern int               iMPValue;
        extern int               iAttackKey;
        extern bool              bNextMapCC;
        extern int               iEvasionType;
        extern bool              bKamiLoot;
        extern int               iKamiX;
        extern int               iKamiY;
        extern bool              bSkillInjection;
        extern int               iSkillID;
        extern bool              bAutoBlueBoxes;
        extern bool              bAutoLogin;
        extern bool              bAutoNPC;
        extern bool              bAutoPetFeed;
        extern bool              bAutoRune;
        extern bool              bEvasion;
        extern bool              bFMA;
        extern bool              bRodolfo;
        extern bool              bGodmode;
        extern bool              bKami;
        extern bool              bMobAggro;
        extern bool              bMobDisarm;
        extern bool              bMobFreeze;
        extern bool              bNoDelay;
        extern bool              bPetLoot;
        extern bool              bPetSpeed;
        extern bool              bRushByLevel;
        extern bool              bRusher;
        extern bool              bSetSpawnPoint;
        extern bool              bAutoAP;
        extern bool              bUnlimitedAttack;
        extern int               iKamiType;
        extern int               iSkillDelay;
        extern int               iSkillType;

        namespace Keys {
            constexpr UINT ToggleMenu = VK_INSERT;
            constexpr UINT DetachDll  = VK_END;
        }
    }

    namespace Hooks
    {
        bool Init();
        bool Shutdown();
        bool MultiClient();
        HRESULT __stdcall Present(IDXGISwapChain* pSwapChain, UINT SyncInterval, UINT Flags);
        LRESULT CALLBACK  WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
    }

    DWORD WINAPI ExitThreadProc(LPVOID lpParameter);
    DWORD WINAPI MainThread(LPVOID lpThreadParameter);
}

#endif
