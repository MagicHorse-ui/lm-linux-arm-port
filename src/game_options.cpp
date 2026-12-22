#include "game_options.hpp"

#include "gcrt/input.hpp"
#include "gcrt/runtime.hpp"

#include <spo.hpp>

#include <cstdio>

namespace lm::options {
namespace {

// Guest RAM (USA).
constexpr std::uint32_t scene_address = 0x804d80a0;    // 2 in play
constexpr std::uint32_t view_address = 0x804d80c4;     // 0 the room, 1 pause, 2 map, 3 items, 4 looking around
constexpr std::uint32_t script_address = 0x803d2d4c;   // the running event's next command, 0 without one

std::atomic<int> stick_up{0};     // 1: aims up
std::atomic<int> flashlight{0};   // 1: B toggles it

std::uint8_t mirrored(std::uint8_t axis) { return static_cast<std::uint8_t>(axis ? 256 - axis : 255); }

bool b_held = false, flashlight_off = false;

// The game keeps the flashlight off while B is held.
void toggle_flashlight(gcrt::PadState& pad, bool in_room) {
    const bool b = pad.buttons & gcrt::PAD_B;
    if (in_room) {
        if (b && !b_held) flashlight_off = !flashlight_off;
        pad.buttons = static_cast<std::uint16_t>(flashlight_off ? pad.buttons | gcrt::PAD_B : pad.buttons & ~gcrt::PAD_B);
    }
    b_held = b;
}

} // namespace

void register_page() {
    static const char* const directions[] = {"Aims down (GameCube)", "Aims up"};
    static const char* const flashlight_modes[] = {"Hold for off (GameCube)", "Press for on/off"};
    spo::page game("game", "Game");
    game.choice("stick_up", "Right stick up", "Also for both sticks when looking around with the Game Boy Horror", directions, stick_up)
        .choice("flashlight", "Flashlight button", "Left face button (GameCube B)", flashlight_modes, flashlight);
    if (game.result() != SPO_OK) std::printf("Overlay: Game tab incomplete (error %d)\n", int(game.result()));
}

void adjust(gcrt::PadState& pad) {
    const bool playing = gcrt::read32(scene_address) == 2;
    if (!playing || flashlight != 1) flashlight_off = false;
    if (!playing) return;
    const std::uint32_t view = gcrt::read32(view_address);
    if (stick_up == 1) {
        pad.cstick_y = mirrored(pad.cstick_y);
        if (view == 4) pad.stick_y = mirrored(pad.stick_y);
    }
    if (flashlight == 1) toggle_flashlight(pad, view == 0 && !gcrt::read32(script_address));
}

} // namespace lm::options
