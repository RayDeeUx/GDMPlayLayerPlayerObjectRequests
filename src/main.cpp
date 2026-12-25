#include <Geode/modify/LevelEditorLayer.hpp>

using namespace geode::prelude;

#define STOPPED_AT "stopped-at-label"_spr

class $modify(MyLevelEditorLayer, LevelEditorLayer) {
	struct Fields {
		CCLabelBMFont* label {};
	};
	bool init(GJGameLevel* level, bool noUI) {
		if (!LevelEditorLayer::init(level, noUI)) return false;
		m_fields->label = CCLabelBMFont::create("Stopped at: 0", "chatFont.fnt");
		m_fields->label->setID(STOPPED_AT);
		m_fields->label->setPosition((m_fields->label->getScaledContentSize() / 2.f) + CCSize{2.5f, 2.5f});
		this->m_editorUI->addChild(m_fields->label);
		m_fields->label->runAction(geode::cocos::CallFuncExt::create([bar = geode::Ref(m_fields->label)]() {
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