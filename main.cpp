#include <Geode/Geode.hpp>
#include <Geode/modify/MenuGameLayer.hpp>
#include <typeinfo>

using namespace geode::prelude;

class $modify(FluttershyMenuGameLayer, MenuGameLayer) {
	bool init() {
		if (!MenuGameLayer::init()) return false;

		log::info("Fluttershy Menu Background: MenuGameLayer::init hook ran");
		auto winSize = CCDirector::get()->getWinSize();
		bool hideGround = Mod::get()->getSettingValue<bool>("hide-ground");
		int hidden = 0;

		if (auto bg = this->getChildByID("background")) {
			bg->setVisible(false);
			hidden++;
		}

		for (auto child : CCArrayExt<CCNode*>(this->getChildren())) {
			log::info("Fluttershy Menu Background: child type={} id='{}' z={}",
				typeid(*child).name(), child->getID(), child->getZOrder());

			if (typeid(*child) == typeid(CCSprite)) {
				if (child->boundingBox().size.width > winSize.width * 0.9f) {
					child->setVisible(false);
					hidden++;
				}
			}
			if (hideGround && typeinfo_cast<GJGroundLayer*>(child)) {
				child->setVisible(false);
			}
		}
		log::info("Fluttershy Menu Background: hid {} background sprite(s)", hidden);

		// Look in the mod's own resources first, then in the active texture pack.
		CCSprite* picture = CCSprite::create("fluttershy-bg.png"_spr);
		if (!picture) picture = CCSprite::create("fluttershy-bg.png");
		if (!picture) {
			log::warn("Fluttershy Menu Background: could not load fluttershy-bg.png");
			return true;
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
