// Portable regression test for the media activation word shared with the helper.
#include "../src/spotify_selection.hpp"
#include <cassert>
#include <iostream>

int main() {
    using fm::SpotifySelection;
    SpotifySelection controller, helper;
    controller.preferences("browser", true);
    controller.apple_preferences("window", false);
    controller.tidal_preferences("auto", true);
    controller.ytm_preferences(true);
    constexpr std::string_view players[] = {"auto", "browser", "window", "auto", "app"};
    constexpr bool launch[] = {false,true,false,true,true};
    for (int cycle=0; cycle<1000; ++cycle) {
        for (int target=0; target<=4; ++target) {
            auto word = controller.select(target);
            helper.receive(word);
            assert(helper.target(helper.current())==target);
            assert(helper.player(word)==players[target]);
            assert(helper.launch(word)==launch[target]);
            assert(!helper.should_launch(word,false,false));
            assert(helper.should_launch(word,true,false)==(target==3 || target==4));
            assert(controller.select(target)==word);
        }
    }
    auto before=controller.current();
    controller.ytm_preferences(false);
    assert(controller.select(4)==before);
    controller.select(0);
    auto after=controller.select(4);
    assert(after!=before && controller.target(after)==4 && !controller.launch(after));
    assert(controller.target(controller.select(-1))==0);
    assert(controller.target(controller.select(5))==0);
    std::cout << "PASS: five media targets, 5000 transitions, helper mirroring, and launch policies\n";
}
