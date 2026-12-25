#include <Geode/modify/LevelEditorLayer.hpp>

using namespace geode::prelude;

#define STOPPED_AT "stopped-at-label"_spr

class $modify(MyLevelEditorLayer, LevelEditorLayer) {
	struct Fields {
		CCLabelBMFont* label {};
	};
	bool init(GJGameLevel* level, bool noUI) {
		if (!LevelEditorLayer::init(level, noUI)) return false;
		CCLabelBMFont* foo = CCLabelBMFont::create("Stopped at: 0", "chatFont.fnt");
		foo->setID(STOPPED_AT);
		foo->setPosition((foo->getScaledContentSize() / 2.f) + CCSize{2.5f, 2.5f});
		this->m_editorUI->addChild(foo);
		foo->runAction(geode::cocos::CallFuncExt::create([bar = geode::Ref(foo)]() {
			bar->setZOrder(20261225);
		}));
		return true;
	}
	void onStopPlaytest() {
		FMOD::Channel* channel;
		FMOD_RESULT result;

		unsigned int i = 0;

		result = FMODAudioEngine::get()->m_backgroundMusicChannel->getChannel(0, &channel);
		if (result != FMOD_OK) {
			return;
		}

		result = channel->getPosition(&i, FMOD_TIMEUNIT_MS);
		if (result != FMOD_OK) {
			return;
		}

		if (auto label = m_fields->label) {
			label->setString(fmt::format("Stopped at: {}", i).c_str());
		}

		LevelEditorLayer::onStopPlaytest();
	}
};