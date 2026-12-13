#include <pl/Mod.hpp>
#include <pl/ModMenu.hpp>

namespace {
constexpr char kIcon[] = R"svg(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 22 22" shape-rendering="crispEdges">
<path fill="#000" d="M1 0h20v1h1v20h-1v1H1v-1H0V1h1z"/>
<path fill="#686868" d="M2 1h18v1h1v18H1V2h1z"/>
<path fill="#3a3a3c" d="M1 19h19v2H2v-1H1z"/>
<path fill="#808080" d="M4 3h14v1h1v12h-1v1H4v-1H3V4h1z"/>
<path fill="#000" d="M6 5h9v2H8v2h2v1H9v1H8v1H6v-1H5v-1H4V9h2zM14 8h2v1h1v1h1v1h-2v4H7v-2h7v-2h-2v-1h1V9h1z"/>
</svg>)svg";

class SwapHands {
public:
  static SwapHands &instance() {
    static SwapHands mod;
    return mod;
  }
  SwapHands() : mSelf(*ll::mod::NativeMod::current()) {}

  bool load() { return true; }

  bool enable() {
    bool ok = pl::modmenu::ModuleBuilder("swap_hands.module", "Swap Hands")
        .modId(mSelf.getId())
        .description("Swap main hand and off-hand")
        .defaultEnabled(true)
        .registerModule();
    if (!ok) return false;

    return pl::modmenu::ButtonBuilder("swap_hands.button", "Swap Hands")
        .moduleId("swap_hands.module")
        .modId(mSelf.getId())
        .label("F")
        .svgIcon(kIcon)
        .androidKeyCode(34) // Android KEYCODE_F
        .behavior(pl::modmenu::ButtonBehavior::Click)
        .registerButton();
  }

  bool disable() {
    pl::modmenu::unregisterButton("swap_hands.button");
    pl::modmenu::unregisterModule("swap_hands.module");
    return true;
  }

private:
  ll::mod::NativeMod &mSelf;
};
} // namespace

PL_REGISTER_MOD(SwapHands, SwapHands::instance())
