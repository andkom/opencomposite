#pragma once

class Config {
public:
	Config();
	~Config();

	bool RenderCustomHands() const { return renderCustomHands; }
	vr::HmdColor_t HandColour() const { return handColour; }
	float SupersampleRatio() const { return supersampleRatio; }
	bool Haptics() const { return haptics; }
	bool AdmitUnknownProps() const { return admitUnknownProps; }
	inline bool LogGetTrackedProperty() const { return logGetTrackedProperty; }
	inline bool StopOnSoftAbort() const { return stopOnSoftAbort; }
	inline bool DX10Mode() const { return dx10Mode; }
	inline bool EnableHiddenMeshFix() const { return enableHiddenMeshFix; }
	inline bool InvertUsingShaders() const { return invertUsingShaders; }
	inline bool InitUsingVulkan() const { return initUsingVulkan; }
	float HiddenMeshVerticalScale() const { return hiddenMeshVerticalScale; }
	inline bool LogAllOpenVRCalls() const { return logAllOpenVRCalls; }
	inline bool DiagSuppressLeftX() const { return diagSuppressLeftX; }
	inline bool DiagSuppressLeftXActions() const { return diagSuppressLeftX || diagSuppressLeftXActions; }
	inline bool DiagSuppressLeftXLegacy() const { return diagSuppressLeftX || diagSuppressLeftXLegacy; }
	inline bool DiagSuppressAllLegacy() const { return diagSuppressAllLegacy; }
	inline bool EnforceActionSetActivity() const { return enforceActionSetActivity; }

private:
	static int ini_handler(
	    void* user, const char* section,
	    const char* name, const char* value,
	    int lineno);

	bool renderCustomHands = true;
	vr::HmdColor_t handColour = vr::HmdColor_t{ 0.3f, 0.3f, 0.3f, 1 };
	float supersampleRatio = 1.0f;
	bool haptics = true;
	bool admitUnknownProps = false;
	bool logGetTrackedProperty = false;
	bool stopOnSoftAbort = false;
	bool dx10Mode = false;
	bool enableHiddenMeshFix = true;
	bool invertUsingShaders = false;
	bool initUsingVulkan = false;
	float hiddenMeshVerticalScale = 1.0f;
	bool logAllOpenVRCalls = false;
	// Report actions whose action set was not activated in the last UpdateActionState as inactive, like SteamVR does.
	// Needed for OpenXR runtimes that report every bound action as active regardless of xrSyncActions (MoltenVR 1.2.0).
	bool enforceActionSetActivity = false;
	// DIAG (X-button investigation): hide the left X button from the game on every OpenComposite path:
	// the five /actions/interact actions bound to it and k_EButton_A of the left legacy controller state.
	bool diagSuppressLeftX = false;
	// DIAG: the same, split by path: only the five /actions/interact actions, or only the legacy k_EButton_A bit.
	bool diagSuppressLeftXActions = false;
	bool diagSuppressLeftXLegacy = false;
	// DIAG: return an all-zero legacy controller state (still returning true) to applications that loaded a real
	// action manifest, like xrizer does. Candidate for the principled fix of the X button turning the player.
	bool diagSuppressAllLegacy = false;
};

extern Config oovr_global_configuration;
