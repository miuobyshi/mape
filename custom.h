#pragma once
#include <imgui/imgui.h>
#include <vector>
#include <random>
#include <string>
#include <sstream>
extern                   ImFont* g_CustomFont;
namespace FontAwesome {
    constexpr const char* EYE = "\xEF\x81\xAE";
    constexpr const char* HEART_PULSE = "\xEF\x87\x9E";
    constexpr const char* SHIELD_HALVED = "\xEF\x8F\xAD";
    constexpr const char* TOOLBOX = "\xEF\x95\x92";
    constexpr const char* USER = "\xEF\x80\x87";
    constexpr const char* BOLT = "\xEF\x83\xA7";
    constexpr const char* CROSSHAIRS = "\xEF\x81\x9B";
    constexpr const char* SYNC = "\xEF\x80\xA1";
    constexpr const char* MAGIC = "\xEF\x83\x90";
    constexpr const char* ROCKET = "\xEF\x84\xB5";
    constexpr const char* SHIELD = "\xEF\x84\xB2";

    bool LoadIcons(ImFontAtlas* atlas, float size_px = 13.0f);
}

namespace MapleC::QuantumCore {
    struct Particle {
        ImVec2 pos;
        ImVec2 velocity;
        float energy;
        float lifetime;
        ImU32 color;
    };

    extern std::mt19937 rng;
    extern std::vector<Particle> particles;

    ImU32 EnergyColor(float t);
    void CreateExplosion(ImVec2 epicenter, int count = 25);
}

namespace MapleC {
    bool CButton(const char* label, const ImVec2& size = ImVec2(0, 0));
    bool CCheckbox(const char* label, bool* state);
    bool KeyBindButton(const char* label, int* key);
    void DrawQuantumBackground(ImDrawList* drawList, const ImVec2& pos, const ImVec2& size);
    void DrawCyberSeparator(float width = -1.0f);
    enum class MenuTab { Autos, Hacks, Map, Settings };
    bool TabButton(const char* label, MenuTab tab, MenuTab& current_tab, const ImVec2& size = ImVec2(0, 0));
    bool CustomInputInt(const char* label, int* v, ImGuiInputTextFlags flags = 0);
    bool CDropD(const char* label, int* current_index, const std::vector<std::string>& items);
}

namespace Utils {
    template<typename... Args>
    std::string BuildString(Args&&... args) {
        std::ostringstream oss;
        ((oss << std::forward<Args>(args)), ...);
        return oss.str();
    }
}