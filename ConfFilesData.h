/**************************************************************************
**   Copyright @ 2026 TOOTzoe.com
**   Special keywords: thor 12/02/2026 2026
**   Environment variables:
**
**
**
**   E-mail : toot@tootzeo.com
**   Tel    : 13802205042
**   Website: http://www.tootzoe.com
**
**************************************************************************/



#ifdef Q_CC_MSVC
#pragma execution_character_set("UTF-8")
#endif


//------------------------------------------------------------------------

#include <QString>

#ifndef CONFFILESDATA_H
#define CONFFILESDATA_H

/*  =================================== Win64  ================================================== */
// copied from Lyra game
static const QString ini_WindowsEngine = R"(

[/Script/Engine.Engine]
bUseFixedFrameRate=false

[ConsoleVariables]
dp.AllowScalabilityGroupsToChangeAtRuntime=1
; Enable PSOPrecaching
r.PSOPrecaching=1
; Support Dynamic Resolution on PC
r.DynamicRes.OperationMode=1
; Enable D3D12 ASD auto-registration (check published manifest every boot)
r.D3D12.AutoRegisterASD=2

[/Script/WindowsTargetPlatform.WindowsTargetSettings]
bForceHighDPIInGameMode=True
)";

static const QString ini_WindowsGame = R"(
[CommonInputPlatformSettings_Windows CommonInputPlatformSettings]
DefaultInputType=MouseAndKeyboard
bSupportsMouseAndKeyboard=True
bSupportsTouch=False
bSupportsGamepad=True
DefaultGamepadName=XSX
bCanChangeGamepadType=True
+ControllerData=/Game/UI/Foundation/Platform/Input/KeyboardMouse/CommonInput_KeyboardMouse.CommonInput_KeyboardMouse_C
+ControllerData=/Game/UI/Foundation/Platform/Input/GamepadXboxSeriesX/CommonInput_Gamepad_XSX.CommonInput_Gamepad_XSX_C
+ControllerData=/Game/UI/Foundation/Platform/Input/GamepadPS5/CommonInput_Gamepad_PS5.CommonInput_Gamepad_PS5_C

[/Script/CommonUI.CommonUISettings]
+PlatformTraits=(TagName="Platform.Trait.SupportsWindowedMode")
+PlatformTraits=(TagName="Platform.Trait.CanExitApplication")
+PlatformTraits=(TagName="Platform.Trait.SupportsChangingAudioOutputDevice")
+PlatformTraits=(TagName="Platform.Trait.SupportsBackgroundAudio")
+PlatformTraits=(TagName="Platform.Trait.Input.SupportsMouseAndKeyboard")
+PlatformTraits=(TagName="Platform.Trait.Input.HardwareCursor")
+PlatformTraits=(TagName="Platform.Trait.SingleOnlineUser")
+PlatformTraits=(TagName="Platform.Trait.NeedsBrightnessAdjustment")
+PlatformTraits=(TagName="Platform.Trait.ReplaySupport")
+PlatformTraits=(TagName="Platform.Trait.SupportsLatencyStats")
+PlatformTraits=(TagName="Platform.Trait.SupportsLatencyMarkers")
+PlatformTraits=(TagName="Platform.Trait.SupportsCustomDynamicResolution")
)";

static const QString ini_WindowsInput = R"(
[InputPlatformSettings_Windows InputPlatformSettings]
; input.DeviceMappingPolicy=1
)";

static const QString ini_WindowsScalability = R"(
[CommonInputPlatformSettings_Windows CommonInputPlatformSettings]
; bSupportsGamepad=True

)";
/*  =================================== Mac  ================================================== */
static const QString ini_MacEngine = R"(
[ConsoleVariables]
dp.AllowScalabilityGroupsToChangeAtRuntime=1
)";

static const QString ini_MacGame = R"(

[/Script/Engine.Engine]
bUseFixedFrameRate=false

[CommonInputPlatformSettings_Mac CommonInputPlatformSettings]
DefaultInputType=MouseAndKeyboard
bSupportsMouseAndKeyboard=True
bSupportsTouch=False
bSupportsGamepad=True
DefaultGamepadName=XSX
bCanChangeGamepadType=True
+ControllerData=/Game/UI/Foundation/Platform/Input/KeyboardMouse/CommonInput_KeyboardMouse.CommonInput_KeyboardMouse_C
+ControllerData=/Game/UI/Foundation/Platform/Input/GamepadXboxSeriesX/CommonInput_Gamepad_XSX.CommonInput_Gamepad_XSX_C
+ControllerData=/Game/UI/Foundation/Platform/Input/GamepadPS5/CommonInput_Gamepad_PS5.CommonInput_Gamepad_PS5_C

[/Script/CommonUI.CommonUISettings]
+PlatformTraits=(TagName="Platform.Trait.SupportsWindowedMode")
+PlatformTraits=(TagName="Platform.Trait.CanExitApplication")
+PlatformTraits=(TagName="Platform.Trait.SupportsBackgroundAudio")
+PlatformTraits=(TagName="Platform.Trait.Input.SupportsMouseAndKeyboard")
+PlatformTraits=(TagName="Platform.Trait.Input.HardwareCursor")
+PlatformTraits=(TagName="Platform.Trait.SingleOnlineUser")
+PlatformTraits=(TagName="Platform.Trait.NeedsBrightnessAdjustment")
+PlatformTraits=(TagName="Platform.Trait.ReplaySupport")
)";

static const QString ini_MacInput = R"(
[InputPlatformSettings_Mac InputPlatformSettings]
; input.DeviceMappingPolicy=1
)";

static const QString ini_MacScalability = R"(
[CommonInputPlatformSettings_Mac CommonInputPlatformSettings]
; bSupportsGamepad=True
)";

/*  =================================== Android  ================================================== */

static const QString ini_AndroidEngine = R"(
[OnlineSubsystem]
DefaultPlatformService=GooglePlay
NativePlatformService=GooglePlay
LocalPlatformName=AND

[OnlineSubsystemGooglePlay.Store]
bSupportsInAppPurchasing=true


[/Script/Engine.RendererSettings]
r.Mobile.VirtualTextures=False

[/Script/Engine.Engine]
bUseFixedFrameRate=True


[Core.Log]
;Global=All ; this will write super large log files
;LogOnline=Log
;LogBlueprintUserMessages=All

[ConsoleVariables]
dp.AllowScalabilityGroupsToChangeAtRuntime=1

; Audio Mixer Settings for Android:
au.DisableFiltering=0
au.DisableEnvelopeFollowing=1
au.DisableSourceEffects=0
au.BypassAudioPlugins=1
au.DisableReverbSubmix=1
au.DisableSubmixEffectEQ=1
au.DisableStoppingVoices=1
au.DecompressionThreshold=0.05
au.DisableBinauralSpatialization=1
au.RealtimeDecompressZeroDurationSounds=1
au.ForceSyncAudioDecodes=1
au.UnderrunTimeoutMSec=5
; tootzoe set GTSyncType to 1 for mobile
r.GTSyncType=1


)";

static const QString ini_AndroidGame = R"(
[CommonInputPlatformSettings_Android CommonInputPlatformSettings]
DefaultInputType=Touch
bSupportsMouseAndKeyboard=False
bSupportsGamepad=True
;@TODO: Android should default to Generic probably: DefaultGamepadName=Generic
DefaultGamepadName=XboxOne
bCanChangeGamepadType=True
bSupportsTouch=True
)";
static const QString ini_AndroidInput = R"(
[InputPlatformSettings_Android InputPlatformSettings]
input.DeviceMappingPolicy=1
)";

static const QString ini_AndroidScalability = R"(
[CommonInputPlatformSettings_IOS CommonInputPlatformSettings]
DefaultInputType=Touch
bSupportsMouseAndKeyboard=True
bSupportsTouch=True
bSupportsGamepad=True
;@TODO: iOS should default to Generic probably: DefaultGamepadName=Generic
DefaultGamepadName=XboxOne
bCanChangeGamepadType=True
)";

/*  =================================== IOS  ================================================== */
static const QString ini_IOSEngine = R"(
[OnlineSubsystem]
DefaultPlatformService=IOS
NativePlatformService=IOS
LocalPlatformName=IOS

[OnlineSubsystemIOS.Store]
bSupportsInAppPurchasing=true

[/Script/Engine.RendererSettings]
r.Mobile.VirtualTextures=False

[/Script/Engine.Engine]
bUseFixedFrameRate=false

[ConsoleVariables]
dp.AllowScalabilityGroupsToChangeAtRuntime=1

; Audio Mixer Settings for IOS:
au.DisableFiltering=0
au.DisableEnvelopeFollowing=1
au.DisableSourceEffects=0
au.BypassAudioPlugins=1
au.DisableReverbSubmix=1
au.DisableSubmixEffectEQ=1
au.DisableStoppingVoices=1
au.DecompressionThreshold=0.05
au.RealtimeDecompressZeroDurationSounds=1
au.DisableAudioSuspendOnAudioInterrupt=0
au.ForceSyncAudioDecodes=1
au.streamcache.DisableRetaining=1

; tootzoe set GTSyncType to 1 for mobile
r.GTSyncType=1

[Core.Log]
;Global=All ; this will write super large log files
;LogOnline=Log
;LogBlueprintUserMessages=All

)";

static const QString ini_IOSGame = R"(
[CommonInputPlatformSettings_IOS CommonInputPlatformSettings]
DefaultInputType=Touch
bSupportsMouseAndKeyboard=True
bSupportsTouch=True
bSupportsGamepad=True
;@TODO: iOS should default to Generic probably: DefaultGamepadName=Generic
DefaultGamepadName=XboxOne
bCanChangeGamepadType=True
)";
static const QString ini_IOSInput = R"(
[InputPlatformSettings_Android InputPlatformSettings]
; input.DeviceMappingPolicy=1
)";

static const QString ini_IOSScalability = R"(
; eye adaptation is necessary for the visuals
[PostProcessQuality@0]
r.EyeAdaptationQuality=2
[PostProcessQuality@1]
r.EyeAdaptationQuality=2
[PostProcessQuality@2]
r.EyeAdaptationQuality=2
[PostProcessQuality@3]
r.EyeAdaptationQuality=2

; Shadow settings ----------------------------

[ShadowQuality@0]
r.ShadowQuality=0

[ShadowQuality@1]
r.ShadowQuality=1
r.Shadow.MaxCSMResolution=2048
r.Shadow.CSM.MaxCascades=1

[ShadowQuality@2]
r.ShadowQuality=2
r.Shadow.MaxCSMResolution=2048
r.Shadow.CSM.MaxCascades=2

[ShadowQuality@3]
r.ShadowQuality=2
r.Shadow.MaxCSMResolution=2048
r.Shadow.CSM.MaxCascades=3
)";






#endif // CONFFILESDATA_H
