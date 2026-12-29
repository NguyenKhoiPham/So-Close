#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(PlayLayer) {
    void destroyPlayer(PlayerObject* player, GameObject* object) {
        bool wasDead = player->m_isDead;
        int percent = this->getCurrentPercentInt();

        PlayLayer::destroyPlayer(player, object);

        // chỉ xử lý khi nhân vật vừa chết thật, và không phải platformer
        if (wasDead || !player->m_isDead) return;
        if (m_level->isPlatformer()) return;

        // đọc cài đặt
        if (!Mod::get()->getSettingValue<bool>("enabled")) return;
        auto minPercent = Mod::get()->getSettingValue<int64_t>("min-percent");
        if (percent < minPercent) return;

        static char const* messages[] = {
            "So close!",
            "You almost had it!",
            "Just a little more!",
            "Keep going, you got this!",
            "Next attempt is the one!"
        };

        auto text = fmt::format("{}% - {}", percent, messages[rand() % 5]);
        Notification::create(text, NotificationIcon::Info, 1.5f)->show();
    }
};