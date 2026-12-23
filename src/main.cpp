#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/utils/file.hpp>
#include <Geode/loader/Dirs.hpp>

#include <algorithm>
#include <cctype>
#include <string>

using namespace geode::prelude;

namespace {
    std::string savedKey(int levelID) {
        return "level-audio-" + std::to_string(levelID);
    }

    void showImportMessage(char const* title, char const* message) {
        FLAlertLayer::create(title, message, "OK")->show();
    }

    void importAudioForLevel(int levelID) {
        geode::utils::file::FilePickOptions options;
        options.filters.push_back({
            "Audio files",
            {"mp3", "ogg", "wav"}
        });

        geode::async::spawn(
            geode::utils::file::pick(geode::utils::file::PickMode::OpenFile, std::move(options)),
            [levelID](geode::utils::file::PickResult result) {
                if (!result) {
                    showImportMessage("NONGHub", "The file picker could not be opened.");
                    return;
                }

                auto selected = std::move(result).unwrap();
                if (!selected) {
                    return; // The player cancelled the picker.
                }

                auto extensionView = selected->extension();
                if (!extensionView) {
                    showImportMessage("NONGHub", "The selected file has no supported audio extension.");
                    return;
                }
                std::string extension(*extensionView);
                std::transform(extension.begin(), extension.end(), extension.begin(),
                    [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

                if (extension != ".mp3" && extension != ".ogg" && extension != ".wav") {
                    showImportMessage("NONGHub", "Please choose an MP3, OGG, or WAV audio file.");
                    return;
                }

                auto bytes = geode::utils::file::readBinary(*selected);
                if (!bytes) {
                    showImportMessage("NONGHub", "NONGHub could not read that audio file.");
                    return;
                }

                auto folder = geode::dirs::getModsSaveDir() / "splatuche.nonghub" / "audio";
                auto madeFolder = geode::utils::file::createDirectoryAll(folder);
                if (!madeFolder) {
                    showImportMessage("NONGHub", "NONGHub could not create its audio folder.");
                    return;
                }

                auto destination = folder / (std::to_string(levelID) + extension);
                auto data = std::move(bytes).unwrap();
                auto written = geode::utils::file::writeBinary(destination, data);
                if (!written) {
                    showImportMessage("NONGHub", "NONGHub could not save the selected audio file.");
                    return;
                }

                Mod::get()->setSavedValue(savedKey(levelID), destination.string());
                showImportMessage("NONGHub", "Audio imported and saved for this level! Music replacement is the next step.");
                log::info("NONGHub: imported audio for level {}", levelID);
            }
        );
    }
}

class $modify(NONGHubLevelInfoLayer, LevelInfoLayer) {
    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) {
            return false;
        }

        auto winSize = CCDirector::get()->getWinSize();
        auto menu = CCMenu::create();
        if (!menu) {
            log::warn("NONGHub: failed to create the button menu.");
            return true;
        }

        menu->setPosition({winSize.width / 2.f, 35.f});
        this->addChild(menu, 100);

        int levelID = level ? level->m_levelID : 0;
        auto button = CCMenuItemExt::createSpriteExtra(
            ButtonSprite::create("NONGHub"),
            [levelID](CCMenuItemSpriteExtra*) {
                importAudioForLevel(levelID);
            }
        );

        if (!button) {
            log::warn("NONGHub: failed to create the level info button.");
            return true;
        }

        button->setID("nonghub-button"_spr);
        menu->addChild(button);
        menu->updateLayout();

        log::info("NONGHub: level info button created for level {}", levelID);
        return true;
    }
};
