#include "Hooks.h"
#include "Settings.h"


namespace {
	constexpr auto kVersion = REL::Version{ versionMajor, versionMinor, versionPatch };
}

// Old-API plugin declaration (pre-NG runtime 1.10.163).
F4SE_PLUGIN_QUERY(const F4SE::QueryInterface* a_f4se, F4SE::PluginInfo* a_info)
{
	if (!a_f4se || !a_info) {
		return false;
	}

	if (a_f4se->RuntimeVersion() != REL::Version(F4SE::RUNTIME_1_10_163)) {
		return false;
	}

	a_info->infoVersion = F4SE::PluginInfo::kVersion;
	a_info->name = "DisableLevelUpHealing";
	a_info->version = kVersion.pack();

	return true;
}

// New-API plugin declaration (Next-Gen runtimes, 1.10.980+).
F4SE_PLUGIN_VERSION = []() noexcept {
	F4SE::PluginVersionData v = {};

	v.PluginVersion(kVersion);
	v.PluginName("DisableLevelUpHealing");
	v.AuthorName("ForestJ316");
	v.UsesAddressLibrary(true);
	v.UsesAddressLibraryNG(true);
	v.UsesSigScanning(false);
	v.HasNoStructUse(false);
	//v.IsLayoutDependent(true);
	//v.IsLayoutDependentNG(true);
	// Leaving layout dependence unset makes F4SE enforce this bounded list.
	v.CompatibleVersions({
		F4SE::RUNTIME_1_10_984,
		F4SE::RUNTIME_1_11_240
	});

	return v;
}();

void MessageHandler(F4SE::MessagingInterface::Message* a_msg)
{
	switch (a_msg->type)
	{
		case F4SE::MessagingInterface::kGameDataReady:
			Settings::ReadIniSettings();
			break;
		default:
			break;
	}
}

F4SE_PLUGIN_LOAD(const F4SE::LoadInterface* a_f4se)
{
	F4SE::Init(a_f4se, { .log = false, .trampoline = true, .trampolineSize = 14 });

	if (!F4SE::GetMessagingInterface()->RegisterListener(MessageHandler)) {
		return false;
	}

	Hooks::Hook();

	return true;
}
