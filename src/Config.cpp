#include "pch.h"

#include "Config.h"
#include "Presence/AssetKeys.h"
#include "Presence/FormatTemplate.h"

#include <array>
#include <atomic>
#include <filesystem>
#include <format>
#include <fstream>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>

#include <toml.hpp>

namespace Config
{
	REX::TTomlSetting<std::int32_t> iSamplingIntervalMs{
		"General"sv,
		"iSamplingIntervalMs"sv,
		static_cast<std::int32_t>(kDefaultSamplingInterval.count())
	};
	REX::TTomlSetting<std::int32_t> iIrradiatedPercent{
		"General"sv,
		"iIrradiatedPercent"sv,
		kDefaultIrradiatedPercent
	};
	REX::TTomlSetting<bool> bDebugLogging{ "General"sv, "bDebugLogging"sv, false };

	// name is personal; quest, location, combat targets, and menu activity are spoilers
	REX::TTomlSetting<bool>        bShowPlayerName{ "Privacy"sv, "bShowPlayerName"sv, false };
	REX::TTomlSetting<bool>        bShowQuest{ "Privacy"sv, "bShowQuest"sv, true };
	REX::TTomlSetting<bool>        bShowLocation{ "Privacy"sv, "bShowLocation"sv, true };
	REX::TTomlSetting<bool>        bShowExactLocation{ "Privacy"sv, "bShowExactLocation"sv, true };
	REX::TTomlSetting<bool>        bShowCombatTarget{ "Privacy"sv, "bShowCombatTarget"sv, true };
	REX::TTomlSetting<bool>        bShowMenuActivity{ "Privacy"sv, "bShowMenuActivity"sv, true };
	REX::TTomlSetting<std::string> sApplicationID{ "Discord"sv, "sApplicationID"sv, "1533687297684537374" };

	REX::TTomlSetting<bool>         bMarkerArtwork{ "Assets"sv, "bMarkerArtwork"sv, true };
	REX::TTomlSetting<bool>         bStateBadge{ "Assets"sv, "bStateBadge"sv, true };
	REX::TTomlSetting<std::int32_t> iMarkerMaxDistance{
		"Assets"sv,
		"iMarkerMaxDistance"sv,
		kDefaultMarkerMaxDistance
	};
	REX::TTomlSetting<std::string> sAssetDefault{ "Assets"sv, "sAssetDefault"sv, std::string{ Presence::DefaultAssetKey(Presence::Asset::kFallout4) } };
	REX::TTomlSetting<std::string> sAssetMainMenu{ "Assets"sv, "sAssetMainMenu"sv, std::string{ Presence::DefaultAssetKey(Presence::Asset::kMainMenu) } };
	REX::TTomlSetting<std::string> sAssetLoading{ "Assets"sv, "sAssetLoading"sv, std::string{ Presence::DefaultAssetKey(Presence::Asset::kLoading) } };
	REX::TTomlSetting<std::string> sAssetCharacterCreation{ "Assets"sv, "sAssetCharacterCreation"sv, std::string{ Presence::DefaultAssetKey(Presence::Asset::kCharacterCreation) } };
	REX::TTomlSetting<std::string> sAssetPlayer{ "Assets"sv, "sAssetPlayer"sv, std::string{ Presence::DefaultAssetKey(Presence::Asset::kPlayer) } };
	REX::TTomlSetting<std::string> sAssetCombat{ "Assets"sv, "sAssetCombat"sv, std::string{ Presence::DefaultAssetKey(Presence::Asset::kCombat) } };
	REX::TTomlSetting<std::string> sAssetPowerArmor{ "Assets"sv, "sAssetPowerArmor"sv, std::string{ Presence::DefaultAssetKey(Presence::Asset::kPowerArmor) } };
	REX::TTomlSetting<std::string> sAssetIrradiated{ "Assets"sv, "sAssetIrradiated"sv, std::string{ Presence::DefaultAssetKey(Presence::Asset::kIrradiated) } };

	REX::TTomlSetting<std::string> sDetails{ "Format"sv, "sDetails"sv, std::string{ Config::kDefaultDetailsTemplate } };
	REX::TTomlSetting<std::string> sState{ "Format"sv, "sState"sv, std::string{ Config::kDefaultStateTemplate } };
	REX::TTomlSetting<std::string> sLargeText{ "Format"sv, "sLargeText"sv, std::string{ Config::kDefaultLargeTextTemplate } };
	REX::TTomlSetting<std::string> sSmallText{ "Format"sv, "sSmallText"sv, std::string{ Config::kDefaultSmallTextTemplate } };
	REX::TTomlSetting<std::string> sCombatSmallText{ "Format"sv, "sCombatSmallText"sv, std::string{ Config::kDefaultCombatSmallTextTemplate } };

	REX::TTomlSetting<std::string> sLabelMainMenu{ "Labels"sv, "sLabelMainMenu"sv, std::string{ Config::kDefaultLabelMainMenu } };
	REX::TTomlSetting<std::string> sLabelLoading{ "Labels"sv, "sLabelLoading"sv, std::string{ Config::kDefaultLabelLoading } };
	REX::TTomlSetting<std::string> sLabelCharacterCreation{ "Labels"sv, "sLabelCharacterCreation"sv, std::string{ Config::kDefaultLabelCharacterCreation } };
	REX::TTomlSetting<std::string> sLabelGameTitle{ "Labels"sv, "sLabelGameTitle"sv, std::string{ Config::kDefaultLabelGameTitle } };
	REX::TTomlSetting<std::string> sLabelInGame{ "Labels"sv, "sLabelInGame"sv, std::string{ Config::kDefaultLabelInGame } };
	REX::TTomlSetting<std::string> sLabelInCombat{ "Labels"sv, "sLabelInCombat"sv, std::string{ Config::kDefaultLabelInCombat } };
	REX::TTomlSetting<std::string> sLabelInPowerArmor{ "Labels"sv, "sLabelInPowerArmor"sv, std::string{ Config::kDefaultLabelInPowerArmor } };
	REX::TTomlSetting<std::string> sLabelIrradiated{ "Labels"sv, "sLabelIrradiated"sv, std::string{ Config::kDefaultLabelIrradiated } };
	REX::TTomlSetting<std::string> sLabelLevel{ "Labels"sv, "sLabelLevel"sv, std::string{ Config::kDefaultLabelLevelTemplate } };
	REX::TTomlSetting<std::string> sLabelBarter{ "Labels"sv, "sLabelBarter"sv, std::string{ Config::kDefaultLabelBarter } };
	REX::TTomlSetting<std::string> sLabelBarterNamed{ "Labels"sv, "sLabelBarterNamed"sv, std::string{ Config::kDefaultLabelBarterNamedTemplate } };
	REX::TTomlSetting<std::string> sLabelWorkbench{ "Labels"sv, "sLabelWorkbench"sv, std::string{ Config::kDefaultLabelWorkbench } };
	REX::TTomlSetting<std::string> sLabelWorkbenchNamed{ "Labels"sv, "sLabelWorkbenchNamed"sv, std::string{ Config::kDefaultLabelWorkbenchNamedTemplate } };
	REX::TTomlSetting<std::string> sLabelWorkshop{ "Labels"sv, "sLabelWorkshop"sv, std::string{ Config::kDefaultLabelWorkshop } };
	REX::TTomlSetting<std::string> sLabelTerminal{ "Labels"sv, "sLabelTerminal"sv, std::string{ Config::kDefaultLabelTerminal } };
	REX::TTomlSetting<std::string> sLabelLockpicking{ "Labels"sv, "sLabelLockpicking"sv, std::string{ Config::kDefaultLabelLockpicking } };
	REX::TTomlSetting<std::string> sLabelSitWait{ "Labels"sv, "sLabelSitWait"sv, std::string{ Config::kDefaultLabelSitWait } };
	REX::TTomlSetting<std::string> sLabelDialogue{ "Labels"sv, "sLabelDialogue"sv, std::string{ Config::kDefaultLabelDialogue } };
}

namespace
{
	inline constexpr auto kCustomPath = "Data/F4SE/Plugins/Fallout4RichPresenceCustom.toml"sv;
	inline constexpr auto kCustomHeader = "# User overrides saved by Fallout4RichPresence."sv;

	[[nodiscard]] constexpr std::size_t AssetIndex(Presence::Asset a_asset) noexcept
	{
		switch (a_asset)
		{
			case Presence::Asset::kFallout4:
				return 0;
			case Presence::Asset::kMainMenu:
				return 1;
			case Presence::Asset::kLoading:
				return 2;
			case Presence::Asset::kCharacterCreation:
				return 3;
			case Presence::Asset::kPlayer:
				return 4;
			case Presence::Asset::kCombat:
				return 5;
			case Presence::Asset::kPowerArmor:
				return 6;
			case Presence::Asset::kIrradiated:
				return 7;
		}

		return 0;
	}

	std::atomic<std::shared_ptr<const Config::Snapshot>> g_current{
		std::make_shared<const Config::Snapshot>()
	};
	std::unordered_map<const REX::ISetting*, Config::SettingFeedback> g_feedback;
	std::string                                                       g_startupApplicationID{ Config::sApplicationID.GetValue() };

	[[nodiscard]] std::string ResolveAssetKey(
		REX::TTomlSetting<std::string>& a_setting,
		Presence::Asset                 a_asset,
		std::string_view                a_name,
		std::string_view                a_previous,
		Config::Validation              a_validation)
	{
		auto value = a_setting.GetValue();
		if (Presence::IsValidAssetKey(value))
		{
			return value;
		}

		if (a_validation == Config::Validation::kQuiet)
		{
			g_feedback[&a_setting] = {
				Config::FeedbackSeverity::kError,
				"Use up to 32 lowercase ASCII letters, digits, or underscores, or leave empty for no image.",
				true
			};
			return std::string{ a_previous };
		}

		// the installed preset is the user's chosen baseline, so prefer it over the compiled-in key
		value = a_setting.GetValueDefault();
		if (!Presence::IsValidAssetKey(value))
		{
			value = Presence::DefaultAssetKey(a_asset);
		}

		a_setting.SetValue(value);
		REX::WARN("Assets.{} must be up to 32 lowercase ASCII letters, digits, or underscores, or empty for no image; using \"{}\"", a_name, value);
		return value;
	}

	[[nodiscard]] Presence::FormatTemplate ResolveTemplate(
		REX::TTomlSetting<std::string>& a_setting,
		std::string_view                a_default,
		std::string_view                a_section,
		std::string_view                a_name,
		const Presence::FormatTemplate& a_previous,
		Config::Validation              a_validation)
	{
		auto result = Presence::FormatTemplate::Compile(a_setting.GetValue());
		if (result)
		{
			return std::move(*result);
		}

		// every prefix of "{quest}" is invalid, so a keystroke must not discard the last good template
		if (a_validation == Config::Validation::kQuiet)
		{
			g_feedback[&a_setting] = {
				Config::FeedbackSeverity::kError,
				std::format("Invalid template at byte {}: {}.", result.error().position, result.error().message),
				true
			};
			return a_previous;
		}

		REX::WARN("{}.{} is invalid at byte {} ({}); using the installed preset", a_section, a_name, result.error().position, result.error().message);

		auto fallback = a_setting.GetValueDefault();
		auto compiled = Presence::FormatTemplate::Compile(fallback);
		if (!compiled)
		{
			fallback = std::string{ a_default };
			compiled = Presence::FormatTemplate::Compile(fallback);
		}

		a_setting.SetValue(fallback);
		if (compiled)
		{
			return std::move(*compiled);
		}

		REX::ERROR("Compiled-in default {}.{} is invalid; field disabled", a_section, a_name);
		return {};
	}

	[[nodiscard]] std::int32_t ResolveNumber(
		REX::TTomlSetting<std::int32_t>& a_setting,
		std::int32_t                     a_corrected,
		std::int32_t                     a_previous,
		Config::Validation               a_validation,
		std::string_view                 a_message)
	{
		if (a_setting.GetValue() == a_corrected)
			return a_corrected;
		if (a_validation == Config::Validation::kQuiet)
		{
			g_feedback[&a_setting] = { Config::FeedbackSeverity::kWarning, std::string{ a_message }, true };
			return a_previous;
		}
		REX::WARN("{} Using {}.", a_message, a_corrected);
		a_setting.SetValue(a_corrected);
		return a_corrected;
	}

	void RemoveSetting(toml::value& a_output, std::string_view a_section, std::string_view a_key)
	{
		auto&      root = a_output.as_table();
		const auto section = root.find(std::string{ a_section });
		if (section == root.end() || !section->second.is_table())
		{
			return;
		}

		section->second.as_table().erase(std::string{ a_key });
		if (section->second.as_table().empty())
		{
			root.erase(section);
		}
	}

	template <class T>
	void WriteOverride(toml::value& a_output, REX::TTomlSetting<T>& a_setting, std::string_view a_section, std::string_view a_key)
	{
		if (const auto* const feedback = Config::GetFeedback(a_setting); feedback && feedback->blocksSave)
		{
			return;
		}

		if (a_setting.GetValue() != a_setting.GetValueDefault())
		{
			a_setting.Save(&a_output);
		}
		else
		{
			RemoveSetting(a_output, a_section, a_key);
		}
	}

	[[nodiscard]] bool MarkImplicitTables(toml::value& a_value)
	{
		for (auto& [key, value] : a_value.as_table())
		{
			(void)key;
			if (value.is_table())
			{
				if (!MarkImplicitTables(value))
				{
					continue;
				}
				value.as_table_fmt().fmt = toml::table_format::implicit;
			}
			else
			{
				return false;
			}
		}
		return true;
	}

	void LogSaveError(std::string_view a_reason) noexcept
	{
		try
		{
			REX::ERROR("Failed to save {}: {}", kCustomPath, a_reason);
		}
		catch (...)
		{}
	}
}

namespace Config
{
	std::string_view Snapshot::GetAssetKey(Presence::Asset a_asset) const noexcept
	{
		return assetKeys[AssetIndex(a_asset)];
	}

	void Load()
	{
		const auto store = REX::FTomlSettingStore::GetSingleton();
		store->Init(
			"Data/F4SE/Plugins/Fallout4RichPresence.toml",
			kCustomPath.data());
		store->Load();
		g_startupApplicationID = sApplicationID.GetValue();
		Rebuild();
	}

	void Rebuild(Validation a_validation)
	{
		g_feedback.clear();

		const auto previous = Current();
		auto       snapshot = std::make_shared<Snapshot>();

		const auto samplingInterval = iSamplingIntervalMs.GetValue();
		snapshot->samplingInterval = std::chrono::milliseconds{ ResolveNumber(
			iSamplingIntervalMs,
			samplingInterval > 0 ? samplingInterval : static_cast<std::int32_t>(kDefaultSamplingInterval.count()),
			static_cast<std::int32_t>(previous->samplingInterval.count()), a_validation,
			"Sampling interval must be a positive 32-bit integer.") };

		const auto irradiatedDraft = iIrradiatedPercent.GetValue();
		const auto irradiatedPercent = std::clamp(
			irradiatedDraft,
			kMinimumIrradiatedPercent,
			kMaximumIrradiatedPercent);
		snapshot->irradiatedPercent = ResolveNumber(
			iIrradiatedPercent, irradiatedPercent, previous->irradiatedPercent, a_validation,
			std::format("Irradiated threshold must be between {} and {}.", kMinimumIrradiatedPercent, kMaximumIrradiatedPercent));

		const auto markerMaxDistanceDraft = iMarkerMaxDistance.GetValue();
		const auto markerMaxDistance = std::clamp(
			markerMaxDistanceDraft,
			kMinimumMarkerMaxDistance,
			kMaximumMarkerMaxDistance);
		snapshot->markerMaxDistance = ResolveNumber(
			iMarkerMaxDistance, markerMaxDistance, previous->markerMaxDistance, a_validation,
			std::format("Marker maximum distance must be between {} and {}.", kMinimumMarkerMaxDistance, kMaximumMarkerMaxDistance));

		const auto applicationID = sApplicationID.GetValue();
		if (!IsPlausibleApplicationID(applicationID))
		{
			g_feedback[&sApplicationID] = { FeedbackSeverity::kError, "Application ID must contain 17-20 decimal digits.", true };
		}
		else if (applicationID != g_startupApplicationID)
		{
			g_feedback[&sApplicationID] = { FeedbackSeverity::kInfo, "Restart Fallout 4 to use this application ID.", false };
		}

		snapshot->debugLogging = bDebugLogging.GetValue();
		snapshot->showPlayerName = bShowPlayerName.GetValue();
		snapshot->showQuest = bShowQuest.GetValue();
		snapshot->showLocation = bShowLocation.GetValue();
		snapshot->showExactLocation = bShowExactLocation.GetValue();
		snapshot->showCombatTarget = bShowCombatTarget.GetValue();
		snapshot->showMenuActivity = bShowMenuActivity.GetValue();
		snapshot->markerArtwork = bMarkerArtwork.GetValue();
		snapshot->stateBadge = bStateBadge.GetValue();
		snapshot->assetKeys[AssetIndex(Presence::Asset::kFallout4)] = ResolveAssetKey(sAssetDefault, Presence::Asset::kFallout4, "sAssetDefault"sv, previous->GetAssetKey(Presence::Asset::kFallout4), a_validation);
		snapshot->assetKeys[AssetIndex(Presence::Asset::kMainMenu)] = ResolveAssetKey(sAssetMainMenu, Presence::Asset::kMainMenu, "sAssetMainMenu"sv, previous->GetAssetKey(Presence::Asset::kMainMenu), a_validation);
		snapshot->assetKeys[AssetIndex(Presence::Asset::kLoading)] = ResolveAssetKey(sAssetLoading, Presence::Asset::kLoading, "sAssetLoading"sv, previous->GetAssetKey(Presence::Asset::kLoading), a_validation);
		snapshot->assetKeys[AssetIndex(Presence::Asset::kCharacterCreation)] = ResolveAssetKey(sAssetCharacterCreation, Presence::Asset::kCharacterCreation, "sAssetCharacterCreation"sv, previous->GetAssetKey(Presence::Asset::kCharacterCreation), a_validation);
		snapshot->assetKeys[AssetIndex(Presence::Asset::kPlayer)] = ResolveAssetKey(sAssetPlayer, Presence::Asset::kPlayer, "sAssetPlayer"sv, previous->GetAssetKey(Presence::Asset::kPlayer), a_validation);
		snapshot->assetKeys[AssetIndex(Presence::Asset::kCombat)] = ResolveAssetKey(sAssetCombat, Presence::Asset::kCombat, "sAssetCombat"sv, previous->GetAssetKey(Presence::Asset::kCombat), a_validation);
		snapshot->assetKeys[AssetIndex(Presence::Asset::kPowerArmor)] = ResolveAssetKey(sAssetPowerArmor, Presence::Asset::kPowerArmor, "sAssetPowerArmor"sv, previous->GetAssetKey(Presence::Asset::kPowerArmor), a_validation);
		snapshot->assetKeys[AssetIndex(Presence::Asset::kIrradiated)] = ResolveAssetKey(sAssetIrradiated, Presence::Asset::kIrradiated, "sAssetIrradiated"sv, previous->GetAssetKey(Presence::Asset::kIrradiated), a_validation);
		snapshot->details = ResolveTemplate(sDetails, kDefaultDetailsTemplate, "Format"sv, "sDetails"sv, previous->details, a_validation);
		snapshot->state = ResolveTemplate(sState, kDefaultStateTemplate, "Format"sv, "sState"sv, previous->state, a_validation);
		snapshot->largeText = ResolveTemplate(sLargeText, kDefaultLargeTextTemplate, "Format"sv, "sLargeText"sv, previous->largeText, a_validation);
		snapshot->smallText = ResolveTemplate(sSmallText, kDefaultSmallTextTemplate, "Format"sv, "sSmallText"sv, previous->smallText, a_validation);
		snapshot->combatSmallText = ResolveTemplate(sCombatSmallText, kDefaultCombatSmallTextTemplate, "Format"sv, "sCombatSmallText"sv, previous->combatSmallText, a_validation);
		snapshot->labelMainMenu = sLabelMainMenu.GetValue();
		snapshot->labelLoading = sLabelLoading.GetValue();
		snapshot->labelCharacterCreation = sLabelCharacterCreation.GetValue();
		snapshot->labelGameTitle = sLabelGameTitle.GetValue();
		snapshot->labelInGame = sLabelInGame.GetValue();
		snapshot->labelInCombat = sLabelInCombat.GetValue();
		snapshot->labelInPowerArmor = sLabelInPowerArmor.GetValue();
		snapshot->labelIrradiated = sLabelIrradiated.GetValue();
		snapshot->labelLevel = ResolveTemplate(sLabelLevel, kDefaultLabelLevelTemplate, "Labels"sv, "sLabelLevel"sv, previous->labelLevel, a_validation);
		snapshot->labelBarter = sLabelBarter.GetValue();
		snapshot->labelBarterNamed = ResolveTemplate(sLabelBarterNamed, kDefaultLabelBarterNamedTemplate, "Labels"sv, "sLabelBarterNamed"sv, previous->labelBarterNamed, a_validation);
		snapshot->labelWorkbench = sLabelWorkbench.GetValue();
		snapshot->labelWorkbenchNamed = ResolveTemplate(sLabelWorkbenchNamed, kDefaultLabelWorkbenchNamedTemplate, "Labels"sv, "sLabelWorkbenchNamed"sv, previous->labelWorkbenchNamed, a_validation);
		snapshot->labelWorkshop = sLabelWorkshop.GetValue();
		snapshot->labelTerminal = sLabelTerminal.GetValue();
		snapshot->labelLockpicking = sLabelLockpicking.GetValue();
		snapshot->labelSitWait = sLabelSitWait.GetValue();
		snapshot->labelDialogue = sLabelDialogue.GetValue();
		g_current.store(std::move(snapshot), std::memory_order_release);
	}

	std::shared_ptr<const Snapshot> Current() noexcept
	{
		return g_current.load(std::memory_order_acquire);
	}

	std::string GetApplicationID()
	{
		return sApplicationID.GetValue();
	}

	bool IsPlausibleApplicationID(std::string_view a_value) noexcept
	{
		return a_value.size() >= 17 &&
		       a_value.size() <= 20 &&
		       std::ranges::all_of(a_value, [](char a_character) {
				   return a_character >= '0' && a_character <= '9';
			   });
	}

	const SettingFeedback* GetFeedback(const REX::ISetting& a_setting) noexcept
	{
		const auto found = g_feedback.find(&a_setting);
		return found == g_feedback.end() ? nullptr : &found->second;
	}

	bool HasBlockingFeedback() noexcept
	{
		return std::ranges::any_of(g_feedback, [](const auto& a_feedback) {
			return a_feedback.second.blocksSave;
		});
	}

	SaveResult SaveOverrides()
	{
		try
		{
			Rebuild(Validation::kQuiet);

			// toml11 default-constructs to an empty (non-table) value whose as_table() throws
			toml::value output{ toml::table{} };
			if (std::filesystem::exists(kCustomPath))
			{
				auto result = toml::try_parse(kCustomPath.data());
				if (!result.is_ok())
				{
					LogSaveError("the existing file is not valid TOML"sv);
					return SaveResult::kIOError;
				}
				output = result.unwrap();
				// toml11 keeps the header as a comment, and each save writes it again
				auto& comments = output.comments();
				comments.erase(std::ranges::remove(comments, kCustomHeader).begin(), comments.end());
			}

			WriteOverride(output, iSamplingIntervalMs, "General"sv, "iSamplingIntervalMs"sv);
			WriteOverride(output, iIrradiatedPercent, "General"sv, "iIrradiatedPercent"sv);
			WriteOverride(output, bDebugLogging, "General"sv, "bDebugLogging"sv);
			WriteOverride(output, bShowPlayerName, "Privacy"sv, "bShowPlayerName"sv);
			WriteOverride(output, bShowQuest, "Privacy"sv, "bShowQuest"sv);
			WriteOverride(output, bShowLocation, "Privacy"sv, "bShowLocation"sv);
			WriteOverride(output, bShowExactLocation, "Privacy"sv, "bShowExactLocation"sv);
			WriteOverride(output, bShowCombatTarget, "Privacy"sv, "bShowCombatTarget"sv);
			WriteOverride(output, bShowMenuActivity, "Privacy"sv, "bShowMenuActivity"sv);
			WriteOverride(output, sApplicationID, "Discord"sv, "sApplicationID"sv);
			WriteOverride(output, bMarkerArtwork, "Assets"sv, "bMarkerArtwork"sv);
			WriteOverride(output, bStateBadge, "Assets"sv, "bStateBadge"sv);
			WriteOverride(output, iMarkerMaxDistance, "Assets"sv, "iMarkerMaxDistance"sv);
			WriteOverride(output, sAssetDefault, "Assets"sv, "sAssetDefault"sv);
			WriteOverride(output, sAssetMainMenu, "Assets"sv, "sAssetMainMenu"sv);
			WriteOverride(output, sAssetLoading, "Assets"sv, "sAssetLoading"sv);
			WriteOverride(output, sAssetCharacterCreation, "Assets"sv, "sAssetCharacterCreation"sv);
			WriteOverride(output, sAssetPlayer, "Assets"sv, "sAssetPlayer"sv);
			WriteOverride(output, sAssetCombat, "Assets"sv, "sAssetCombat"sv);
			WriteOverride(output, sAssetPowerArmor, "Assets"sv, "sAssetPowerArmor"sv);
			WriteOverride(output, sAssetIrradiated, "Assets"sv, "sAssetIrradiated"sv);
			WriteOverride(output, sDetails, "Format"sv, "sDetails"sv);
			WriteOverride(output, sState, "Format"sv, "sState"sv);
			WriteOverride(output, sLargeText, "Format"sv, "sLargeText"sv);
			WriteOverride(output, sSmallText, "Format"sv, "sSmallText"sv);
			WriteOverride(output, sCombatSmallText, "Format"sv, "sCombatSmallText"sv);
			WriteOverride(output, sLabelMainMenu, "Labels"sv, "sLabelMainMenu"sv);
			WriteOverride(output, sLabelLoading, "Labels"sv, "sLabelLoading"sv);
			WriteOverride(output, sLabelCharacterCreation, "Labels"sv, "sLabelCharacterCreation"sv);
			WriteOverride(output, sLabelGameTitle, "Labels"sv, "sLabelGameTitle"sv);
			WriteOverride(output, sLabelInGame, "Labels"sv, "sLabelInGame"sv);
			WriteOverride(output, sLabelInCombat, "Labels"sv, "sLabelInCombat"sv);
			WriteOverride(output, sLabelInPowerArmor, "Labels"sv, "sLabelInPowerArmor"sv);
			WriteOverride(output, sLabelIrradiated, "Labels"sv, "sLabelIrradiated"sv);
			WriteOverride(output, sLabelLevel, "Labels"sv, "sLabelLevel"sv);
			WriteOverride(output, sLabelBarter, "Labels"sv, "sLabelBarter"sv);
			WriteOverride(output, sLabelBarterNamed, "Labels"sv, "sLabelBarterNamed"sv);
			WriteOverride(output, sLabelWorkbench, "Labels"sv, "sLabelWorkbench"sv);
			WriteOverride(output, sLabelWorkbenchNamed, "Labels"sv, "sLabelWorkbenchNamed"sv);
			WriteOverride(output, sLabelWorkshop, "Labels"sv, "sLabelWorkshop"sv);
			WriteOverride(output, sLabelTerminal, "Labels"sv, "sLabelTerminal"sv);
			WriteOverride(output, sLabelLockpicking, "Labels"sv, "sLabelLockpicking"sv);
			WriteOverride(output, sLabelSitWait, "Labels"sv, "sLabelSitWait"sv);
			WriteOverride(output, sLabelDialogue, "Labels"sv, "sLabelDialogue"sv);

			(void)MarkImplicitTables(output);
			std::filesystem::create_directories(std::filesystem::path{ kCustomPath }.parent_path());
			std::ofstream file{ kCustomPath.data(), std::ios::trunc };
			if (!file)
			{
				LogSaveError("the file could not be opened for writing"sv);
				return SaveResult::kIOError;
			}

			file << kCustomHeader << '\n';
			if (!output.as_table().empty())
			{
				file << '\n'
					 << toml::format(output);
			}
			file.flush();
			if (!file)
			{
				LogSaveError("the write did not complete"sv);
				return SaveResult::kIOError;
			}
			return HasBlockingFeedback() ? SaveResult::kSkippedInvalid : SaveResult::kSuccess;
		}
		catch (const std::exception& a_exception)
		{
			LogSaveError(a_exception.what());
		}
		catch (...)
		{
			LogSaveError("unknown failure"sv);
		}
		return SaveResult::kIOError;
	}
}
