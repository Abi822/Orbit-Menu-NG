#include "Config/Settings.h"
#include "Config/OrbitMenuIni.h"
#include "Input/KeyBinds.h"

namespace Orbit::Config
{
	static void CheckKey(std::uint32_t &a_key, std::uint32_t a_defaultKey, bool a_gamepad)
	{
		if (a_key != Input::kKeyBindNone && Input::IsGamepadBind(a_key) != a_gamepad)
		{
			a_key = a_defaultKey;
		}
	}

	static bool ReadDefaultsFile(Settings &a_settings)
	{
		OrbitMenuIni file;
		if (const SI_Error result = file.Load(OrbitMenuIni::kDefaultsPath); result < 0)
		{
			logger::error("Settings: {} could not be read, Ini error {}!", OrbitMenuIni::kDefaultsPath.string(), static_cast<int>(result));
			return false;
		}
		file.Read(a_settings);
		return true;
	}

	static void ReadUserFile(Settings &a_settings)
	{
		OrbitMenuIni file;
		if (const SI_Error result = file.Load(OrbitMenuIni::kUserPath); result < 0)
		{
			logger::warn("Settings: {} could not be read, Ini error {}, using the default settings!", OrbitMenuIni::kUserPath.string(), static_cast<int>(result));
			return;
		}
		file.Read(a_settings);
	}

	static void CreateUserFile(const Settings &a_settings)
	{
		OrbitMenuIni file;
		file.CopyDefaultsFile();
		file.Write(a_settings);
		if (file.SaveAs(OrbitMenuIni::kUserPath))
		{
			logger::info("Settings: Created {} with the default settings", OrbitMenuIni::kUserPath.string());
		}
	}

	void Settings::Clamp(const Settings &a_valueDefaults)
	{
		CheckKey(activationKey, a_valueDefaults.activationKey, false);
		CheckKey(gamepadActivationKey, a_valueDefaults.gamepadActivationKey, true);
		CheckKey(gamepadActivationModifierKey, a_valueDefaults.gamepadActivationModifierKey, true);
		mouseSensitivity = std::clamp(mouseSensitivity, kMinMouseSensitivity, kMaxMouseSensitivity);
		itemDescriptionToSlotDistance = std::clamp(itemDescriptionToSlotDistance, kMinItemDescriptionToSlotDistance, kMaxItemDescriptionToSlotDistance);
		slotToSlotDistance = std::clamp(slotToSlotDistance, kMinSlotToSlotDistance, kMaxSlotToSlotDistance);
		CheckKey(leftHandKey, a_valueDefaults.leftHandKey, false);
		CheckKey(rightHandKey, a_valueDefaults.rightHandKey, false);
		CheckKey(swapHandsKey, a_valueDefaults.swapHandsKey, false);
		CheckKey(gamepadLeftHandKey, a_valueDefaults.gamepadLeftHandKey, true);
		CheckKey(gamepadRightHandKey, a_valueDefaults.gamepadRightHandKey, true);
		CheckKey(gamepadSwapHandsKey, a_valueDefaults.gamepadSwapHandsKey, true);
		numberOfSlots = std::clamp(numberOfSlots, kMinNumberOfSlots, kMaxNumberOfSlots);
		CheckKey(addKey, a_valueDefaults.addKey, false);
		CheckKey(removeKey, a_valueDefaults.removeKey, false);
		CheckKey(addPageKey, a_valueDefaults.addPageKey, false);
		CheckKey(gamepadAddKey, a_valueDefaults.gamepadAddKey, true);
		CheckKey(gamepadRemoveKey, a_valueDefaults.gamepadRemoveKey, true);
		CheckKey(gamepadAddPageKey, a_valueDefaults.gamepadAddPageKey, true);
		for (std::size_t i = 0; i < slotKeys.size(); ++i)
		{
			CheckKey(slotKeys[i], a_valueDefaults.slotKeys[i], false);
		}
		numberOfPages = std::clamp(numberOfPages, kMinNumberOfPages, kMaxNumberOfPages);
		CheckKey(nextPageKey, a_valueDefaults.nextPageKey, false);
		CheckKey(previousPageKey, a_valueDefaults.previousPageKey, false);
		CheckKey(gamepadNextPageKey, a_valueDefaults.gamepadNextPageKey, true);
		CheckKey(gamepadPreviousPageKey, a_valueDefaults.gamepadPreviousPageKey, true);
		pageIndicatorX = std::clamp(pageIndicatorX, kMinPosition, kMaxPosition);
		pageIndicatorY = std::clamp(pageIndicatorY, kMinPosition, kMaxPosition);
		pageIndicatorRotation = std::clamp(pageIndicatorRotation, kMinPageIndicatorRotation, kMaxPageIndicatorRotation);
		pageIndicatorColumns = std::clamp(pageIndicatorColumns, kMinPageIndicatorColumns, kMaxNumberOfPages);
		pageIndicatorSpacing = std::clamp(pageIndicatorSpacing, kMinPageIndicatorSpacing, kMaxPageIndicatorSpacing);
		pageIndicatorSize = std::clamp(pageIndicatorSize, kMinPageIndicatorSize, kMaxPageIndicatorSize);
		CheckKey(nextItemKey, a_valueDefaults.nextItemKey, false);
		CheckKey(previousItemKey, a_valueDefaults.previousItemKey, false);
		CheckKey(gamepadNextItemKey, a_valueDefaults.gamepadNextItemKey, true);
		CheckKey(gamepadPreviousItemKey, a_valueDefaults.gamepadPreviousItemKey, true);
		slowMotionTimeSpeed = std::clamp(slowMotionTimeSpeed, kMinSlowMotionTimeSpeed, kMaxSlowMotionTimeSpeed);
		slowMotionFadeIn = std::clamp(slowMotionFadeIn, kMinSlowMotionFade, kMaxSlowMotionFade);
		slowMotionFadeOut = std::clamp(slowMotionFadeOut, kMinSlowMotionFade, kMaxSlowMotionFade);
		orbitMenuScale = std::clamp(orbitMenuScale, kMinOrbitMenuScale, kMaxOrbitMenuScale);
		positionX = std::clamp(positionX, kMinPosition, kMaxPosition);
		positionY = std::clamp(positionY, kMinPosition, kMaxPosition);
		curve = std::clamp(curve, kMinCurve, kMaxCurve);
		animationSpeed = std::clamp(animationSpeed, kMinAnimationSpeed, kMaxAnimationSpeed);
		slotSize = std::clamp(slotSize, kMinSlotSize, kMaxSlotSize);
		slotDistance = std::clamp(slotDistance, kMinSlotDistance, kMaxSlotDistance);
		slotIconSize = std::clamp(slotIconSize, kMinSlotIconSize, kMaxSlotIconSize);
		for (auto *position : {&slotIconX, &slotIconY, &slotNameX, &slotNameY})
		{
			*position = std::clamp(*position, kMinSlotPosition, kMaxSlotPosition);
		}
		slotNameTextSize = std::clamp(slotNameTextSize, kMinTextSize, kMaxTextSize);
		slotEmptyTextSize = std::clamp(slotEmptyTextSize, kMinTextSize, kMaxTextSize);
		noSlotsTextSize = std::clamp(noSlotsTextSize, kMinTextSize, kMaxTextSize);
		slotKeyTextSize = std::clamp(slotKeyTextSize, kMinTextSize, kMaxTextSize);
		slotKeyPosition = std::clamp(slotKeyPosition, 0, kLastSlotKeyPosition);
		handTextSize = std::clamp(handTextSize, kMinTextSize, kMaxTextSize);
		handPosition = std::clamp(handPosition, 0, kLastHandPosition);
		equippedTextSize = std::clamp(equippedTextSize, kMinTextSize, kMaxTextSize);
		equippedPosition = std::clamp(equippedPosition, 0, kLastEquippedPosition);
		itemDescriptionTitleTextSize = std::clamp(itemDescriptionTitleTextSize, kMinTextSize, kMaxTextSize);
		itemDescriptionTextSize = std::clamp(itemDescriptionTextSize, kMinTextSize, kMaxTextSize);
		itemIconDescriptionSize = std::clamp(itemIconDescriptionSize, kMinItemIconDescriptionSize, kMaxItemIconDescriptionSize);
		itemDescriptionBackgroundSize = std::clamp(itemDescriptionBackgroundSize, kMinItemDescriptionBackgroundSize, kMaxItemDescriptionBackgroundSize);
		for (auto *position : {&itemIconDescriptionX, &itemIconDescriptionY, &itemDescriptionTitleX, &itemDescriptionTitleY, &itemDescriptionTextX, &itemDescriptionTextY})
		{
			*position = std::clamp(*position, kMinItemDescriptionPosition, kMaxItemDescriptionPosition);
		}
		itemDescriptionTitleWidth = std::clamp(itemDescriptionTitleWidth, kMinItemDescriptionWidth, kMaxItemDescriptionWidth);
		itemDescriptionWidth = std::clamp(itemDescriptionWidth, kMinItemDescriptionWidth, kMaxItemDescriptionWidth);
		itemDescriptionLineSpacing = std::clamp(itemDescriptionLineSpacing, kMinItemDescriptionLineSpacing, kMaxItemDescriptionLineSpacing);
		pointerSize = std::clamp(pointerSize, kMinPointerSize, kMaxPointerSize);
		pointerDistance = std::clamp(pointerDistance, kMinPointerDistance, kMaxPointerDistance);
		pointerRotation = std::clamp(pointerRotation, kMinPointerRotation, kMaxPointerRotation);
		controlsHintTextSize = std::clamp(controlsHintTextSize, kMinTextSize, kMaxTextSize);
		controlsHintX = std::clamp(controlsHintX, kMinPosition, kMaxPosition);
		controlsHintY = std::clamp(controlsHintY, kMinPosition, kMaxPosition);
		controlsHintOverflowWidth = std::clamp(controlsHintOverflowWidth, kMinControlsHintOverflowWidth, kMaxControlsHintOverflowWidth);
		openingTime = std::clamp(openingTime, kMinAnimationTime, kMaxAnimationTime);
		menuSizeWhenOpening = std::clamp(menuSizeWhenOpening, kMinAnimationSize, kMaxAnimationSize);
		closingTime = std::clamp(closingTime, kMinAnimationTime, kMaxAnimationTime);
		menuSizeWhenClosing = std::clamp(menuSizeWhenClosing, kMinAnimationSize, kMaxAnimationSize);
		highlightSpeed = std::clamp(highlightSpeed, kMinHighlightSpeed, kMaxHighlightSpeed);
		highlightedSlotSize = std::clamp(highlightedSlotSize, kMinHighlightedSlotSize, kMaxHighlightedSlotSize);
		highlightedSlotBorderWidth = std::clamp(highlightedSlotBorderWidth, kMinHighlightedSlotBorderWidth, kMaxHighlightedSlotBorderWidth);
		slotIconBrightness = std::clamp(slotIconBrightness, kMinSlotIconBrightness, kMaxSlotIconBrightness);
		releaseToEquipHighlight = std::clamp(releaseToEquipHighlight, kMinReleaseToEquipHighlight, kMaxReleaseToEquipHighlight);
		smoothAnimationTime = std::clamp(smoothAnimationTime, kMinAnimationTime, kMaxAnimationTime);
		smoothAnimationSpread = std::clamp(smoothAnimationSpread, kMinSmoothAnimationSpread, kMaxSmoothAnimationSpread);
		highlightedSlotOffsetX = std::clamp(highlightedSlotOffsetX, kMinSlotPosition, kMaxSlotPosition);
		highlightedSlotOffsetY = std::clamp(highlightedSlotOffsetY, kMinSlotPosition, kMaxSlotPosition);
	}

	void Settings::CopySettings(const Settings &a_from)
	{
		activationKey = a_from.activationKey;
		gamepadActivationKey = a_from.gamepadActivationKey;
		gamepadActivationModifierKey = a_from.gamepadActivationModifierKey;
		toggleOrbitMenu = a_from.toggleOrbitMenu;
		useRightThumbStick = a_from.useRightThumbStick;
		mouseSensitivity = a_from.mouseSensitivity;
		itemDescriptionToSlotDistance = a_from.itemDescriptionToSlotDistance;
		slotToSlotDistance = a_from.slotToSlotDistance;
		fontPath = a_from.fontPath;
		fontTranslationPriority = a_from.fontTranslationPriority;
		languagePath = a_from.languagePath;
		useI4 = a_from.useI4;
		i4Path = a_from.i4Path;
		useImGuiIcons = a_from.useImGuiIcons;
		imGuiIconsPath = a_from.imGuiIconsPath;
		showHudMessages = a_from.showHudMessages;
	}

	void Settings::CopyDisplay(const Settings &a_from)
	{
		orbitMenuScale = a_from.orbitMenuScale;
		positionX = a_from.positionX;
		positionY = a_from.positionY;
		curve = a_from.curve;
		showBackground = a_from.showBackground;
		backgroundColor = a_from.backgroundColor;
		showHighlightColor = a_from.showHighlightColor;
		highlightColor = a_from.highlightColor;
		advancedHighlightColors = a_from.advancedHighlightColors;
		showSlotHighlightBorder = a_from.showSlotHighlightBorder;
		slotHighlightBorderColor = a_from.slotHighlightBorderColor;
		showSlotEquippedRing = a_from.showSlotEquippedRing;
		slotEquippedRingColor = a_from.slotEquippedRingColor;
		showSlotBorder = a_from.showSlotBorder;
		slotBorderColor = a_from.slotBorderColor;
		showSlotInnerRing = a_from.showSlotInnerRing;
		slotInnerRingColor = a_from.slotInnerRingColor;
		showSlotKeyBorder = a_from.showSlotKeyBorder;
		slotKeyBorderColor = a_from.slotKeyBorderColor;
		showItemDescriptionHighlight = a_from.showItemDescriptionHighlight;
		itemDescriptionHighlightColor = a_from.itemDescriptionHighlightColor;
		showItemDescriptionBorder = a_from.showItemDescriptionBorder;
		itemDescriptionBorderColor = a_from.itemDescriptionBorderColor;
		showItemDescriptionInnerBorder = a_from.showItemDescriptionInnerBorder;
		itemDescriptionInnerBorderColor = a_from.itemDescriptionInnerBorderColor;
		skinPath = a_from.skinPath;
	}

	void Settings::CopySlot(const Settings &a_from)
	{
		leftHandKey = a_from.leftHandKey;
		rightHandKey = a_from.rightHandKey;
		swapHandsKey = a_from.swapHandsKey;
		gamepadLeftHandKey = a_from.gamepadLeftHandKey;
		gamepadRightHandKey = a_from.gamepadRightHandKey;
		gamepadSwapHandsKey = a_from.gamepadSwapHandsKey;
		releaseToEquip = a_from.releaseToEquip;
		numberOfSlots = a_from.numberOfSlots;
		enableSlotAndPageRemoval = a_from.enableSlotAndPageRemoval;
		showSlotAndPageRemovalInControlsHint = a_from.showSlotAndPageRemovalInControlsHint;
		addKey = a_from.addKey;
		removeKey = a_from.removeKey;
		addPageKey = a_from.addPageKey;
		gamepadAddKey = a_from.gamepadAddKey;
		gamepadRemoveKey = a_from.gamepadRemoveKey;
		gamepadAddPageKey = a_from.gamepadAddPageKey;
		showEmptyPagesByDefault = a_from.showEmptyPagesByDefault;
		slotKeys = a_from.slotKeys;
		showSlotBackground = a_from.showSlotBackground;
		slotColor = a_from.slotColor;
		slotSize = a_from.slotSize;
		slotDistance = a_from.slotDistance;
		showSlotGlow = a_from.showSlotGlow;
		slotGlowColor = a_from.slotGlowColor;
		slotIconSize = a_from.slotIconSize;
		slotIconX = a_from.slotIconX;
		slotIconY = a_from.slotIconY;
		showSlotName = a_from.showSlotName;
		slotNameColor = a_from.slotNameColor;
		slotNameTextSize = a_from.slotNameTextSize;
		slotNameX = a_from.slotNameX;
		slotNameY = a_from.slotNameY;
		showSlotEmpty = a_from.showSlotEmpty;
		slotEmptyColor = a_from.slotEmptyColor;
		slotEmptyTextSize = a_from.slotEmptyTextSize;
		noSlotsColor = a_from.noSlotsColor;
		noSlotsTextSize = a_from.noSlotsTextSize;
		showSlotKeys = a_from.showSlotKeys;
		showSlotKeysOnController = a_from.showSlotKeysOnController;
		slotKeyColor = a_from.slotKeyColor;
		slotKeyBackgroundColor = a_from.slotKeyBackgroundColor;
		slotKeyTextSize = a_from.slotKeyTextSize;
		slotKeyPosition = a_from.slotKeyPosition;
		showHand = a_from.showHand;
		handColor = a_from.handColor;
		handTextSize = a_from.handTextSize;
		handPosition = a_from.handPosition;
		showEquipped = a_from.showEquipped;
		equippedColor = a_from.equippedColor;
		equippedTextSize = a_from.equippedTextSize;
		equippedPosition = a_from.equippedPosition;
	}

	void Settings::CopyItemDescription(const Settings &a_from)
	{
		showItemDescription = a_from.showItemDescription;
		itemDescriptionColor = a_from.itemDescriptionColor;
		itemDescriptionTitleTextSize = a_from.itemDescriptionTitleTextSize;
		itemDescriptionTextSize = a_from.itemDescriptionTextSize;
		showItemIconDescription = a_from.showItemIconDescription;
		itemIconDescriptionSize = a_from.itemIconDescriptionSize;
		showLastEquippedItem = a_from.showLastEquippedItem;
		showLastEquippedItemBackground = a_from.showLastEquippedItemBackground;
		showItemDescriptionBackground = a_from.showItemDescriptionBackground;
		showItemDescriptionBackgroundOnHighlight = a_from.showItemDescriptionBackgroundOnHighlight;
		itemDescriptionBackgroundColor = a_from.itemDescriptionBackgroundColor;
		itemDescriptionBackgroundSize = a_from.itemDescriptionBackgroundSize;
		staticItemDescription = a_from.staticItemDescription;
		itemIconDescriptionX = a_from.itemIconDescriptionX;
		itemIconDescriptionY = a_from.itemIconDescriptionY;
		itemDescriptionTitleX = a_from.itemDescriptionTitleX;
		itemDescriptionTitleY = a_from.itemDescriptionTitleY;
		itemDescriptionTitleWidth = a_from.itemDescriptionTitleWidth;
		itemDescriptionTextX = a_from.itemDescriptionTextX;
		itemDescriptionTextY = a_from.itemDescriptionTextY;
		itemDescriptionTextFollowsTitle = a_from.itemDescriptionTextFollowsTitle;
		itemDescriptionWidth = a_from.itemDescriptionWidth;
		itemDescriptionLineSpacing = a_from.itemDescriptionLineSpacing;
	}

	void Settings::CopyPointer(const Settings &a_from)
	{
		showPointer = a_from.showPointer;
		pointerColor = a_from.pointerColor;
		pointerSize = a_from.pointerSize;
		pointerDistance = a_from.pointerDistance;
		pointerRotation = a_from.pointerRotation;
	}

	void Settings::CopyControlsHint(const Settings &a_from)
	{
		showControlsHint = a_from.showControlsHint;
		controlsHintColor = a_from.controlsHintColor;
		showControlsHintBackgroundColor = a_from.showControlsHintBackgroundColor;
		controlsHintBackgroundColor = a_from.controlsHintBackgroundColor;
		showControlsHintButtonColor = a_from.showControlsHintButtonColor;
		controlsHintButtonColor = a_from.controlsHintButtonColor;
		showControlsHintIconColor = a_from.showControlsHintIconColor;
		controlsHintIconColor = a_from.controlsHintIconColor;
		useControlsHintBorder = a_from.useControlsHintBorder;
		controlsHintBorderColor = a_from.controlsHintBorderColor;
		useControlsHintRoundedBackground = a_from.useControlsHintRoundedBackground;
		showControlsHintInnerBorder = a_from.showControlsHintInnerBorder;
		controlsHintInnerBorderColor = a_from.controlsHintInnerBorderColor;
		controlsHintTextSize = a_from.controlsHintTextSize;
		controlsHintX = a_from.controlsHintX;
		controlsHintY = a_from.controlsHintY;
		controlsHintOverflowWidth = a_from.controlsHintOverflowWidth;
	}

	void Settings::CopyPages(const Settings &a_from)
	{
		enablePages = a_from.enablePages;
		showPagesInControlsHint = a_from.showPagesInControlsHint;
		numberOfPages = a_from.numberOfPages;
		nextPageKey = a_from.nextPageKey;
		previousPageKey = a_from.previousPageKey;
		gamepadNextPageKey = a_from.gamepadNextPageKey;
		gamepadPreviousPageKey = a_from.gamepadPreviousPageKey;
		showPageIndicator = a_from.showPageIndicator;
		pageIndicatorX = a_from.pageIndicatorX;
		pageIndicatorY = a_from.pageIndicatorY;
		pageIndicatorRotation = a_from.pageIndicatorRotation;
		pageIndicatorColumns = a_from.pageIndicatorColumns;
		pageIndicatorSpacing = a_from.pageIndicatorSpacing;
		pageIndicatorSize = a_from.pageIndicatorSize;
		pageIndicatorActiveColor = a_from.pageIndicatorActiveColor;
		pageIndicatorInactiveColor = a_from.pageIndicatorInactiveColor;
	}

	void Settings::CopyItemSlotStacking(const Settings &a_from)
	{
		enableItemSlotStacking = a_from.enableItemSlotStacking;
		showItemSlotStackingInControlsHint = a_from.showItemSlotStackingInControlsHint;
		nextItemKey = a_from.nextItemKey;
		previousItemKey = a_from.previousItemKey;
		gamepadNextItemKey = a_from.gamepadNextItemKey;
		gamepadPreviousItemKey = a_from.gamepadPreviousItemKey;
	}

	void Settings::CopySlowMotion(const Settings &a_from)
	{
		enableSlowMotion = a_from.enableSlowMotion;
		slowMotionTimeSpeed = a_from.slowMotionTimeSpeed;
		slowMotionFadeIn = a_from.slowMotionFadeIn;
		slowMotionFadeOut = a_from.slowMotionFadeOut;
	}

	void Settings::CopyAnimation(const Settings &a_from)
	{
		animationSpeed = a_from.animationSpeed;
		openingTime = a_from.openingTime;
		menuSizeWhenOpening = a_from.menuSizeWhenOpening;
		closingTime = a_from.closingTime;
		menuSizeWhenClosing = a_from.menuSizeWhenClosing;
		highlightSpeed = a_from.highlightSpeed;
		highlightedSlotSize = a_from.highlightedSlotSize;
		highlightedSlotBorderWidth = a_from.highlightedSlotBorderWidth;
		slotIconBrightness = a_from.slotIconBrightness;
		releaseToEquipHighlight = a_from.releaseToEquipHighlight;
		enableSmoothAnimation = a_from.enableSmoothAnimation;
		smoothAnimationTime = a_from.smoothAnimationTime;
		smoothAnimationSpread = a_from.smoothAnimationSpread;
		highlightedSlotOffsetX = a_from.highlightedSlotOffsetX;
		highlightedSlotOffsetY = a_from.highlightedSlotOffsetY;
	}

	SettingsStore &SettingsStore::Get()
	{
		static SettingsStore instance;
		return instance;
	}

	Settings SettingsStore::Snapshot() const
	{
		std::scoped_lock lock{_lock};
		return _settings;
	}

	Settings SettingsStore::Defaults() const
	{
		std::scoped_lock lock{_lock};
		return _defaults;
	}

	void SettingsStore::Set(Settings a_settings)
	{
		std::scoped_lock lock{_lock};
		a_settings.Clamp(_defaults);
		_settings = a_settings;
		++_changes;
	}

	void SettingsStore::SetNumberOfPages(std::int32_t a_numberOfPages)
	{
		std::scoped_lock lock{_lock};
		_settings.numberOfPages = std::clamp(a_numberOfPages, Settings::kMinNumberOfPages, Settings::kMaxNumberOfPages);
		++_changes;
	}

	void SettingsStore::Load()
	{
		Settings defaults;
		const bool haveDefaults = ReadDefaultsFile(defaults);
		defaults.Clamp(Settings{});

		Settings loaded = defaults;
		if (std::error_code error; std::filesystem::is_regular_file(OrbitMenuIni::kUserPath, error))
		{
			ReadUserFile(loaded);
		}
		else if (haveDefaults)
		{
			CreateUserFile(defaults);
		}
		loaded.Clamp(defaults);

		std::scoped_lock lock{_lock};
		_defaults = defaults;
		_settings = loaded;
		++_changes;
	}

	bool SettingsStore::Save() const
	{
		OrbitMenuIni file;
		if (file.Load(OrbitMenuIni::kUserPath) < 0)
		{
			file.CopyDefaultsFile();
		}
		file.Write(Snapshot());
		return file.SaveAs(OrbitMenuIni::kUserPath);
	}
}
