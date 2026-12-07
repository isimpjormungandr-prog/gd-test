#include <Geode/Geode.hpp>
#include <Geode/modify/MenuGameLayer.hpp>
#include <typeinfo>

using namespace geode::prelude;

class $modify(FluttershyMenuGameLayer, MenuGameLayer) {
	// Hide the running cube/ship/wave and their trails.
	void hideMenuIcons() {
		if (m_playerObject) m_playerObject->setVisible(false);
		for (auto child : CCArrayExt<CCNode*>(this->getChildren())) {
			if (typeinfo_cast<CCMotionStreak*>(child) || typeinfo_cast<HardStreak*>(child)) {
				child->setVisible(false);
			}
		}
	}

	void update(float dt) {
		MenuGameLayer::update(dt);
		this->hideMenuIcons(); // the game can re-show the player when it resets
	}

	bool init() {
		if (!MenuGameLayer::init()) return false;

		auto winSize = CCDirector::get()->getWinSize();

		// The picture lives in this mod's config folder: geode/config/fluttershy.menu-background/background.png
		auto imagePath = Mod::get()->getConfigDir() / "background.png";
		auto pathStr = imagePath.string();
		if (!imagePath.exists()) {
			log::warn("Fluttershy Menu Background: put your picture here: {}", pathStr);
			return true; // leave the vanilla background alone
		}

		// true = don't look for -hd/-uhd variants, just load this exact file
		auto texture = CCTextureCache::sharedTextureCache()->addImage(pathStr.c_str(), true);
		if (!texture) {
			log::warn("Fluttershy Menu Background: could not load {}", pathStr);
			return true;
		}
		auto picture = CCSprite::createWithTexture(texture);
		if (!picture) {
			log::warn("Fluttershy Menu Background: could not make a sprite from the picture");
			return true;
		}

		bool hideGround = Mod::get()->getSettingValue<bool>("hide-ground");
		if (auto bg = this->getChildByID("background")) bg->setVisible(false);
		for (auto child : CCArrayExt<CCNode*>(this->getChildren())) {
			if (typeid(*child) == typeid(CCSprite) && child->boundingBox().size.width > winSize.width * 0.9f) {
				child->setVisible(false);
			}
			if (hideGround && typeinfo_cast<GJGroundLayer*>(child)) {
				child->setVisible(false);
			}
		}

		auto size = picture->getContentSize();
		picture->setScale(std::max(winSize.width / size.width, winSize.height / size.height));
		picture->setPosition({ winSize.width / 2.f, winSize.height / 2.f });
		picture->setID("fluttershy-background"_spr);
		this->addChild(picture, -1000);

		this->hideMenuIcons();
		log::info("Fluttershy Menu Background: picture added");

		return true;
	}
};
