#include <Geode/Geode.hpp>
#include <Geode/modify/MenuGameLayer.hpp>
#include <typeinfo>

using namespace geode::prelude;

class $modify(FluttershyMenuGameLayer, MenuGameLayer) {
	bool init() {
		if (!MenuGameLayer::init()) return false;

		auto winSize = CCDirector::get()->getWinSize();

		// Geode returns a magenta/black placeholder for missing files instead of null,
		// so check the file exists (in the active texture pack) before using it.
		if (!CCFileUtils::sharedFileUtils()->isFileExist("fluttershy-bg.png")) {
			log::warn("Fluttershy Menu Background: fluttershy-bg.png not found - is the Fluttershy texture pack (v1.2.1) active?");
			return true; // leave the vanilla background alone
		}

		CCSprite* picture = CCSprite::create("fluttershy-bg.png");
		if (!picture) {
			log::warn("Fluttershy Menu Background: could not load fluttershy-bg.png");
			return true;
		}

		// Hide the vanilla tinted background (and optionally the ground).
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
		log::info("Fluttershy Menu Background: picture added");

		return true;
	}
};
