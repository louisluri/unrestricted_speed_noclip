#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

class $modify(MyPlayLayer, PlayLayer) {

	bool init(GJGameLevel* level, bool dontCreateObjects) {
		if (level->m_levelType != GJLevelType::Editor) {
			GameManager::get()->setGameVariable("0173", false);
		}
		return PlayLayer::init(level, dontCreateObjects);
	}
};

class $modify(MyPauseLayer, PauseLayer) {

	void customSetup() {
		PauseLayer::customSetup();

		auto level = PlayLayer::get()->m_level;
		if (level->m_levelType == GJLevelType::Editor) {return;}

		auto leftMenu = getChildByIDRecursive("left-button-menu");

		const char* frameName = GameManager::get()->getGameVariable("0173") 
								? "sideBtn_damageOff_001.png" 
								: "sideBtn_damageOn_001.png";

		auto noclipSprite = CCSprite::createWithSpriteFrameName(frameName);
		noclipSprite->setID("ignore-damage-sprite"_spr);

		auto noclipButton = CCMenuItemExt::createSpriteExtra(noclipSprite, 
			[this](auto* sender) {
				PauseLayer::onSideButtonPressed(sender);
			});

		noclipButton->setID("ignore-damage-button"_spr);
		noclipButton->setTag(6);
		leftMenu->addChild(noclipButton);
        leftMenu->updateLayout();

		auto rightMenu = getChildByIDRecursive("right-button-menu");

		auto speedSprite = CCSprite::createWithSpriteFrameName("sideBtn_time_001.png");
		speedSprite->setID("speed-modifier-sprite"_spr);

		auto speedButton = CCMenuItemExt::createSpriteExtra(speedSprite, 
			[this](auto* sender) {
				PauseLayer::onSideButtonPressed(sender);
			});
			
		speedButton->setID("speed-modifier-button"_spr);
		speedButton->setTag(8);
		rightMenu->addChild(speedButton);
        rightMenu->updateLayout();
	}
};