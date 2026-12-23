#include "../layers/ImportPopup.h"

#include <Geode/modify/EditorUI.hpp>
#include <Geode/binding/EditButtonBar.hpp>
#include <Geode/binding/GameManager.hpp>

using namespace geode::prelude;

// This hook adds a custom button
class $modify(MyEditorUI, EditorUI) {
	struct Fields { 
    	CCMenuItemSpriteExtra* m_geoBtn = nullptr; 
	};

	// Checks does there are selected objects. If so, creates ImportPopup
	void onImgToGD(CCObject*) {
	    auto selectedObjs = CCArrayExt<GameObject*>(this->getSelectedObjects());

		if (selectedObjs.size() != 1) {
			return FLAlertLayer::create(
    			"Info",
                "You have to choose <cg>exactly one</c> object to be the down-left corner of the image!",
    			"OK"
			)->show();
		}

		auto importPopup = ImportPopup::create(selectedObjs[0]->getPosition());
		CCScene::get()->addChild(importPopup);
	}

	// had to rebuild this because the ui changed so much (and im lazy)
	// and the old code was... curious
	bool init(LevelEditorLayer* editorLayer) {
		if (!EditorUI::init(editorLayer)) return false;

		auto geoSpr = CCSprite::create("geometrize2gd.png"_spr);
        auto btnSpr = CircleButtonSprite::create(geoSpr, CircleBaseColor::Green, CircleBaseSize::Small);
        btnSpr->setScale(0.7f);

        auto btn = CCMenuItemSpriteExtra::create(
            btnSpr, this, menu_selector(MyEditorUI::onImgToGD)
        );

        btn->setID("geometrize2gd-btn"_spr);
        m_fields->m_geoBtn = btn;

		auto menu = this->getChildByIDRecursive("undo-menu");

		menu->addChild(btn);
		menu->updateLayout();

		auto btnPosX = btn->getPositionX() - 8.0f;
		auto btnPosY = btn->getPositionY();

		btn->setPosition(btnPosX, btnPosY); // normal pos is hideous

		return true;
	}
	
	void showUI(bool show) {
        EditorUI::showUI(show);
        if (m_fields->m_geoBtn) {
            m_fields->m_geoBtn->setVisible(show);
        }
    }
};
