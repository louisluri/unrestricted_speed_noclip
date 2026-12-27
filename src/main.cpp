#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

class $modify(MyPlayLayer, PlayLayer) {

	bool usedCheats() {
		// m_unk3769 || m_unk376a || m_ignoreDamage || m_unk3380 != 1.0
		return m_ignoreDamageInAttempt || m_speedhackInAttempt || m_ignoreDamage || m_speedhack != 1.f;
	}

	bool init(GJGameLevel *level, bool dontCreateObjects) {
		if (level->m_levelType != GJLevelType::Editor) {
			// in non editor levels, they init with m_ignoreDamage off regardless of this flag
			// set it false to make our button accurate
			GameManager::get()->setGameVariable("0173", false);
		}

		if (!PlayLayer::init(level, dontCreateObjects)) {return false;}

		if (level->m_levelType != GJLevelType::Editor && !GameManager::get()->getGameVariable("0174")) {
			// create testmode label so it can update even in non editor levels
			// similar to the creation in decompiled code
			this->m_statusLabel = CCLabelBMFont::create("Progress Blocked", "bigFont.fnt");
			this->m_statusLabel->setOpacity(50);
			this->m_statusLabel->setScale(0.4f);
			this->m_statusLabel->setAnchorPoint({0.f, 1.f});
			this->m_statusLabel->setPosition({5.f, CCDirector::get()->getScreenTop() - 4.f});
			this->m_statusLabel->setVisible(false);
			this->m_statusLabel->setID("testmode-label");
			this->addChild(this->m_statusLabel, 1000);
		}

		return true;
	}

	void destroyPlayer(PlayerObject* player, GameObject* object) {
		bool wasTestMode = this->m_isTestMode;
        this->m_isTestMode = wasTestMode || usedCheats();
        PlayLayer::destroyPlayer(player, object);
        this->m_isTestMode = wasTestMode;
	}

	void levelComplete() {
		bool wasTestMode = this->m_isTestMode;
		this->m_isTestMode = wasTestMode || usedCheats();
        PlayLayer::levelComplete();
        this->m_isTestMode = wasTestMode;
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

		noclipButton->setID("ignore-damage-button");
		noclipButton->setTag(6);

		if (auto dtButton = leftMenu->getChildByID("death-tracker-button")) {
			leftMenu->insertAfter(noclipButton, dtButton);
		}
		else {
			leftMenu->addChild(noclipButton);
		}
        leftMenu->updateLayout();

		auto rightMenu = getChildByIDRecursive("right-button-menu");

		auto speedSprite = CCSprite::createWithSpriteFrameName("sideBtn_time_001.png");
		speedSprite->setID("speed-modifier-sprite"_spr);

		auto speedButton = CCMenuItemExt::createSpriteExtra(speedSprite, 
			[this](auto* sender) {
				PauseLayer::onSideButtonPressed(sender);
			});
			
		speedButton->setID("speed-modifier-button");
		speedButton->setTag(8);
		rightMenu->addChild(speedButton);
        rightMenu->updateLayout();
	}
};