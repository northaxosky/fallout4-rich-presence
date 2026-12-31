#include "Host/SettingsPage.h"
#include "Host/Navigation.h"

#include "Config.h"
#include "Logging.h"
#include "Presence/Activity.h"
#include "Presence/FormatTemplate.h"

#include <REX/TTomlSetting.h>

#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace Host::SettingsPage
{
	namespace
	{
		namespace ui = dmui::ui;

		inline constexpr std::uint32_t kLabelLimit = 127;
		inline constexpr std::uint32_t kApplicationIDLimit = 31;

		// the TOML settings hold the values, so every field is bound
		struct Settings
		{};

		using Condition = dmui::Condition<Settings>;

		[[nodiscard]] Condition While(const REX::TTomlSetting<bool>& a_setting)
		{
			return [setting = &a_setting](const Settings&) { return setting->GetValue(); };
		}

		[[nodiscard]] dmui::FieldFeedback Feedback(const REX::ISetting& a_setting)
		{
			const auto* const feedback = Config::GetFeedback(a_setting);
			if (!feedback)
				return {};
			auto severity = dmui::Severity::kInfo;
			switch (feedback->severity)
			{
				case Config::FeedbackSeverity::kInfo:
					break;
				case Config::FeedbackSeverity::kWarning:
					severity = dmui::Severity::kWarning;
					break;
				case Config::FeedbackSeverity::kError:
					severity = dmui::Severity::kError;
					break;
			}
			return { severity, feedback->message };
		}

		[[nodiscard]] std::span<const ui::TextSpan> StyleTokens(std::string_view a_text)
		{
			// the host reads the spans after this returns
			static std::vector<ui::TextSpan> spans;
			spans.clear();
			for (auto open = a_text.find('{'); open != std::string_view::npos;)
			{
				const auto close = a_text.find('}', open);
				const auto closed = close != std::string_view::npos;
				const auto end = closed ? close + 1 : a_text.size();
				const auto known = closed && Presence::FindFormatToken(a_text.substr(open + 1, close - open - 1));
				spans.push_back(ui::MakeSpan(open, end - open, { .tone = known ? ui::Tone::kAccent : ui::Tone::kError }));
				open = a_text.find('{', end);
			}
			return spans;
		}

		[[nodiscard]] ui::TextInputOptions TemplateInput()
		{
			return { .maxBytes = static_cast<std::uint32_t>(Presence::kFormatTemplateSourceLimit), .styler = &StyleTokens };
		}

		// declares the fields and draws them with the feedback Config keeps per setting
		class Form
		{
		public:
			Form()
			{
				AddGeneral();
				AddPrivacy();
				AddFormat();
				AddLabels();
				AddAssets();
				AddDiscord();
			}

			[[nodiscard]] const dmui::Fields<Settings>& Fields() const noexcept { return fields_; }

			[[nodiscard]] ui::Edit Draw() const
			{
				Settings settings;
				ui::Edit total;
				for (const auto& group : groups_)
				{
					if (ui::Section section{ group.section.id, { .title = group.section.title, .icon = group.section.icon, .collapsible = group.section.collapsible, .collapsed = group.section.collapsed } })
					{
						for (const auto& row : group.rows)
						{
							const auto edit = fields_.Place(settings, row.id, { .feedback = Feedback(*row.setting) });
							total.changed |= edit.changed;
							total.completed |= edit.completed;
						}
					}
				}
				return total;
			}

			void Reset() const
			{
				Settings settings;
				fields_.Reset(settings);
			}

		private:
			struct Row
			{
				const char*          id;
				const REX::ISetting* setting;
			};

			struct Group
			{
				dmui::Section    section;
				std::vector<Row> rows;
			};

			void AddGroup(const dmui::Section& a_section)
			{
				fields_.Add(a_section);
				groups_.push_back({ a_section, {} });
			}

			// a_add receives the binding and the row's text; the list copies the text
			template <class T, class Add>
			void AddRow(const char* a_id, REX::TTomlSetting<T>& a_setting, Condition a_enabledIf, Add a_add)
			{
				const auto label = std::string{ "$RichPresence_Setting_" } + a_id;
				const auto help = label + "_Help";
				a_add(
					dmui::Bind<Settings>(
						[setting = &a_setting](const Settings&) { return setting->GetValue(); },
						[setting = &a_setting](Settings&, const T& a_value) { setting->SetValue(a_value); },
						a_setting.GetValueDefault()),
					dmui::FieldInfo<Settings>{ .label = label, .help = help, .enabledIf = std::move(a_enabledIf) });
				groups_.back().rows.push_back({ a_id, &a_setting });
			}

			void Toggle(const char* a_id, REX::TTomlSetting<bool>& a_setting, Condition a_enabledIf = {})
			{
				AddRow(a_id, a_setting, std::move(a_enabledIf), [&](auto a_binding, auto a_info) {
					fields_.Add(dmui::Bool<Settings>{ a_id, std::move(a_binding), std::move(a_info) });
				});
			}

			void Number(const char* a_id, REX::TTomlSetting<std::int32_t>& a_setting, const ui::NumericOptions<std::int32_t>& a_options, Condition a_enabledIf = {})
			{
				AddRow(a_id, a_setting, std::move(a_enabledIf), [&](auto a_binding, auto a_info) {
					fields_.Add(dmui::Number<Settings, std::int32_t>{ a_id, std::move(a_binding), std::move(a_info), a_options });
				});
			}

			void Text(const char* a_id, REX::TTomlSetting<std::string>& a_setting, const ui::TextInputOptions& a_options)
			{
				AddRow(a_id, a_setting, {}, [&](auto a_binding, auto a_info) {
					fields_.Add(dmui::Text<Settings>{ a_id, std::move(a_binding), std::move(a_info), a_options });
				});
			}

			void AddGeneral()
			{
				AddGroup({ .id = "general", .title = "$RichPresence_Group_general", .icon = "gear" });
				Number("iSamplingIntervalMs", Config::iSamplingIntervalMs, { .min = 100, .max = 5000, .unit = " ms" });
				Number("iIrradiatedPercent", Config::iIrradiatedPercent, { .min = Config::kMinimumIrradiatedPercent, .max = Config::kMaximumIrradiatedPercent, .unit = "%", .clamp = true }, While(Config::bStateBadge));
				Toggle("bDebugLogging", Config::bDebugLogging);
			}

			void AddPrivacy()
			{
				AddGroup({ .id = "privacy", .title = "$RichPresence_Group_privacy", .icon = "lock" });
				Toggle("bShowPlayerName", Config::bShowPlayerName);
				Toggle("bShowQuest", Config::bShowQuest);
				Toggle("bShowLocation", Config::bShowLocation);
				Toggle("bShowExactLocation", Config::bShowExactLocation, While(Config::bShowLocation));
				Toggle("bShowCombatTarget", Config::bShowCombatTarget);
				Toggle("bShowMenuActivity", Config::bShowMenuActivity);
			}

			void AddFormat()
			{
				AddGroup({ .id = "format", .title = "$RichPresence_Group_format", .icon = "brackets-curly" });
				Text("sDetails", Config::sDetails, TemplateInput());
				Text("sState", Config::sState, TemplateInput());
				Text("sLargeText", Config::sLargeText, TemplateInput());
				Text("sSmallText", Config::sSmallText, TemplateInput());
				Text("sCombatSmallText", Config::sCombatSmallText, TemplateInput());
			}

			void AddLabels()
			{
				const ui::TextInputOptions label{ .maxBytes = kLabelLimit };
				AddGroup({ .id = "labels", .title = "$RichPresence_Group_labels", .icon = "tag", .collapsible = true, .collapsed = true });
				Text("sLabelMainMenu", Config::sLabelMainMenu, label);
				Text("sLabelLoading", Config::sLabelLoading, label);
				Text("sLabelCharacterCreation", Config::sLabelCharacterCreation, label);
				Text("sLabelGameTitle", Config::sLabelGameTitle, label);
				Text("sLabelInGame", Config::sLabelInGame, label);
				Text("sLabelInCombat", Config::sLabelInCombat, label);
				Text("sLabelInPowerArmor", Config::sLabelInPowerArmor, label);
				Text("sLabelIrradiated", Config::sLabelIrradiated, label);
				Text("sLabelLevel", Config::sLabelLevel, TemplateInput());
				Text("sLabelBarter", Config::sLabelBarter, label);
				Text("sLabelBarterNamed", Config::sLabelBarterNamed, TemplateInput());
				Text("sLabelWorkbench", Config::sLabelWorkbench, label);
				Text("sLabelWorkbenchNamed", Config::sLabelWorkbenchNamed, TemplateInput());
				Text("sLabelWorkshop", Config::sLabelWorkshop, label);
				Text("sLabelTerminal", Config::sLabelTerminal, label);
				Text("sLabelLockpicking", Config::sLabelLockpicking, label);
				Text("sLabelSitWait", Config::sLabelSitWait, label);
				Text("sLabelDialogue", Config::sLabelDialogue, label);
			}

			void AddAssets()
			{
				const ui::TextInputOptions key{ .maxBytes = static_cast<std::uint32_t>(Presence::kActivityAssetKeyLimit) };
				AddGroup({ .id = "assets", .title = "$RichPresence_Group_assets", .icon = "images" });
				Toggle("bMarkerArtwork", Config::bMarkerArtwork, While(Config::bShowLocation));
				Toggle("bStateBadge", Config::bStateBadge);
				// it also bounds the interior location fallback, so artwork alone does not gate it
				Number("iMarkerMaxDistance", Config::iMarkerMaxDistance, { .min = Config::kMinimumMarkerMaxDistance, .max = Config::kMaximumMarkerMaxDistance, .unit = " units", .clamp = true }, While(Config::bShowLocation));
				Text("sAssetDefault", Config::sAssetDefault, key);
				Text("sAssetMainMenu", Config::sAssetMainMenu, key);
				Text("sAssetLoading", Config::sAssetLoading, key);
				Text("sAssetCharacterCreation", Config::sAssetCharacterCreation, key);
				Text("sAssetPlayer", Config::sAssetPlayer, key);
				Text("sAssetCombat", Config::sAssetCombat, key);
				Text("sAssetPowerArmor", Config::sAssetPowerArmor, key);
				Text("sAssetIrradiated", Config::sAssetIrradiated, key);
			}

			void AddDiscord()
			{
				AddGroup({ .id = "discord", .title = "$RichPresence_Group_discord", .icon = "discord-logo" });
				Text("sApplicationID", Config::sApplicationID, { .maxBytes = kApplicationIDLimit });
			}

			dmui::Fields<Settings> fields_;
			std::vector<Group>     groups_;
		};

		// lives until the game exits, as the host may draw it until then
		class Page
		{
		public:
			explicit Page(dmui::Client& a_client) :
				client_(a_client)
			{}

			[[nodiscard]] dmui::Page Register()
			{
				const auto page = client_.AddPage(kSettingsPage, [this] { Draw(); }, form_.Fields());
				if (page)
				{
					// search can run this from another page, so open the one that asks
					client_.AddAction(
						{ .id = "dearmodding.richpresence.reset_settings", .name = "$RichPresence_ResetAll", .icon = "arrow-counter-clockwise", .tooltip = "$RichPresence_ResetTooltip", .page = page },
						[this, page](const dmui::ActionEvent&) {
							resetRequested_ = true;
							client_.SelectPage(page);
						});
				}
				return page;
			}

		private:
			void Draw()
			{
				if (std::exchange(resetRequested_, false))
					AskReset();
				resetDialog_.Poll();

				ui::Text("$RichPresence_Note_Storage", { .tone = ui::Tone::kMuted, .wrap = true });
				const auto edit = form_.Draw();
				if (edit.changed)
				{
					Config::Rebuild(Config::Validation::kQuiet);
					Logging::Configure();
					unsaved_ = true;
				}
				// a text field also completes when it loses focus unchanged
				if (edit.completed && unsaved_)
					Save();
			}

			void AskReset()
			{
				resetDialog_.Open(
					client_,
					{ .title = "$RichPresence_ResetTitle", .body = "$RichPresence_ResetTooltip", .acceptLabel = "$RichPresence_ResetAccept", .cancelLabel = "$RichPresence_ResetCancel" },
					[this](std::string_view) -> std::optional<std::string> {
						form_.Reset();
						Config::Rebuild();
						Logging::Configure();
						Save();
						return std::nullopt;
					});
			}

			void Save()
			{
				unsaved_ = false;
				switch (Config::SaveOverrides())
				{
					case Config::SaveResult::kSuccess:
						client_.SetStatus(dmui::Severity::kSuccess, "$RichPresence_SettingsSaved");
						break;
					case Config::SaveResult::kSkippedInvalid:
						client_.SetStatus(dmui::Severity::kWarning, "$RichPresence_SettingsInvalid");
						break;
					case Config::SaveResult::kIOError:
						client_.SetStatus(dmui::Severity::kError, "$RichPresence_SettingsSaveFailed");
						break;
				}
			}

			dmui::Client&       client_;
			Form                form_;
			dmui::DialogSession resetDialog_;
			bool                resetRequested_{};
			bool                unsaved_{};
		};
	}

	dmui::Page Add(dmui::Client& a_client)
	{
		static Page page{ a_client };
		return page.Register();
	}
}
