#include <Geode/modify/LevelEditorLayer.hpp>

using namespace geode::prelude;

#define STOPPED_AT "stopped-at-label"_spr

class $modify(MyLevelEditorLayer, LevelEditorLayer) {
	struct Fields {
		~Fields() {
			geode::OverlayManager::get()->removeChildByID(STOPPED_AT);
		}
	};
	bool init(GJGameLevel* level, bool noUI) {
		if (!LevelEditorLayer::init(level, noUI)) return false;
		CCLabelBMFont* foo = CCLabelBMFont::create("Stopped at: 0", "chatFont.fnt");
		foo->setID(STOPPED_AT);
		foo->setPosition((foo->getScaledContentSize() / 2.f) + CCSize{2.5f, 2.5f});
		geode::OverlayManager::get()->addChild(foo);
		return true;
	}
	void onStopPlaytest() {
		LevelEditorLayer::onStopPlaytest();
		FMOD::Channel* channel;
		FMOD_RESULT result;

		unsigned int i = 0;

		result = FMODAudioEngine::get()->m_backgroundMusicChannel->getChannel(index, &channel);
		if (result != FMOD_OK) {
			return;
		}

		result = channel->getPosition(&i, FMOD_TIMEUNIT_MS);

		if (auto label = typeinfo_cast<CCLabelBMFont*>(geode::OverlayManager::get()->getChildByID(STOPPED_AT))) {
			label->setString(fmt::format("Stopped at: {}", i).c_str());
		}
	}
};