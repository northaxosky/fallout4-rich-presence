#include "Host/Client.h"
#include "Host/HomePage.h"
#include "Host/Navigation.h"
#include "Host/SettingsPage.h"

#include <exception>
#include <utility>

namespace Host
{
	namespace
	{
		dmui::Client g_client{ { .id = kClientID,
			.name = "$RichPresence_ClientName",
			.version = { PLUGIN_VERSION_MAJOR, PLUGIN_VERSION_MINOR },
			.icon = "discord-logo" } };

		std::vector<Game::Conflict> g_conflicts;

		void ReportConflicts()
		{
			for (const auto& conflict : g_conflicts)
			{
				g_client.ReportDiagnostic({ .summary = "$RichPresence_ConflictWarning",
					.detail = conflict.displayName,
					.scope = conflict.module });
			}
		}
	}

	void SetConflicts(std::vector<Game::Conflict> a_conflicts) noexcept
	{
		g_conflicts = std::move(a_conflicts);
	}

	void Connect(const REL::Version& a_runtime) noexcept
	{
		try
		{
			if (const auto result = g_client.Connect(); !result)
			{
				if (result == DMUI_RESULT_HOST_NOT_INITIALIZED)
					REX::INFO("No DearModdingUI host is loaded; no in-game settings page this session");
				else
					REX::ERROR("DearModdingUI registration failed: {}; the in-game pages need DearModdingUI 0.3.0 or newer", result.Name());
				return;
			}

			ReportConflicts();
			if (const auto result = g_client.AddCategory(kGeneralCategory); !result)
			{
				REX::ERROR("DearModdingUI category registration failed: {}", result.Name());
				return;
			}

			const auto settingsPage = SettingsPage::Add(g_client);
			const auto homePage = HomePage::Add(g_client, { a_runtime.string(), std::move(g_conflicts), settingsPage });
			if (!settingsPage || !homePage)
			{
				REX::ERROR("DearModdingUI refused a page; its Health page names the reason");
				return;
			}

			REX::INFO("Registered as '{}' with the DearModdingUI host", kClientID);
		}
		catch (const std::exception& a_exception)
		{
			try
			{
				REX::ERROR("DearModdingUI setup failed: {}", a_exception.what());
			}
			catch (...)
			{}
		}
		catch (...)
		{
			try
			{
				REX::ERROR("DearModdingUI setup failed");
			}
			catch (...)
			{}
		}
	}
}
