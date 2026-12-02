#include <Geode/modify/PlayerObject.hpp>
#include "Manager.hpp"

#define getBool Mod::get()->getSettingValue<bool>
#define getString Mod::get()->getSettingValue<std::string>
#define getInt Mod::get()->getSettingValue<int64_t>
#define getFloat Mod::get()->getSettingValue<double>
#define getFile Mod::get()->getSettingValue<asp::fs::Path>

using namespace geode::prelude;

class $modify(MyPlayerObject, PlayerObject) {
	static bool isNewBest(PlayLayer* pl) {
		return pl->getCurrentPercentInt() > pl->m_level->m_normalPercent.value();
	}
	void playerDestroyed(bool p0) {
		PlayerObject::playerDestroyed(p0);
		if (!this->m_gameLayer || !this->isVanillaPlayer() || this->m_gameLayer->m_isEditor || this->m_gameLayer == LevelEditorLayer::get()) return log::info("[PlayerObject::playerDestroyed] returned because of if (!this->m_gameLayer || !this->isVanillaPlayer() || this->m_gameLayer->m_isEditor || this->m_gameLayer == LevelEditorLayer::get())");

		if (!getBool("enabled")) return;
		const auto pl = PlayLayer::get();
		if (!pl || this->m_gameLayer != pl || this != pl->m_player1) return log::info("[PlayerObject::playerDestroyed] returned because of if (!pl || this->m_gameLayer != pl || this != pl->m_player1)");
		const auto theLevel = pl->m_level;
		if (!theLevel) return log::info("[PlayerObject::playerDestroyed] returned because of if (!theLevel || theLevel->isPlatformer())");
		if (this == pl->m_player2 && theLevel->m_twoPlayerMode) return log::info("[PlayerObject::playerDestroyed] returned because of if (this == pl->m_player2 && theLevel->m_twoPlayerMode)");
		if (this == pl->m_player2 && pl->m_gameState.m_isDualMode) return log::info("[PlayerObject::playerDestroyed] returned because of if (this == pl->m_player2 && pl->m_gameState.m_isDualMode)");

		Manager* manager = Manager::getSharedInstance();
		const float plCurrentPercent = pl->getCurrentPercent();
		if (this == pl->m_player1 && this->m_isDead) manager->currentDeathPercentForQueueInMainLoader = plCurrentPercent;

		const bool isNewBest = MyPlayerObject::isNewBest(pl);
		const bool shouldPlayNewBestSFX = getBool("newBestSFX") && isNewBest;
		bool qualifiedToShowAFakeNewBest = false;
		// splitting it into three if statements for readability
		if (!pl->m_isTestMode && !pl->m_isPracticeMode && getBool("alwaysNewBest") && !isNewBest) qualifiedToShowAFakeNewBest = true;
		if (getBool("alwaysNewBestPlaytest") && pl->m_isTestMode) qualifiedToShowAFakeNewBest = true;
		if (getBool("alwaysNewBestPractice") && pl->m_isPracticeMode) qualifiedToShowAFakeNewBest = true;
		if (pl->m_level && pl->m_level->isPlatformer() && (!pl->getUserFlag("has-percent-trigger"_spr) || !pl->getUserFlag("should-show-death-screen"_spr))) qualifiedToShowAFakeNewBest = false;
		log::info("[PlayerObject::playerDestroyed] pl->has-percent-trigger: {}", pl->getUserFlag("has-percent-trigger"_spr));
		log::info("[PlayerObject::playerDestroyed] pl->has-percent-trigger: {}", pl->getUserFlag("has-percent-trigger"_spr));
		log::info("[PlayerObject::playerDestroyed] pl->has-percent-trigger: {}", pl->getUserFlag("has-percent-trigger"_spr));
		log::info("[PlayerObject::playerDestroyed] pl->should-show-death-screen: {}", pl->getUserFlag("should-show-death-screen"_spr));
		log::info("[PlayerObject::playerDestroyed] pl->should-show-death-screen: {}", pl->getUserFlag("should-show-death-screen"_spr));
		log::info("[PlayerObject::playerDestroyed] pl->should-show-death-screen: {}", pl->getUserFlag("should-show-death-screen"_spr));
		log::info("[PlayerObject::playerDestroyed] pl->getCurrentPercentInt() <= pl->m_level->m_normalPercent.value(): {}", pl->getCurrentPercentInt() <= pl->m_level->m_normalPercent.value());
		log::info("[PlayerObject::playerDestroyed] pl->getCurrentPercentInt(): {}", pl->getCurrentPercentInt());
		log::info("[PlayerObject::playerDestroyed] pl->m_level->m_normalPercent.value(): {}", pl->m_level->m_normalPercent.value());
		log::info("[PlayerObject::playerDestroyed] !pl->m_isTestMode && !pl->m_isPracticeMode && getBool(\"alwaysNewBest\") && !isNewBest: {}", !pl->m_isTestMode && !pl->m_isPracticeMode && getBool("alwaysNewBest") && !isNewBest);
		log::info("[PlayerObject::playerDestroyed] getBool(\"alwaysNewBestPlaytest\") && pl->m_isTestMode: {}", getBool("alwaysNewBestPlaytest") && pl->m_isTestMode);
		log::info("[PlayerObject::playerDestroyed] getBool(\"alwaysNewBestPractice\") && pl->m_isPracticeMode: {}", getBool("alwaysNewBestPractice") && pl->m_isPracticeMode);
		if (qualifiedToShowAFakeNewBest) {
			log::info("showing fake new best");
			pl->showNewBest(false, 0, 0, false, false, false);
			if (pl->m_level && pl->m_level->isPlatformer() && pl->getUserFlag("should-show-death-screen"_spr)) pl->setUserFlag("should-show-death-screen"_spr, false);
		}
		const auto fmod = FMODAudioEngine::get();
		if (!fmod) return;

		const bool shouldActivateSisyphusMode = getBool("sisyphus") && std::abs(manager->lastDeathPercent - plCurrentPercent) <= static_cast<float>(std::clamp(getFloat("sisyphusThreshold"), .01, 10.));
		/* sisyphusPractice */
		if (shouldActivateSisyphusMode && pl->m_isPracticeMode && !getBool("sisyphusPractice")) {
			manager->lastDeathPercent = -10.f;
			return;
		}

		if (!pl->m_isTestMode) {
			manager->lastDeathPercent = plCurrentPercent;
		}

		if (const asp::fs::Path& newBestSFXFile = Mod::get()->getConfigDir() / fmt::format("newBest.{}", getString("extension")); shouldPlayNewBestSFX && newBestSFXFile.exists() && !pl->m_isTestMode && !pl->m_isPracticeMode) {
			log::info("newBestSFXFile: {}", newBestSFXFile.string());
			log::info("getString(\"extension\"): {}", getString("extension"));
			manager->system->createSound(newBestSFXFile.string().c_str(), FMOD_DEFAULT, nullptr, &manager->sound);
			manager->system->playSound(manager->sound, nullptr, false, &manager->channel);
			manager->channel->setVolume(getInt("newBestVolume") / 100.0f);
		} else if (theLevel->m_stars.value() == 0 && shouldPlayNewBestSFX) {
			fmod->playEffect("magicExplosion.ogg");
		}

		if (CCNode* playLayerParent = pl->getParent(); !isNewBest && shouldActivateSisyphusMode && playLayerParent && !pl->m_isTestMode) {
			const asp::fs::Path& sisyphusSFXFile = getFile("sisyphusSFX");
			const asp::fs::Path& sisyphusImageFile = getFile("sisyphusImage");
			const auto extension = sisyphusSFXFile.extension();
			const bool audioIsValidExtension = extension == "mp3" || extension == "flac" || extension == "wav" || extension == "oga" || extension == "ogg";
			if (getBool("sisyphusPlaySFX") && sisyphusSFXFile.exists() && audioIsValidExtension) {
				manager->system->createSound(sisyphusSFXFile.string().c_str(), FMOD_DEFAULT, nullptr, &manager->sound);
				manager->system->playSound(manager->sound, nullptr, false, &manager->channel);
				manager->channel->setVolume(getInt("sisyphusVolume") / 100.0f);
			}
			if (getBool("sisyphusAddImage") && sisyphusImageFile.exists() && sisyphusImageFile.extension() == "png" && pl->getParent()) {
				if (CCNode* sisyphusByID = playLayerParent->getChildByID("sisyphus"_spr)) sisyphusByID->removeMeAndCleanup();
				else if (CCNode* sisyphusByTag = playLayerParent->getChildByTag(8042025)) sisyphusByTag->removeMeAndCleanup();

				CCSprite* newSisyphus = CCSprite::create(sisyphusImageFile.string().c_str());

				const CCSize originalSize = playLayerParent->getContentSize();
				const CCSize replacementSize = newSisyphus->getContentSize();
				const float yRatio = originalSize.height / replacementSize.height;
				const float xRatio = originalSize.width / replacementSize.width;
				const std::string& fillMode = utils::string::toLower(getString("sisyphusImageFillMode"));

				if (fillMode == "fit to screen") newSisyphus->setScale(std::min(xRatio, yRatio));
				else if (fillMode == "fill screen") newSisyphus->setScale(std::max(xRatio, yRatio));
				else if (fillMode == "stretch to fill screen") {
					newSisyphus->setScaleX(xRatio);
					newSisyphus->setScaleY(yRatio);
				} else {
					newSisyphus->setScale(static_cast<float>(std::clamp(getFloat("sisyphusImageScale"), .01, 5.)));
				}

				newSisyphus->setID("sisyphus"_spr);
				newSisyphus->setTag(8042025);
				newSisyphus->setPosition(playLayerParent->getContentSize() / 2.f);

				playLayerParent->addChild(newSisyphus);
				newSisyphus->runAction(CCFadeOut::create(static_cast<float>(std::clamp(getFloat("sisyphusFadeOutTime"), 0., 10.))));
			}
		}
	}
};