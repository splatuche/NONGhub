#include <Geode/Geode.hpp>

using namespace geode::prelude;

$on_mod(Loaded) {
    log::info("NONGHub v{} loaded.", Mod::get()->getVersion().toString());
}
