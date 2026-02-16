#define IMGUI_DEFINE_MATH_OPERATORS
#include "custom.h"
#include <imgui/imgui_internal.h>
#include <imgui/imgui.h>
#include <random>
#include <algorithm>
#include <windows.h>
#define _CRT_SECURE_NO_WARNINGS

#ifndef IM_PI
#define IM_PI 3.14159265358979323846f
#endif



namespace MapleC::QuantumCore {
    std::mt19937 rng{ std::random_device{}() };
    std::vector<Particle> particles;

    ImU32 EnergyColor(float t) {
        return IM_COL32(
            static_cast<uint8_t>(127 + 127 * sinf(t * 2.1f)),
            static_cast<uint8_t>(127 + 127 * sinf(t * 3.3f)),
            static_cast<uint8_t>(127 + 127 * sinf(t * 1.7f)),200);
    }

    ImU32 EnergyColor(float t, float alpha) {
        if (alpha < 0.0f) alpha = 0.0f;
        if (alpha > 1.0f) alpha = 1.0f;

        uint8_t r = static_cast<uint8_t>(127 + 127 * sinf(t * 2.1f));
        uint8_t g = static_cast<uint8_t>(127 + 127 * sinf(t * 3.3f));
        uint8_t b = static_cast<uint8_t>(127 + 127 * sinf(t * 1.7f));
        uint8_t a = static_cast<uint8_t>(255.0f * alpha);

        return IM_COL32(r, g, b, a);
    }

    void CreateExplosion(ImVec2 epicenter, int count) {
        std::uniform_real_distribution<float> dist(-1.0f, 1.0f);
        for (int i = 0; i < count; ++i) {
            particles.push_back({epicenter,ImVec2(dist(rng) * 8.0f, dist(rng) * 8.0f),1.0f + std::abs(dist(rng)),1.0f,
                EnergyColor(static_cast<float>(ImGui::GetTime()))
 });
        }
    }

}

bool FontAwesome::LoadIcons(ImFontAtlas* atlas, float size_px) {
    static const ImWchar ranges[] = { 0xE000, 0xF8FF, 0 };
    ImFontConfig config;
    config.MergeMode = true;
    config.GlyphMinAdvanceX = size_px;
    return atlas->AddFontFromFileTTF(
        "C:\\Windows\\Fonts\\arial.ttf",
        size_px,
        &config,
        ranges
    ) != nullptr;
}

namespace MapleC {
    bool TabButton(const char* label, MenuTab tab, MenuTab& current_tab, const ImVec2& size) {
        const bool active = (current_tab == tab);
        ImGui::PushID(label);

        const ImVec2 pos = ImGui::GetCursorScreenPos();
        const ImVec2 actual_size = size.x == 0 ? ImVec2(ImGui::CalcTextSize(label).x + 40, 35) : size;
        const ImRect bb(pos, pos + actual_size);

        bool hovered, held;
        bool pressed = ImGui::ButtonBehavior(bb, ImGui::GetID(label), &hovered, &held);
        if (pressed) current_tab = tab;

        ImDrawList* draw_list = ImGui::GetWindowDrawList();
        const float rounding = 6.0f;
        ImU32 bg_color = active ? IM_COL32(104, 113, 241, 255) : (hovered ? IM_COL32(80, 80, 80, 255) : IM_COL32(50, 50, 50, 255));

        draw_list->AddRectFilled(bb.Min, bb.Max, bg_color, rounding);
        draw_list->AddRect(bb.Min, bb.Max, IM_COL32(200, 204, 212, 255), rounding, 0, 2.0f);

        if (active) {
            draw_list->AddRectFilled(
                ImVec2(bb.Min.x, bb.Max.y - 3),
                ImVec2(bb.Max.x, bb.Max.y),
                IM_COL32(255, 255, 255, 255),
                rounding
            );
        }

        const ImVec2 text_size = ImGui::CalcTextSize(label);
        const ImVec2 text_pos = bb.Min + (actual_size - text_size) * 0.5f;
        draw_list->AddText(text_pos, IM_COL32(255, 255, 255, 255), label);

        ImGui::PopID();
        return pressed;
    }


    bool MapleC::CustomInputInt(const char* label, int* v, ImGuiInputTextFlags flags)
    {
        ImGui::PushID(label);

        ImGui::SetNextItemWidth(120.0f);

        char buf[64];
        snprintf(buf, sizeof(buf), "%d", *v);

        ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.15f, 0.15f, 0.15f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImVec4(0.20f, 0.20f, 0.20f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ImVec4(0.25f, 0.25f, 0.25f, 1.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 6.0f); 
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(8, 4)); 

        bool changed = ImGui::InputText("##value", buf, IM_ARRAYSIZE(buf),
            ImGuiInputTextFlags_CharsDecimal | flags);
        ImGui::PopStyleVar(2);
        ImGui::PopStyleColor(3);

        if (changed) {
            *v = atoi(buf);
        }

        ImGui::PopID();
        return changed;
    }


    bool CButton(const char* label, const ImVec2& size) {
        ImGui::PushID(label);
        const ImVec2 pos = ImGui::GetCursorScreenPos();
        ImRect bb(pos, ImVec2(pos.x + size.x, pos.y + size.y));

        bool hovered, held;
        bool pressed = ImGui::ButtonBehavior(bb, ImGui::GetID(label), &hovered, &held);

        ImDrawList* draw_list = ImGui::GetWindowDrawList();
        const float rounding = 6.0f; 
        ImU32 bg_color = hovered ? IM_COL32(80, 80, 80, 255) : IM_COL32(50, 50, 50, 255);
        ImU32 border_color = IM_COL32(104, 113, 241, 255); 

        draw_list->AddRectFilled(bb.Min, bb.Max, bg_color, rounding);
        draw_list->AddRect(bb.Min, bb.Max, border_color, rounding, 0, 2.0f);

        const ImVec2 text_size = ImGui::CalcTextSize(label);
        const ImVec2 text_pos = bb.Min + (size - text_size) * 0.5f;
        draw_list->AddText(text_pos, IM_COL32(255, 255, 255, 255), label);

        ImGui::PopID();
        return pressed;
    }


    bool CCheckbox(const char* label, bool* state) {
        ImGui::PushID(label);

        const float size = 17.0f; 
        const ImVec2 pos = ImGui::GetCursorScreenPos();
        float spacing = ImGui::GetStyle().ItemInnerSpacing.x;
        float textWidth = ImGui::CalcTextSize(label).x;

        ImRect bb(pos, ImVec2(pos.x + size + spacing + textWidth, pos.y + size));

        bool hovered, held;
        bool pressed = ImGui::ButtonBehavior(bb, ImGui::GetID(label), &hovered, &held);
        if (pressed)
            *state = !*state;

        ImDrawList* draw_list = ImGui::GetWindowDrawList();
        ImVec2 center(pos.x + size * 0.5f, pos.y + size * 0.5f);

        // Colors
        ImU32 border_color = IM_COL32(200, 204, 212, 255); 
        ImU32 bg_color = IM_COL32(45, 45, 45, 255);       
        ImU32 check_color = IM_COL32(255, 255, 255, 255);  

        if (*state) {
            bg_color = IM_COL32(104, 113, 241, 255); 
            border_color = IM_COL32(104, 113, 241, 255); 
        }

        draw_list->AddRectFilled(pos, ImVec2(pos.x + size, pos.y + size), bg_color, 3.0f);
        draw_list->AddRect(pos, ImVec2(pos.x + size, pos.y + size), border_color, 3.0f, 0, 2.0f);

        if (*state) {
            float scale = held ? 0.85f : (hovered ? 1.1f : 1.0f); 
            float thickness = 2.0f;

            draw_list->AddLine(
                ImVec2(pos.x + 5.0f * scale, pos.y + 9.0f * scale),
                ImVec2(pos.x + 8.0f * scale, pos.y + 12.0f * scale),
                check_color, thickness
            );
            draw_list->AddLine(
                ImVec2(pos.x + 8.0f * scale, pos.y + 12.0f * scale),
                ImVec2(pos.x + 14.0f * scale, pos.y + 5.0f * scale),
                check_color, thickness
            );
        }

        ImGui::RenderText(ImVec2(pos.x + size + spacing, pos.y + size * 0.5f - ImGui::CalcTextSize(label).y * 0.5f), label);

        ImGui::PopID();
        return pressed;
    }

    bool KeyBindButton(const char* label, int* key) {
        static int capture_key = -1;
        bool result = false;

        ImGui::PushID(label);
        const ImVec2 pos = ImGui::GetCursorScreenPos();
        const ImVec2 size = ImVec2(50, 30);
        ImGui::InvisibleButton(label, size, ImGuiButtonFlags_MouseButtonLeft);

        if (ImGui::IsItemActive()) {
            if (capture_key == -1) {
                for (int i = 0; i < 256; i++) {
                    if (GetAsyncKeyState(i) & 0x8000) {
                        *key = i;
                        capture_key = i;
                        result = true;
                        break;
                    }
                }
            }
        }
        else {
            capture_key = -1;
        }

        ImDrawList* draw_list = ImGui::GetWindowDrawList();
        const double t = ImGui::GetTime();

        ImU32 bg_color = IM_COL32(45, 45, 45, 255);   
        ImU32 border_color = IM_COL32(200, 204, 212, 255); 
        ImU32 active_color = IM_COL32(104, 113, 241, 255); 
        ImU32 text_color = IM_COL32(255, 255, 255, 255); 

        if (ImGui::IsItemActive()) {
            border_color = active_color;
            bg_color = IM_COL32(80, 80, 220, 255); 
        }
        else if (ImGui::IsItemHovered()) {
            bg_color = IM_COL32(60, 60, 60, 255);
        }

        draw_list->AddRectFilled(pos, pos + size, bg_color, 6.0f);
        draw_list->AddRect(pos, pos + size, border_color, 6.0f, 0, 2.0f);

        char buf[64];
        if (*key == 0) {
            strcpy_s(buf, sizeof(buf), "None");
        }
        else {
            LONG lParam = (*key << 16);
            if (*key == VK_RMENU || *key == VK_RCONTROL || *key == VK_NUMPAD0) {
                lParam |= (1 << 24); 
            }
            GetKeyNameTextA(lParam, buf, sizeof(buf));
        }

        const ImVec2 text_size = ImGui::CalcTextSize(buf);
        draw_list->AddText(pos + (size - text_size) * 0.5f, text_color, buf);

        ImGui::PopID();
        return result;
    }

    bool CDropD(const char* label, int* current_index, const std::vector<std::string>& items) {
        bool value_changed = false;
        ImGui::PushID(label);

        const ImVec2 size = ImVec2(120, 30); 
        const ImVec2 pos = ImGui::GetCursorScreenPos();
        ImDrawList* draw_list = ImGui::GetWindowDrawList();
        ImGui::SetNextItemWidth(size.x);

        if (ImGui::BeginCombo(label, items[*current_index].c_str(), ImGuiComboFlags_NoArrowButton)) {
            for (int i = 0; i < items.size(); ++i) {
                bool is_selected = (*current_index == i);
                if (ImGui::Selectable(items[i].c_str(), is_selected)) {
                    *current_index = i;
                    value_changed = true;
                }
                if (is_selected) {
                    ImGui::SetItemDefaultFocus();
                }
            }
            ImGui::EndCombo();
        }

        bool hovered = ImGui::IsItemHovered();
        bool active = ImGui::IsItemActive();

        ImU32 bg_color = IM_COL32(45, 45, 45, 255);    
        ImU32 border_color = IM_COL32(200, 204, 212, 255);
        ImU32 active_color = IM_COL32(104, 113, 241, 255); 

        if (active) {
            border_color = active_color;
            bg_color = IM_COL32(80, 80, 220, 255);
        }
        else if (hovered) {
            bg_color = IM_COL32(60, 60, 60, 255);
        }

        draw_list->AddRectFilled(pos, pos + size, bg_color, 6.0f);
        draw_list->AddRect(pos, pos + size, border_color, 6.0f, 0, 2.0f);

        const ImVec2 text_size = ImGui::CalcTextSize(items[*current_index].c_str());
        draw_list->AddText(pos + ImVec2((size.x - text_size.x) * 0.5f, (size.y - text_size.y) * 0.5f),
            IM_COL32(255, 255, 255, 255), items[*current_index].c_str());
        ImGui::PopID();
        return value_changed;
    }


    void DrawQuantumBackground(ImDrawList* draw_list, const ImVec2& pos, const ImVec2& size)
    {

        ImU32 topColor = IM_COL32(30, 30, 30, 255);  
        ImU32 bottomColor = IM_COL32(20, 20, 20, 255); 

        draw_list->AddRectFilledMultiColor(
            pos,
            ImVec2(pos.x + size.x, pos.y + size.y),
            topColor,       // top-left
            topColor,       // top-right
            bottomColor,    // bottom-right
            bottomColor     // bottom-left
        );

        const float cornerRadius = 6.0f;
        ImU32 borderColor = IM_COL32(60, 60, 60, 255);
        draw_list->AddRect(
            pos,
            ImVec2(pos.x + size.x, pos.y + size.y),
            borderColor,
            cornerRadius,
            0,
            1.0f
        );
    }

    void DrawCyberSeparator(float width) {
        ImDrawList* draw_list = ImGui::GetWindowDrawList();
        ImGuiWindow* window = ImGui::GetCurrentWindow();

        if (width < 0.0f)
            width = ImGui::GetContentRegionAvail().x;

        const ImVec2 start_pos = ImGui::GetCursorScreenPos();
        const float line_thickness = 2.0f; 
        const float gradient_size = 6.0f;   
        const float glow_intensity = 5.0f;  

        ImU32 col_main = ImGui::GetColorU32(ImVec4(104 / 255.0f, 113 / 255.0f, 241 / 255.0f, 1.0f));
        ImU32 col_glow = ImGui::GetColorU32(ImVec4(104 / 255.0f, 113 / 255.0f, 241 / 255.0f, 0.2f));
        ImU32 col_shadow = ImGui::GetColorU32(ImVec4(40 / 255.0f, 40 / 255.0f, 40 / 255.0f, 0.5f));  

        draw_list->AddLine(
            ImVec2(start_pos.x, start_pos.y + line_thickness),
            ImVec2(start_pos.x + width, start_pos.y + line_thickness),
            col_main,
            line_thickness
        );

        draw_list->AddRectFilledMultiColor(
            ImVec2(start_pos.x, start_pos.y),
            ImVec2(start_pos.x + width, start_pos.y + glow_intensity),
            col_glow, col_glow, IM_COL32(0, 0, 0, 0), IM_COL32(0, 0, 0, 0)
        );

        draw_list->AddRectFilledMultiColor(
            ImVec2(start_pos.x, start_pos.y + line_thickness + 1),
            ImVec2(start_pos.x + width, start_pos.y + line_thickness + gradient_size),
            IM_COL32(0, 0, 0, 0), IM_COL32(0, 0, 0, 0), col_shadow, col_shadow
        );

        static std::random_device rd;
        static std::mt19937 gen(rd());
        static std::uniform_real_distribution<> dis(0.0, 1.0);

        if (dis(gen) < 0.1f) { 
            float particle_x = start_pos.x + width * static_cast<float>(dis(gen));
            draw_list->AddCircleFilled(
                ImVec2(particle_x, start_pos.y + line_thickness),
                3.0f,
                ImGui::GetColorU32(ImVec4(1.0f, 0.8f, 1.0f, 0.9f)) 
            );
        }
        ImGui::Dummy(ImVec2(width, gradient_size + line_thickness));
    }
}