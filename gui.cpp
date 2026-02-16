#include <pch.h>
#include <base.h>
#include <imgui/imgui_internal.h>
#include <../custom.h>
#include <cstdio>
#include <shellapi.h>
#include <random>
#include <sstream>
#include <libmem++/libmem.hpp>

ImFont* g_CustomFont = nullptr;

//codigo random que posiblemente tenga que borrar
typedef int(__fastcall* tFunc)(void*);
tFunc oFunc = nullptr;

static mem::byte_t* stolen = nullptr;
static bool hooked = false;
//
int __fastcall hkFunc(void* rcx)
{
    return 1;
}
//


HRESULT __stdcall Base::Hooks::Present(IDXGISwapChain* pSwapChain, UINT SyncInterval, UINT Flags)
{
    if (!Data::InitImGui)
    {
        // Obtain device and context from the swap chain
        pSwapChain->GetDevice(__uuidof(ID3D11Device), (void**)&Data::pDevice11);
        Data::pDevice11->GetImmediateContext(&Data::pContext);

        // Create render target view from back buffer
        ID3D11Texture2D* pBackBuffer = nullptr;
        pSwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&pBackBuffer);
        if (pBackBuffer)
        {
            Data::pDevice11->CreateRenderTargetView(pBackBuffer, nullptr, &Data::mainRenderTargetView);
            pBackBuffer->Release();
        }

        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO();
        io.MouseDrawCursor = true;

        g_CustomFont = io.Fonts->AddFontFromFileTTF("C:\\Windows\\Fonts\\arial.ttf", 14.0f);
        if (!g_CustomFont)
        {
            g_CustomFont = io.Fonts->AddFontDefault();
            MessageBoxA(0, "Failed to load bahnschrift.ttf!\nUsing default font.", "Font Warning", MB_ICONWARNING);
        }

        if (!FontAwesome::LoadIcons(io.Fonts, 12.0f))
        {
            MessageBoxA(0, "Missing Font Awesome!\nInstall fa-solid-900.ttf to C:\\Windows\\Fonts\\", "Font Error", MB_ICONERROR);
        }

        if (!io.Fonts->Build())
        {
            MessageBoxA(0, "Font atlas build failed!", "Critical Error", MB_ICONERROR);
            return Data::oPresent(pSwapChain, SyncInterval, Flags);
        }
        io.FontDefault = g_CustomFont;

        ImGui_ImplWin32_Init(Data::hWindow);
        ImGui_ImplDX11_Init(Data::pDevice11, Data::pContext);

        ImGui::StyleColorsDark();
        Data::InitImGui = true;

        [](void* a) { DWORD p; VirtualProtect(a, 5, 0x40, &p), memset(a, 0x90, 5); }((void*)0x142EC1420);
    }

    if (!Data::InitImGui)
        return Data::oPresent(pSwapChain, SyncInterval, Flags);

    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();

    if (g_CustomFont)
        ImGui::PushFont(g_CustomFont);

    if (Data::ShowMenu)
    {
        static MapleC::MenuTab current_tab = MapleC::MenuTab::Autos;
        ImGui::SetNextWindowSize(ImVec2(680, 520), ImGuiCond_FirstUseEver);
        ImGui::Begin("MapleC", &Base::Data::ShowMenu,
            ImGuiWindowFlags_NoCollapse |
            ImGuiWindowFlags_NoScrollbar |
            ImGuiWindowFlags_NoTitleBar
        );

        MapleC::DrawQuantumBackground(ImGui::GetWindowDrawList(),
            ImGui::GetWindowPos(), ImGui::GetWindowSize());

        // Vertical tabs column
        ImGui::BeginChild("Tabs", ImVec2(120, 0), true);
        {
            const ImVec2 buttonSize(100, 35);
            ImGui::Dummy(ImVec2(0, 10));
            if (MapleC::TabButton("AUTOS",    MapleC::MenuTab::Autos,    current_tab, buttonSize)) {}
            ImGui::Dummy(ImVec2(0, 25));
            if (MapleC::TabButton("HACKS",    MapleC::MenuTab::Hacks,    current_tab, buttonSize)) {}
            ImGui::Dummy(ImVec2(0, 35));
            if (MapleC::TabButton("MAP",      MapleC::MenuTab::Map,      current_tab, buttonSize)) {}
            ImGui::Dummy(ImVec2(0, 35));
            if (MapleC::TabButton("SETTINGS", MapleC::MenuTab::Settings, current_tab, buttonSize)) {}
        }
        ImGui::EndChild();
        ImGui::SameLine();

        // Content area
        ImGui::BeginChild("Content", ImVec2(0, 0), true, ImGuiWindowFlags_AlwaysUseWindowPadding);
        {
            switch (current_tab)
            {
            case MapleC::MenuTab::Autos:
            {
                ImGui::Spacing();
                ImGui::TextColored(ImVec4(0.41f, 0.44f, 0.95f, 1.0f), "AUTOS");
                MapleC::DrawCyberSeparator();
                ImGui::Dummy(ImVec2(0, 2));
                {
                    ImGui::BeginChild("Auto Pot", ImVec2(330, 200), true);
                    {
                        ImGui::Text("Auto Pot");
                        ImGui::Separator();
                        ImGui::Dummy(ImVec2(0, 3));
                        MapleC::CCheckbox("Auto HP", &Base::Data::bAutoHP);
                        ImGui::Dummy(ImVec2(0, 15));
                        ImGui::Text("HP Value");
                        ImGui::Dummy(ImVec2(0, 3));
                        MapleC::CustomInputInt("##HPValue", &Base::Data::iHPValue);
                        ImGui::Dummy(ImVec2(0, 15));
                        MapleC::CCheckbox("Auto MP", &Base::Data::bAutoMP);
                        ImGui::Dummy(ImVec2(0, 15));
                        ImGui::Text("MP Value");
                        ImGui::Dummy(ImVec2(0, 3));
                        MapleC::CustomInputInt("##MPValue", &Base::Data::iMPValue);
                    }
                    ImGui::EndChild();

                    ImGui::SameLine();

                    ImGui::BeginChild("Attacks", ImVec2(330, 200), true);
                    {
                        ImGui::Text("Attacks");
                        ImGui::Separator();
                        ImGui::Dummy(ImVec2(0, 3));
                        MapleC::CCheckbox("Auto Attack", &Base::Data::bAutoAttack);
                        ImGui::Dummy(ImVec2(0, 15));
                        ImGui::Text("Attack Keybind");
                        ImGui::Dummy(ImVec2(0, 12));
                        MapleC::KeyBindButton("##AttackKeybind", &Base::Data::iAttackKey);
                        ImGui::Dummy(ImVec2(0, 15));
                        ImGui::Text("Attack Delay");
                        ImGui::Dummy(ImVec2(0, 3));
                        MapleC::CustomInputInt("##AttackDelay", &Base::Data::iAttackDelay);
                    }
                    ImGui::EndChild();
                }
                ImGui::Dummy(ImVec2(0, 15));
                {
                    ImGui::BeginChild("Evasion", ImVec2(330, 200), true);
                    {
                        ImGui::Text("Evasion");
                        ImGui::Separator();
                        ImGui::Dummy(ImVec2(0, 3));
                        MapleC::CCheckbox("Evasion",     &Base::Data::bEvasion);
                        ImGui::Dummy(ImVec2(0, 15));
                        MapleC::CCheckbox("Next Map CC", &Base::Data::bNextMapCC);
                    }
                    ImGui::EndChild();

                    ImGui::SameLine();

                    ImGui::BeginChild("Other Settings", ImVec2(330, 200), true);
                    {
                        ImGui::Text("Other Settings");
                        ImGui::Separator();
                        ImGui::Dummy(ImVec2(0, 15));
                        MapleC::CCheckbox("Auto Buff",       &Base::Data::bAutoBuff);
                        ImGui::Dummy(ImVec2(0, 15));
                        MapleC::CCheckbox("Auto Rune",       &Base::Data::bAutoRune);
                        ImGui::Dummy(ImVec2(0, 15));
                        MapleC::CCheckbox("Auto AP",         &Base::Data::bAutoAP);
                        ImGui::Dummy(ImVec2(0, 15));
                        MapleC::CCheckbox("Auto Pet Feed",   &Base::Data::bAutoPetFeed);
                        ImGui::Dummy(ImVec2(0, 15));
                        MapleC::CCheckbox("Auto Blue Boxes", &Base::Data::bAutoBlueBoxes);
                    }
                    ImGui::EndChild();
                }
                break;
            }

            case MapleC::MenuTab::Hacks:
            {
                ImGui::Spacing();
                ImGui::TextColored(ImVec4(0.41f, 0.44f, 0.95f, 1.0f), "HACKS");
                MapleC::DrawCyberSeparator();
                ImGui::Dummy(ImVec2(0, 15));

                ImGui::BeginChild("General", ImVec2(320, 250), true);
                {
                    ImGui::Text("General");
                    ImGui::Separator();
                    ImGui::Dummy(ImVec2(0, 15));

                    // Checkbox solamente
                    MapleC::CCheckbox("Godmode", &Base::Data::bGodmode);
                    ImGui::Dummy(ImVec2(0, 15));
                    MapleC::CCheckbox("Pet Loot",         &Base::Data::bPetLoot);
                    ImGui::Dummy(ImVec2(0, 15));
                    MapleC::CCheckbox("FMA", &Base::Data::bFMA);
                    ImGui::Dummy(ImVec2(0, 15));
                    MapleC::CCheckbox("Mob Disarm", &Base::Data::bMobDisarm);
                    ImGui::Dummy(ImVec2(0, 15));
                    static void* target = (void*)((uintptr_t)mem::in::get_module("Maplestory.exe").base + 0x35EBDD9);
                    static mem::byte_t orig[2]{};
                    static bool saved = false;

                    if (!saved)
                    {
                        mem::in::read(target, orig, 2);
                        saved = true;
                    }

                    if (Base::Data::bMobDisarm)
                    {
                        mem::byte_t patch[2] = { 0x90, 0xE9 };
                        mem::in::protect(target, 2, PAGE_EXECUTE_READWRITE);
                        mem::in::write(target, patch, 2);
                    }
                    else
                    {
                        mem::in::protect(target, 2, PAGE_EXECUTE_READWRITE);
                        mem::in::write(target, orig, 2);
                    }

                    MapleC::CCheckbox("Mob Aggro",        &Base::Data::bMobAggro);
                    ImGui::Dummy(ImVec2(0, 15));
                    MapleC::CCheckbox("Unlimited Attack", &Base::Data::bUnlimitedAttack);
                    ImGui::Dummy(ImVec2(0, 15));
                    MapleC::CCheckbox("Pet Speed",        &Base::Data::bPetSpeed);
                    ImGui::Dummy(ImVec2(0, 15));
                    if (MapleC::CCheckbox("No Delay", &Base::Data::bNoDelay)) {
                        void* a = (void*)0x14555123;
                        constexpr size_t sz = 2;
                        static BYTE orig[sz]{};
                        static bool captured = false;
                        DWORD p; VirtualProtect(a, sz, 0x40, &p);
                        if (!captured) memcpy(orig, a, sz), captured = true;
                        Base::Data::bNoDelay ? memset(a, 0x90, sz) : memcpy(a, orig, sz);
                    }
                    ImGui::Dummy(ImVec2(0, 15));
                    MapleC::CCheckbox("Mob Freeze", &Base::Data::bMobFreeze);
                }
                ImGui::EndChild();

                ImGui::SameLine();
                ImGui::BeginChild("Skill Injection", ImVec2(430, 220), true);
                {
                    ImGui::Text("Skill Injection");
                    ImGui::Separator();
                    ImGui::Dummy(ImVec2(0, 15));
                    MapleC::CCheckbox("Skill Injection", &Base::Data::bSkillInjection);
                    ImGui::Dummy(ImVec2(0, 15));
                    MapleC::CDropD("##SkillType", &Base::Data::iSkillType, { "Melee", "Magic", "Bow", "Skill" });
                    ImGui::Dummy(ImVec2(0, 15));
                    MapleC::CustomInputInt("##SkillDelay", &Base::Data::iSkillDelay);
                    ImGui::Dummy(ImVec2(0, 15));
                    MapleC::CustomInputInt("##SkillID", &Base::Data::iSkillID);
                    ImGui::Dummy(ImVec2(0, 15));
                    DWORD skillID = 0;
                    uintptr_t address = 0x147D19D90;
                    if (!IsBadReadPtr((void*)address, sizeof(DWORD)))
                        skillID = *(DWORD*)address;
                    ImGui::Text("Skill ID: 0x%02X | %u", skillID, skillID);
                }
                ImGui::EndChild();

                ImGui::Dummy(ImVec2(0, 15));

                ImGui::BeginChild("Kami", ImVec2(320, 220), true);
                {
                    ImGui::Text("Kami");
                    ImGui::Separator();
                    ImGui::Dummy(ImVec2(0, 15));
                    MapleC::CCheckbox("Kami",      &Base::Data::bKami);
                    ImGui::Dummy(ImVec2(0, 15));
                    MapleC::CCheckbox("Kami Loot", &Base::Data::bKamiLoot);
                    ImGui::Dummy(ImVec2(0, 15));
                    MapleC::CustomInputInt("##KamiXOffset", &Base::Data::iKamiX);
                    ImGui::Dummy(ImVec2(0, 15));
                    MapleC::CustomInputInt("##KamiYOffset", &Base::Data::iKamiY);
                    ImGui::Dummy(ImVec2(0, 15));
                    MapleC::CDropD("##KamiType", &Base::Data::iKamiType, { "Random", "Fixed", "Random speed" });
                }
                ImGui::EndChild();
                break;
            }

            case MapleC::MenuTab::Map:
            {
                ImGui::Spacing();
                ImGui::TextColored(ImVec4(0.41f, 0.44f, 0.95f, 1.0f), "MAP");
                MapleC::DrawCyberSeparator();
                ImGui::Dummy(ImVec2(0, 10));
                break;
            }

            case MapleC::MenuTab::Settings:
            {
                ImGui::Spacing();
                ImGui::TextColored(ImVec4(0.41f, 0.44f, 0.95f, 1.0f), "SETTINGS");
                MapleC::DrawCyberSeparator();
                ImGui::Dummy(ImVec2(0, 5));
                if (MapleC::CButton("Unload", ImVec2(120, 35)))
                    Data::ToDetach = true;
                ImGui::Dummy(ImVec2(0, 25));
                break;
            }
            }
        }
        ImGui::EndChild();
        ImGui::End();
    }

    if (g_CustomFont)
        ImGui::PopFont();

    ImGui::EndFrame();
    ImGui::Render();

    Data::pContext->OMSetRenderTargets(1, &Data::mainRenderTargetView, nullptr);
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

    if (Data::ToDetach)
        Base::Detach();

    return Data::oPresent(pSwapChain, SyncInterval, Flags);
}
