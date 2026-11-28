#include <fstream>
#include "Settings.hpp"
#include "Manager.hpp"
#include "boilerplate.hpp"

#define manager Manager::getSharedInstance()

using namespace geode::prelude;

$on_mod(Loaded) {
	Mod::get()->setLoggingEnabled(Mod::get()->getSettingValue<bool>("logging"));
	(void) Mod::get()->registerCustomSettingType("configdir", &MyButtonSettingV3::parse);
	(void) Mod::get()->registerCustomSettingType("refresh", &MyButtonSettingV3::parse);

	addResourceQuotes();

	const asp::fs::Path& oldDNBMessages = (dirs::getModConfigDir() / "raydeeux.disturbingnewbests" / "custom.txt");
	if (oldDNBMessages.exists() && !Mod::get()->getSavedValue<bool>("migrationFromDNBSuccess")) {
		log::info("std::filesystem::exists(oldDNBMessages): {}", oldDNBMessages.exists());
		log::info("Storing oldDNBMessages now.");
		const std::filesystem::path& oldDNBMessagesPath = oldDNBMessages.toStdPath().unwrapOr(std::filesystem::path{});
		std::ifstream dNBFile(oldDNBMessagesPath);
		std::string dNBStr;
		while (std::getline(dNBFile, dNBStr)) {
			manager->dNBMigration.push_back(geode::utils::string::trim(dNBStr));
			log::info("{}", dNBStr);
		}
		log::info("Finished storing oldDNBMessages.");
	}

	// code adapted with permission from dialouge handler original author thesillydoggo: https://discord.com/channels/911701438269386882/911702535373475870/1212633554345918514 --erymanthus | raydeeux

	auto pathCustom = (Mod::get()->getConfigDir() / "custom.txt");
	if (!pathCustom.exists()) {
		if (manager->dNBMigration.empty()) {
			log::info("dNBMigration was empty. Confirm \"std::filesystem::exists(oldDNBMessages)\" didn't appear earlier in the logs.");
			std::string content = R"(lorem ipsum
abc def
sample text
each line is a new "new best" message
[make sure to edit this file!])";
			(void) utils::file::writeString(pathCustom, content);
		} else if (oldDNBMessages.exists()) {
			if (!manager->dNBMigration.empty()) {
				log::info("Migrating custom messages from DisturbingNewBests. Buckle up!");
				/*
				for (std::string dNBCustomMessage : dNBMigration) {
					// std::string stringToMigrate = dNBCustomMessage;
					utils::file::writeString(pathCustom,  fmt::format("{}\n", dNBCustomMessage));
				}
				*/
				const std::filesystem::path& oldDNBMessagesPath = oldDNBMessages.toStdPath().unwrapOr(std::filesystem::path{});
				const std::filesystem::path& pathCustomPath = pathCustom.toStdPath().unwrapOr(std::filesystem::path{});
				std::filesystem::copy(oldDNBMessagesPath, pathCustomPath);
				log::info("Finished migrating messages from DisturbingNewBests. Confirm nothing went terribly wrong.");
				Mod::get()->setSavedValue("migrationFromDNBSuccess", true);
			} else {
				log::error("Migration failed! What happened?");
				std::string content = R"(migration failed, womp womp
migration failed, womp womp
migration failed, womp womp
migration failed, womp womp)";
				(void) utils::file::writeString(pathCustom, content);
			}
		}
	}

	addQuotes("custom");

	listenForSettingChanges<bool>("default", [](bool) {
		managerReset();
	});

	listenForSettingChanges<bool>("brandonRogers", [](bool) {
		managerReset();
	});

	listenForSettingChanges<bool>("snl50", [](bool) {
		managerReset();
	});

	listenForSettingChanges<bool>("custom", [](bool) {
		managerReset();
	});

	listenForSettingChanges<bool>("noHyphens", [](bool) {
		managerReset();
	});

	listenForSettingChanges<bool>("logging", [](bool newLogging) {
		Mod::get()->setLoggingEnabled(newLogging);
	});
}