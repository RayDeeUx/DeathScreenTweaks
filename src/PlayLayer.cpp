#include <ninxout.prntscrn/api.hpp>
#include <Geode/modify/ProgressGameObject.hpp>
#include <Geode/modify/EffectGameObject.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <algorithm>
#include <random>
#include "Manager.hpp"

#define getModBool Mod::get()->getSettingValue<bool>
#define getModString Mod::get()->getSettingValue<std::string>
#define getModFloat Mod::get()->getSettingValue<double>
#define getModInt Mod::get()->getSettingValue<int64_t>
#define manager Manager::getSharedInstance()

#define STOP_MANAGER_CHANNEL\
	bool isPlayingBoolean;\
	manager->channel->isPlaying(&isPlayingBoolean);\
	if (isPlayingBoolean) manager->channel->stop();

class $modify(MyPlayLayer, PlayLayer) {
	struct Fields {
		std::map<GameObject*, bool, XPositionComparator> coins;
		~Fields() {
			manager->lastDeathPercent = -10.f;
			manager->currentDeathPercentForQueueInMainLoader = -1.f;
		}
	};
	static std::string grabRandomQuote(std::vector<std::string> vector = manager->quotes) {
		if (vector.empty()) return "";
		static std::mt19937_64 engine(std::random_device{}());
		std::uniform_int_distribution<size_t> dist(0, vector.size() - 1);
		return vector.at(dist(engine));
	}
	bool didPlayerDieAtNewBest() {
		return this->getCurrentPercentInt() > this->m_level->m_normalPercent.value();
	}
	bool didPlayerDieAtNewBestFloat() {
		return this->getCurrentPercent() > this->m_level->m_normalPercent.value();
	}
	static CCActionInterval* getEaseTypeForCustomScaleAnimation(CCActionInterval* action, const std::string& modStringSetting, const float easingRate) {
		if (!action) return nullptr;
		const std::string& easeType = utils::string::toLower(modStringSetting);

		if (easeType == "none (linear)" || easeType == "none" || easeType == "linear") return action;

		if (easeType == "ease in") return CCEaseIn::create(action, easingRate);
		if (easeType == "ease out") return CCEaseOut::create(action, easingRate);
		if (easeType == "ease in out") return CCEaseInOut::create(action, easingRate);

		if (easeType == "back in") return CCEaseBackIn::create(action);
		if (easeType == "back out") return CCEaseBackOut::create(action);
		if (easeType == "back in out") return CCEaseBackInOut::create(action);

		if (easeType == "bounce in") return CCEaseBounceIn::create(action);
		if (easeType == "bounce out") return CCEaseBounceOut::create(action);
		if (easeType == "bounce in out") return CCEaseBounceInOut::create(action);

		if (easeType == "elastic in") return CCEaseElasticIn::create(action, easingRate);
		if (easeType == "elastic out") return CCEaseElasticOut::create(action, easingRate);
		if (easeType == "elastic in out") return CCEaseElasticInOut::create(action, easingRate);

		if (easeType == "exponential in") return CCEaseExponentialIn::create(action);
		if (easeType == "exponential out") return CCEaseExponentialOut::create(action);
		if (easeType == "exponential in out") return CCEaseExponentialInOut::create(action);

		if (easeType == "sine in") return CCEaseSineIn::create(action);
		if (easeType == "sine out") return CCEaseSineOut::create(action);
		if (easeType == "sine in out") return CCEaseSineInOut::create(action);

		return CCEaseElasticOut::create(action, easingRate);
	}
	void setupHasCompleted() {
		PlayLayer::setupHasCompleted();
		manager->lastDeathPercent = -10.f;
		if (!manager->deathAnimationsFromZilko) return;
		manager->selectedDeathAnimation = Loader::get()->getLoadedMod("zilko.death_animations")->getSavedValue<int64_t>("selected-animation");
	}
	void resetLevel() {
		PlayLayer::resetLevel();
		manager->addedNextKeyWhenLabel = false;
		for (auto &[coin, collected] : m_fields->coins) {
			collected = false;
		}
		if (!manager->channel) return;
		if (!getModBool("sisyphusStopSFXOnRespawn")) return;
		STOP_MANAGER_CHANNEL
	}
	void onQuit() {
		PlayLayer::onQuit();
		manager->lastDeathPercent = -10.f;
		manager->currentDeathPercentForQueueInMainLoader = -1.f;
		if (!m_fields->coins.empty()) m_fields->coins.clear();
		if (!manager->channel) return;
		STOP_MANAGER_CHANNEL
	}
	void levelComplete() {
		PlayLayer::levelComplete();
		manager->lastDeathPercent = -10.f;
		if (!manager->channel) return;
		STOP_MANAGER_CHANNEL
	}
	void togglePracticeMode(bool practiceMode) {
		PlayLayer::togglePracticeMode(practiceMode);
		manager->lastDeathPercent = -10.f;
		for (auto& [coin, collected] : m_fields->coins) {
			collected = false;
		}
		if (!manager->channel) return;
		STOP_MANAGER_CHANNEL
	}
	void resetLevelFromStart() {
		PlayLayer::resetLevelFromStart();
		manager->lastDeathPercent = -10.f;
		for (auto &[coin, collected] : m_fields->coins) {
			collected = false;
		}
		if (!manager->channel) return;
		if (!getModBool("enabled") || !getModBool("sisyphusStopSFXOnRespawn")) return;
		STOP_MANAGER_CHANNEL
	}
	void addObject(GameObject* object) {
		PlayLayer::addObject(object);
		if (!m_level) return;
		if (!object || object->m_objectType != GameObjectType::UserCoin && object->m_objectType != GameObjectType::SecretCoin) {
			if (!this->getUserFlag("has-percent-trigger"_spr) && object && object->m_objectID == 3663 && this->m_level && this->m_level->isPlatformer()) {
				this->setUserFlag("has-percent-trigger"_spr, true);
				log::info("has-percent-trigger set to true!");
			}
			return;
		}
		if (object) m_fields->coins.insert({object, false});
	}
	void applyNodeTraitsCustomization(CCNode *newBestNodeProbably, bool hasDiamondsOrOrbs) {
		if (getModBool("xPosPercentEnable")) {
			const float cWidth = CCScene::get()->getContentWidth();
			if (m_level->m_stars.value() == 0) newBestNodeProbably->setPositionX(cWidth * (std::clamp<float>(getModFloat("xPosPercent"), 0.f, 100.f) / 100.f));
			else newBestNodeProbably->setPositionX(cWidth * (std::clamp<float>(getModFloat("xPosPercentRatedLevels"), 0.f, 100.f) / 100.f));
		}
		if (getModBool("yPosPercentEnable")) {
			const float cHeight = CCScene::get()->getContentHeight();
			if (m_level->m_stars.value() == 0) newBestNodeProbably->setPositionY(cHeight * (std::clamp<float>(getModFloat("yPosPercent"), 0.f, 100.f) / 100.f));
			else newBestNodeProbably->setPositionY(cHeight * (std::clamp<float>(getModFloat("yPosPercentRatedLevels"), 0.f, 100.f) / 100.f));
		}
		if (getModBool("rotationEnable")) {
			if (m_level->m_stars.value() == 0) newBestNodeProbably->setRotation(std::clamp<float>(getModFloat("rotation"), 0.f, 360.f));
			else newBestNodeProbably->setRotation(std::clamp<float>(getModFloat("rotationRatedLevels"), 0.f, 360.f));
		}

		if (getModBool("customScaleAnim")) {
			newBestNodeProbably->stopAllActions();
			newBestNodeProbably->setScale(std::clamp<float>(getModFloat("scaleFrom"), 0.f, .5f));
			CCActionInterval* scaleToAction = CCScaleTo::create(
				std::clamp<float>(getModFloat("scaleDuration"), 0.f, .5f),
				std::clamp<float>(getModFloat("scaleTo"), .5f, 1.5f)
			);
			CCActionInterval* easedScaleToAction = MyPlayLayer::getEaseTypeForCustomScaleAnimation(
				scaleToAction, getModString("scaleEasingType"),
				std::clamp<float>(getModFloat("scaleEasingRate"), .1f, 4.f)
			);
			CCDelayTime* delay = CCDelayTime::create(
				!hasDiamondsOrOrbs ?
					std::clamp<float>(getModFloat("scaleHoldDurationNoOrbsAndNoDiamonds"), .1f, 1.5f) :
					std::clamp<float>(getModFloat("scaleHoldDuration"), .1f, 1.5f)
			);
			CCActionInterval* scaleShrinkToAction = CCScaleTo::create(
				std::clamp<float>(getModFloat("scaleShrinkingDuration"), 0.f, .5f),
				.01f, .01f
			);
			CCActionInterval* easedScaleToShrinkAction = MyPlayLayer::getEaseTypeForCustomScaleAnimation(
				scaleShrinkToAction, getModString("scaleShrinkingEasingType"),
				std::clamp<float>(getModFloat("scaleShrinkingEasingRate"), .1f, 4.f)
			);
			CCSequence* sequence = CCSequence::create(
				easedScaleToAction, delay,
				easedScaleToShrinkAction, CCRemoveSelf::create(), nullptr
			);
			newBestNodeProbably->runAction(sequence);
		}
	}
	void findAndModifyTheNewBestNode() {
		if (!getModBool("enabled") || !m_level) return log::info("[MyPlayLayer::findAndModifyTheNewBestNode] aborting mission");

		CCNode* newBestNodeProbably = nullptr;
		bool hasOrbsLabel = false;
		bool hasKeyLabel = false;
		bool hasDiamondsOrOrbs = false;
		bool isFromZilkoMod = false;
		const bool isNewBest = MyPlayLayer::didPlayerDieAtNewBest();

		bool foundCurrencyRewardLayerWithNextKeyWhenUserObject = false;
		int nextKeyWhenAmount = 0;

		if (CCNode* deathAnim = this->getChildByID("zilko.death_animations/death-animation"); deathAnim && deathAnim->getTag() == 23) {
			if (CCNode* crl = deathAnim->getChildByID("reward-layer"); crl && getModBool("currencyLayer")) crl->setVisible(false);
			newBestNodeProbably = deathAnim->getChildByID("container");
			isFromZilkoMod = true;
		}
		for (int i = static_cast<int>(getChildrenCount() - 1); i >= 0; i--) {
			// NEW [good]: int i = getChildrenCount() - 1; i >= 0; i--
			// ORIG [bad]: int i = getChildrenCount(); i-- > 0;
			auto theLastCCNode = typeinfo_cast<CCNode*>(this->getChildren()->objectAtIndex(i));
			if (const auto crl = typeinfo_cast<CurrencyRewardLayer*>(theLastCCNode)) {
				if (typeinfo_cast<CCInteger*>(crl->getUserObject("erymanthus.next_key_when/orbs-to-next-key"))) {
					foundCurrencyRewardLayerWithNextKeyWhenUserObject = true;
					nextKeyWhenAmount = static_cast<CCInteger*>(crl->getUserObject("erymanthus.next_key_when/orbs-to-next-key"))->getValue();
					log::info("foundCurrencyRewardLayerWithNextKeyWhenUserObject: {}", foundCurrencyRewardLayerWithNextKeyWhenUserObject);
					log::info("nextKeyWhenAmount: {}", nextKeyWhenAmount);
				}
				// hide CurrencyRewardLayer
				if (getModBool("currencyLayer")) {
					theLastCCNode->setVisible(false);
					if (crl->m_orbsLabel) hasOrbsLabel = true;
					if (crl->m_keysLabel) hasKeyLabel = true;
					if (crl->m_diamonds > 0 || crl->m_orbs > 0) hasDiamondsOrOrbs = m_level->m_stars.value() > 0;
				}
				log::info("crl->m_orbsLabel: {}", crl->m_orbsLabel);
				continue;
			}
			if (!theLastCCNode || theLastCCNode == this->m_uiLayer) continue; // skip UILayer
			if (theLastCCNode->getZOrder() != 100) continue;
			if (theLastCCNode->getChildrenCount() < 2) continue;
			if (Manager::getNodeName(theLastCCNode) != "CCNode" && Manager::getNodeName(theLastCCNode) != "cocos2d::CCNode") continue;
			if (getModBool("noVisibleNewBest")) return theLastCCNode->setVisible(false);
			if (!isFromZilkoMod) newBestNodeProbably = theLastCCNode;
			else theLastCCNode->setVisible(false);
			break;
		}

		if (!newBestNodeProbably || newBestNodeProbably->getUserObject("modified-already"_spr)) return log::info("[MyPlayLayer::findAndModifyTheNewBestNode] found node already");
		newBestNodeProbably->setUserObject("modified-already"_spr, CCBool::create(true));

		if (!isFromZilkoMod) MyPlayLayer::applyNodeTraitsCustomization(newBestNodeProbably, hasDiamondsOrOrbs);
		// out of respect for zilko's mod i will not be changing its duration

		if (manager->hasNextKeyWhenLoaded && getModBool("currencyLayer") && getModBool("currencyLayerNextKeyWhenCompat") && !manager->addedNextKeyWhenLabel && m_level->m_stars.value() > 1) {
			if (hasOrbsLabel || isFromZilkoMod) {
				CCLabelBMFont* nextKeyWhen = CCLabelBMFont::create(fmt::format("Key: {}/500", foundCurrencyRewardLayerWithNextKeyWhenUserObject ? nextKeyWhenAmount : GameStatsManager::sharedState()->getTotalCollectedCurrency() % 500).c_str(), "bigFont.fnt");
				nextKeyWhen->setID("next-key-when-orbs-compat-label"_spr);
				nextKeyWhen->setTag(8042025);
				nextKeyWhen->setScale(.5f);
				nextKeyWhen->setColor({45, 255, 255});
				nextKeyWhen->setPosition(newBestNodeProbably->getContentSize() / 2.f);
				nextKeyWhen->setPositionY(nextKeyWhen->getPositionY() - 90.f);
				newBestNodeProbably->addChild(nextKeyWhen);
			}
			if (hasKeyLabel) {
				CCLabelBMFont* newKeyLabel = CCLabelBMFont::create("(+1 Key!)", "bigFont.fnt");
				newKeyLabel->setID("next-key-when-key-compat-label"_spr);
				newKeyLabel->setTag(8052025);
				newKeyLabel->setScale(.5f);
				newKeyLabel->setColor({235, 235, 235});
				newKeyLabel->setPosition(newBestNodeProbably->getContentSize() / 2.f);
				newKeyLabel->setPositionY(newKeyLabel->getPositionY() - 90.f);
				if (hasOrbsLabel) newKeyLabel->setPositionY(newKeyLabel->getPositionY() - 15.f);
				newBestNodeProbably->addChild(newKeyLabel);
			}
			manager->addedNextKeyWhenLabel = true;
		}

		if (getModBool("showCollectedCoins") && !m_fields->coins.empty()) {
			const bool hasOrbsLabelForReal = (hasOrbsLabel || isFromZilkoMod) && manager->addedNextKeyWhenLabel;
			const bool hasKeyLabelForReal = hasKeyLabel && manager->addedNextKeyWhenLabel;
			const bool useASCIIArtForCoins = getModBool("useASCIIArtForCoins");

			// i want to condense these into single-instruction ifelse statements sooooo bad :(
			ccColor3B coinColor = {235, 235, 235};
			std::string collectedEmoji = useASCIIArtForCoins ? "[C]" : "🪙";
			std::string uncollectedEmoji = useASCIIArtForCoins ? "[  ]" : "🥈";
			if (m_level->m_levelType == GJLevelType::Main) {
				collectedEmoji = useASCIIArtForCoins ? "[C]" : "🥇";
				uncollectedEmoji = useASCIIArtForCoins ? "[  ]" : "💔";
				coinColor = {255, 215, 0};
			} else if (m_level->m_levelType == GJLevelType::Editor) {
				coinColor = {235, 235, 235};
			} else if (m_level->m_levelID.value() > 0) {
				if (m_level->m_coinsVerified.value() != 0) coinColor = {235, 235, 235};
				else coinColor = {165, 110, 50};
			}

			std::string formattedCoinString = "Coins: ";
			int index = 0;
			for (auto &[coin, collected] : m_fields->coins) {
				index++;
				formattedCoinString += collected ? collectedEmoji : uncollectedEmoji;
				if (index != m_fields->coins.size()) formattedCoinString += " ";
			}

			AdvancedLabel* coinsCollectedLabel = AdvancedLabel::create("", "bigFont.fnt");
			coinsCollectedLabel->enableEmojis("GJ_GameSheet02.png", &g_emojis);
			coinsCollectedLabel->setString(formattedCoinString);
			coinsCollectedLabel->setColor(coinColor);

			newBestNodeProbably->addChild(coinsCollectedLabel);

			coinsCollectedLabel->setID("collected-coins-label"_spr);
			coinsCollectedLabel->setTag(10062025);
			coinsCollectedLabel->setScale(.65f);
			coinsCollectedLabel->setPosition(newBestNodeProbably->getContentSize() / 2.f);
			coinsCollectedLabel->setPositionY(coinsCollectedLabel->getPositionY() - 95.f);
			if (hasOrbsLabelForReal) coinsCollectedLabel->setPositionY(coinsCollectedLabel->getPositionY() - 18.f);
			if (hasKeyLabelForReal) coinsCollectedLabel->setPositionY(coinsCollectedLabel->getPositionY() - 18.f);
		}

		std::smatch match;
		for (CCNode* child : CCArrayExt<CCNode*>(newBestNodeProbably->getChildren())) {
			if (child->getID() == "next-key-when-compat-label"_spr) continue;

			const auto hopefullyALabel = typeinfo_cast<CCLabelBMFont*>(child);
			if (!hopefullyALabel || hopefullyALabel->getTag() == 8042025) continue;

			std::string nodeString = hopefullyALabel->getString();
			std::string fontFile = hopefullyALabel->getFntFile();

			if (nodeString.ends_with("%") && fontFile == "bigFont.fnt") {
				// this is the node displaying where you died as a new best
				if (isNewBest && getModBool("accuratePercent")) return hopefullyALabel->setString(fmt::format("{:.{}f}%", manager->currentDeathPercentForQueueInMainLoader, (m_level && m_level->isPlatformer()) ? 0 : getModInt("accuracy")).c_str());
				// i have to do all of this because robtop's wonderful technology shows percent from previous death if i dont include all of this
				if (!std::regex_match(nodeString, match, manager->percentRegex)) continue;
				auto percent = std::regex_replace(nodeString, std::regex("%"), "");
				auto percentAsInt = utils::numFromString<int>(percent);
				if (percentAsInt.isErr()) continue;
				auto currPercent = this->getCurrentPercentInt();

				log::info("percentAsInt == currentPercentInt: {}", percentAsInt.unwrap() == currPercent);
				log::info("percentAsInt: {}", percentAsInt.unwrap());
				log::info("getCurrentPercentInt: {}", currPercent);

				if (!getModBool("accuratePercent")) hopefullyALabel->setString(fmt::format("{}%", currPercent).c_str());
				else hopefullyALabel->setString(fmt::format("{:.{}f}%", manager->currentDeathPercentForQueueInMainLoader, (m_level && m_level->isPlatformer()) ? 0 : getModInt("accuracy")).c_str());
				continue;
			}

			std::string randomString = !manager->customQuotes.empty() && getModBool("customTextsOnly") ? grabRandomQuote(manager->customQuotes) : grabRandomQuote();
			if (fontFile != "goldFont.fnt" || std::ranges::find(manager->quotes, nodeString) != manager->quotes.end()) continue; // avoid regenerating new quotes
			if (getModBool("hideNewBestMessages")) {
				hopefullyALabel->setVisible(false);
				continue;
			}

			if (!getModBool("changeDeathText")) continue;
			auto fontID = getModInt("customFont");

			if (fontID == -3) {
				hopefullyALabel->setFntFile("newBestFont.fnt"_spr);
				hopefullyALabel->setExtraKerning(4);
				randomString = utils::string::toUpper(randomString); // oxygene one does not support lowercase chars
				randomString = utils::string::replace(randomString, "\"", "\'\'"); // oxygene one does not support `"` char
			}

			if (!randomString.empty()) hopefullyALabel->setString(randomString.c_str(), true);
			if (getModBool("lineWrapping")) {
				hopefullyALabel->setAlignment(CCTextAlignment::kCCTextAlignmentCenter); // center text
				float scale = .25f * (155.f / static_cast<float>(randomString.length()));
				if (scale > Mod::get()->getSettingValue<double>("maxScale")) scale = static_cast<float>(Mod::get()->getSettingValue<double>("maxScale"));
				hopefullyALabel->setWidth(420.f); // width of end screen minus 20px, not marajuana referenec
				hopefullyALabel->setScale(scale);
			} else hopefullyALabel->limitLabelWidth(420.f, 10.f, .25f); // you never know how long these custom strings might get

			if (fontID == -2) hopefullyALabel->setFntFile("chatFont.fnt");
			else if (fontID == -1) hopefullyALabel->setFntFile("bigFont.fnt");
			else if (fontID != 0 && fontID != -3) hopefullyALabel->setFntFile(fmt::format("gjFont{:02d}.fnt", fontID).c_str());
			hopefullyALabel->setAlignment(kCCTextAlignmentCenter);
			if (fontID != 0 && fontID != -3 && getModBool("customFontGoldColor")) hopefullyALabel->setColor({254, 207, 6});
		}
	}
	void showNewBest(bool newReward, int orbs, int diamonds, bool demonKey, bool noRetry, bool noTitle) {
		PlayLayer::showNewBest(newReward, orbs, diamonds, demonKey, noRetry, noTitle);
		Loader::get()->queueInMainThread([this]() {
			MyPlayLayer::findAndModifyTheNewBestNode();
		});
		if (!getModBool("enabled") || !m_player1->m_isDead || this->m_isPracticeMode || this->m_isTestMode) return;
		if (!manager->hasPRNTSCRN || !getModBool("screenshotOnDeath")) return;
		this->scheduleOnce(schedule_selector(MyPlayLayer::PRNTSCRNOnDeath), .24f);
	}
	void PRNTSCRNOnDeath(float) {
		if (!getModBool("enabled") || !m_player1->m_isDead || this->m_isPracticeMode || this->m_isTestMode) return;
		if (!manager->hasPRNTSCRN || !getModBool("screenshotOnDeath")) return;

		Mod* prntscrn = Loader::get()->getLoadedMod("ninxout.prntscrn");
		if (!prntscrn) return;

		const std::string& screenshotOnDeathWhen = utils::string::toLower(getModString("screenshotOnDeathWhen"));
		const bool hasStars = m_level && m_level->m_stars.value() > 0;
		bool shouldScreenshot = false;

		if (screenshotOnDeathWhen == "always") shouldScreenshot = true;
		else if (utils::string::startsWith(screenshotOnDeathWhen, "\"new best\" ") && MyPlayLayer::didPlayerDieAtNewBestFloat()) {
			if (utils::string::endsWith(screenshotOnDeathWhen, " (all)")) shouldScreenshot = true;
			else if (hasStars && utils::string::endsWith(screenshotOnDeathWhen, " (rated)")) shouldScreenshot = true;
			else if (!hasStars && utils::string::endsWith(screenshotOnDeathWhen, " (unrated)")) shouldScreenshot = true;
			else shouldScreenshot = false;
		} else if (utils::string::startsWith(screenshotOnDeathWhen, "all ")) {
			if (utils::string::endsWith(screenshotOnDeathWhen, " (all)")) shouldScreenshot = true;
			else if (hasStars && utils::string::endsWith(screenshotOnDeathWhen, " (rated)")) shouldScreenshot = true;
			else if (!hasStars && utils::string::endsWith(screenshotOnDeathWhen, " (unrated)")) shouldScreenshot = true;
			else shouldScreenshot = false;
		} else shouldScreenshot = false;
		if (!shouldScreenshot) return;

		const std::string& screenshotOnDeathPreference = utils::string::toLower(getModString("screenshotOnDeathPreference"));
		const bool originalHidePlayerValue = prntscrn->getSettingValue<bool>("hide-player");
		prntscrn->setSettingValue<bool>("hide-player", false);
		log::info("screenshotOnDeathPreference: {}", screenshotOnDeathPreference);

		if (screenshotOnDeathPreference == "keep ui") {
			(void) PRNTSCRN::screenshotNodeAdvanced(this, {nullptr}, {""_spr});
		} else if (screenshotOnDeathPreference == "hide (~99% of) ui") {
			const bool originalHideUIValue = prntscrn->getSettingValue<bool>("hide-ui");
			prntscrn->setSettingValue<bool>("hide-ui", true);
			(void) PRNTSCRN::screenshotNode(this);
			prntscrn->setSettingValue<bool>("hide-ui", originalHideUIValue);
		} else {
			(void) PRNTSCRN::screenshotNode(this);
		}
		(void) PRNTSCRN::screenshotNodeAdvanced(CCScene::get(), {nullptr}, {""_spr});

		prntscrn->setSettingValue<bool>("hide-player", originalHidePlayerValue);
	}
};

class $modify(MyEffectGameObject, EffectGameObject) {
    void triggerObject(GJBaseGameLayer* gjbgl, int p1, std::vector<int> const* p2) {
        EffectGameObject::triggerObject(gjbgl, p1, p2);
        if (!gjbgl || gjbgl->m_isEditor || !PlayLayer::get() || gjbgl != PlayLayer::get()) return;
        if (this->m_objectType != GameObjectType::UserCoin && this->m_objectType != GameObjectType::SecretCoin) {
	        if (this->m_objectID == 3663) {
	        	gjbgl->setUserFlag("should-show-death-screen"_spr, true);
	        	log::info("[EffectGameObject] should-show-death-screen set to true!");
	        }
	        return;
        }
        std::map<GameObject*, bool, XPositionComparator>& coinsMap = geode::cast::modify_cast<MyPlayLayer*>(static_cast<PlayLayer*>(gjbgl))->m_fields->coins;
        if (coinsMap.contains(this)) {
            coinsMap.at(this) = true;
            // log::info("collected coin number {}", static_cast<int>(std::distance(coinsMap.begin(), coinsMap.find(this))) + 1);
        }
    }
};

class $modify(MyProgressGameObject, ProgressGameObject) {
	void triggerObject(GJBaseGameLayer* gjbgl, int p1, std::vector<int> const* p2) {
		ProgressGameObject::triggerObject(gjbgl, p1, p2);
        if (!gjbgl || gjbgl->m_isEditor || !PlayLayer::get() || gjbgl != PlayLayer::get()) return;
		gjbgl->setUserFlag("should-show-death-screen"_spr, true);
	    log::info("[ProgressGameObject] should-show-death-screen set to true!");
	}
};