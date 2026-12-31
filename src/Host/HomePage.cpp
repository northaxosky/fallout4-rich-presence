#include "Host/HomePage.h"
#include "Host/Navigation.h"
#include "Host/SettingsPage.h"

#include "Discord/Worker.h"
#include "Game/Tick.h"
#include "Presence/Activity.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <format>
#include <string>
#include <string_view>
#include <utility>

namespace Host::HomePage
{
	namespace
	{
		namespace ui = dmui::ui;

		inline constexpr auto kGitHubURL = "https://github.com/northaxosky/fallout4-rich-presence";

		void DrawValue(const char* a_id, const char* a_label, std::string_view a_value, ui::Tone a_tone = ui::Tone::kInherit)
		{
			if (ui::Field row{ a_id, { .label = a_label } })
				ui::Text(a_value, { .tone = a_tone, .wrap = true });
		}

		void DrawWelcome()
		{
			if (ui::Panel panel{ "welcome" })
			{
				{
					const ui::Font title{ dmui::FontRole::kTitle };
					ui::Text("$RichPresence_WelcomeTitle");
				}
				ui::Text("$RichPresence_WelcomeBody", { .wrap = true });
			}
		}

		void DrawHealth(const Info& a_info, const Discord::Status& a_status)
		{
			using enum Discord::ConnectionState;
			if (a_status.state == kDisabled)
				ui::Text("$RichPresence_HealthDisabled", { .tone = ui::Tone::kDisabled, .wrap = true });
			else if (a_status.state == kFailed)
				ui::Text("$RichPresence_HealthFailed", { .tone = ui::Tone::kError, .wrap = true });
			else if (!a_info.conflicts.empty())
				ui::Text("$RichPresence_HealthConflict", { .tone = ui::Tone::kError, .wrap = true });
			else if (a_status.state == kConnected)
				ui::Text("$RichPresence_HealthConnected", { .tone = ui::Tone::kSuccess, .wrap = true });
			else
				ui::Text("$RichPresence_HealthWaiting", { .tone = ui::Tone::kWarning, .wrap = true });
		}

		void DrawShortcuts(dmui::Client& a_client, const Info& a_info)
		{
			if (ui::Layout line{ "shortcuts", { ui::Fit(), ui::Fit() } })
			{
				line.Next();
				if (ui::Button({ .label = "$RichPresence_OpenPrivacy", .icon = "lock" }))
					a_client.RevealField(a_info.settingsPage, SettingsPage::kPrivacyField);
				line.Next();
				if (ui::Button({ .label = "$RichPresence_OpenApplicationID", .icon = "discord-logo" }))
					a_client.RevealField(a_info.settingsPage, SettingsPage::kApplicationIDField);
			}
		}

		[[nodiscard]] std::string ElapsedText(std::int64_t a_startTimestamp)
		{
			using namespace std::chrono;
			const auto now = floor<seconds>(system_clock::now());
			const auto elapsed = (std::max)(now - sys_seconds{ seconds{ a_startTimestamp } }, seconds{ 0 });
			return std::format("{:%T}", elapsed);
		}

		void DrawPresence(const Presence::Activity& a_activity)
		{
			if (ui::Section section{ "live-presence", { .title = "$RichPresence_LivePresence", .icon = "monitor" } })
			{
				if (ui::Table table{ "fields", { .noHeader = true, .columns = { { .label = "$RichPresence_LivePresence", .cell = ui::Units(10) }, { .label = "$RichPresence_LivePresence" } } } })
				{
					const auto row = [&](std::string_view a_label, std::string_view a_value) {
						table.Next();
						ui::Text(a_label, { .tone = ui::Tone::kMuted });
						table.Next();
						if (a_value.empty())
							ui::Text("—", { .tone = ui::Tone::kMuted });
						else
							ui::Text(a_value, { .wrap = true });
					};
					row("$RichPresence_FieldDetails", a_activity.details);
					row("$RichPresence_FieldState", a_activity.state);
					row("$RichPresence_FieldLargeImage", a_activity.largeImage);
					row("$RichPresence_FieldLargeText", a_activity.largeText);
					row("$RichPresence_FieldSmallImage", a_activity.smallImage);
					row("$RichPresence_FieldSmallText", a_activity.smallText);
					if (a_activity.startTimestamp != 0)
						row("$RichPresence_FieldElapsed", ElapsedText(a_activity.startTimestamp));
				}
				ui::Text("$RichPresence_BlankImageNote", { .tone = ui::Tone::kMuted, .wrap = true });
			}
		}

		void DrawConnectionState(Discord::ConnectionState a_state)
		{
			const auto draw = [](std::string_view a_text, ui::Tone a_tone) {
				DrawValue("state", "$RichPresence_ConnectionState", a_text, a_tone);
			};
			switch (a_state)
			{
				case Discord::ConnectionState::kDisabled:
					return draw("$RichPresence_StateDisabled", ui::Tone::kDisabled);
				case Discord::ConnectionState::kConnecting:
					return draw("$RichPresence_StateConnecting", ui::Tone::kWarning);
				case Discord::ConnectionState::kConnected:
					return draw("$RichPresence_StateConnected", ui::Tone::kSuccess);
				case Discord::ConnectionState::kFailed:
					return draw("$RichPresence_StateFailed", ui::Tone::kError);
			}
		}

		void DrawConnection(const Info& a_info, const Discord::Status& a_status)
		{
			if (ui::Section section{ "connection", { .title = "$RichPresence_Connection", .icon = "gauge" } })
			{
				DrawConnectionState(a_status.state);
				if (a_status.state == Discord::ConnectionState::kConnected)
					DrawValue("pipe", "$RichPresence_Pipe", std::format("discord-ipc-{}", a_status.pipeIndex));
				DrawValue("sent", "$RichPresence_ActivitiesSent", std::to_string(a_status.sentCount));
				if (!a_status.lastError.empty())
					DrawValue("error", "$RichPresence_LastError", a_status.lastError, ui::Tone::kError);
				for (const auto& conflict : a_info.conflicts)
				{
					const ui::Id id{ conflict.module };
					DrawValue("conflict", "$RichPresence_Conflict", std::format("{} ({})", conflict.displayName, conflict.module), ui::Tone::kError);
				}
				if (!a_info.conflicts.empty())
					ui::Text("$RichPresence_ConflictWarning", { .tone = ui::Tone::kError, .wrap = true });
			}
		}

		void DrawAbout(const Info& a_info)
		{
			if (ui::Section section{ "about", { .title = "$RichPresence_About", .icon = "info" } })
			{
				DrawValue("version", "$RichPresence_PluginVersion", PLUGIN_VERSION);
				DrawValue("runtime", "$RichPresence_GameRuntime", a_info.runtime);
				DrawValue("markers", "$RichPresence_MarkersCached", std::to_string(Game::Tick::GetMarkerCount()));
			}
		}

		void DrawLinks(dmui::Client& a_client)
		{
			if (ui::Section section{ "links", { .title = "$RichPresence_QuickLinks", .icon = "link" } })
			{
				const std::array links{
					ui::Link{ .label = "GitHub", .open = { .target = kGitHubURL }, .icon = "github-logo", .tooltip = "$RichPresence_GitHubNote" }
				};
				ui::LinkRow("project", links);
				// the host draws on after a failed launch without telling the player
				if (DMUI_IsFailedExternalOpen(ui::LastResult()))
					a_client.PostNotification({ .message = "$RichPresence_LinksFailed", .severity = dmui::Severity::kError });
			}
		}

		void DrawFaq()
		{
			if (ui::Section section{ "faq", { .title = "$RichPresence_Faq", .icon = "question" } })
			{
				const std::array entries{
					ui::FaqEntry{ "blank-image", "$RichPresence_FaqBlankImage", "$RichPresence_FaqBlankImageAnswer" },
					ui::FaqEntry{ "privacy", "$RichPresence_FaqPrivacy", "$RichPresence_FaqPrivacyAnswer" },
					ui::FaqEntry{ "runtimes", "$RichPresence_FaqRuntimes", "$RichPresence_FaqRuntimesAnswer" },
					ui::FaqEntry{ "storage", "$RichPresence_FaqStorage", "$RichPresence_FaqStorageAnswer" }
				};
				ui::Faq("questions", entries);
			}
		}

		void Draw(dmui::Client& a_client, const Info& a_info)
		{
			const auto status = Discord::Worker::GetStatus();
			DrawWelcome();
			DrawHealth(a_info, status);
			DrawShortcuts(a_client, a_info);
			DrawPresence(Game::Tick::GetPublishedActivity());
			DrawConnection(a_info, status);
			DrawAbout(a_info);
			DrawLinks(a_client);
			DrawFaq();
		}
	}

	dmui::Page Add(dmui::Client& a_client, Info a_info)
	{
		return a_client.AddPage(kHomePage, [&a_client, info = std::move(a_info)] { Draw(a_client, info); });
	}
}
