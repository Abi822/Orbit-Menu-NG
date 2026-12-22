#pragma once

#include "Core/Slots.h"

namespace Orbit::Config
{
	enum class SlotTextPosition : std::int32_t
	{
		kTopLeft,
		kTopMiddle,
		kTopRight,
		kBottomLeft,
		kBottomMiddle,
		kBottomRight,
		kNextToName
	};

	struct Settings
	{
		// Defaults come from OrbitMenu_Default.ini, then are overwritten by the user's OrbitMenu.ini.
		std::uint32_t activationKey{};
		std::uint32_t gamepadActivationKey{};
		std::uint32_t gamepadActivationModifierKey{};
		bool toggleOrbitMenu{};
		bool useRightStick{};
		float mouseSensitivity{};
		std::int32_t itemDescriptionToSlotDistance{};
		std::int32_t slotToSlotDistance{};
		bool releaseToEquip{};
		std::uint32_t leftHandKey{};
		std::uint32_t rightHandKey{};
		std::uint32_t swapHandsKey{};
		std::uint32_t gamepadLeftHandKey{};
		std::uint32_t gamepadRightHandKey{};
		std::uint32_t gamepadSwapHandsKey{};
		std::int32_t numberOfSlots{};
		bool enableSlotAndPageRemoval{};
		bool showSlotAndPageRemovalInControlsHint{};
		std::uint32_t addKey{};
		std::uint32_t removeKey{};
		std::uint32_t addPageKey{};
		std::uint32_t gamepadAddKey{};
		std::uint32_t gamepadRemoveKey{};
		std::uint32_t gamepadAddPageKey{};
		bool showEmptyPagesByDefault{};
		Core::PerSlot<std::uint32_t> slotKeys{};
		bool enablePages{};
		bool showPagesInControlsHint{};
		std::int32_t numberOfPages{};
		std::uint32_t nextPageKey{};
		std::uint32_t previousPageKey{};
		std::uint32_t gamepadNextPageKey{};
		std::uint32_t gamepadPreviousPageKey{};
		bool showPageIndicator{};
		std::int32_t pageIndicatorX{};
		std::int32_t pageIndicatorY{};
		std::int32_t pageIndicatorRotation{};
		std::int32_t pageIndicatorColumns{};
		std::int32_t pageIndicatorSpacing{};
		std::int32_t pageIndicatorSize{};
		std::uint32_t pageIndicatorActiveColor{};
		std::uint32_t pageIndicatorInactiveColor{};
		bool enableItemSlotStacking{};
		bool showItemSlotStackingInControlsHint{};
		std::uint32_t nextItemKey{};
		std::uint32_t previousItemKey{};
		std::uint32_t gamepadNextItemKey{};
		std::uint32_t gamepadPreviousItemKey{};
		bool enableSlowMotion{};
		float slowMotionTimeSpeed{};
		float slowMotionFadeIn{};
		float slowMotionFadeOut{};
		float orbitMenuScale{};
		std::int32_t positionX{};
		std::int32_t positionY{};
		std::int32_t curve{};
		float animationSpeed{};
		bool showBackground{};
		std::uint32_t backgroundColor{};
		bool showHighlightColor{};
		std::uint32_t highlightColor{};
		bool advancedHighlightColors{};
		bool showSlotHighlightBorder{};
		std::uint32_t slotHighlightBorderColor{};
		bool showSlotEquippedRing{};
		std::uint32_t slotEquippedRingColor{};
		bool showSlotBorder{};
		std::uint32_t slotBorderColor{};
		bool showSlotInnerRing{};
		std::uint32_t slotInnerRingColor{};
		bool showSlotKeyBorder{};
		std::uint32_t slotKeyBorderColor{};
		bool showItemDescriptionHighlight{};
		std::uint32_t itemDescriptionHighlightColor{};
		bool showItemDescriptionBorder{};
		std::uint32_t itemDescriptionBorderColor{};
		bool showItemDescriptionInnerBorder{};
		std::uint32_t itemDescriptionInnerBorderColor{};
		bool showSlotBackground{};
		std::uint32_t slotColor{};
		std::int32_t slotSize{};
		std::int32_t slotDistance{};
		bool showSlotGlow{};
		std::uint32_t slotGlowColor{};
		std::int32_t slotIconSize{};
		std::int32_t slotIconX{};
		std::int32_t slotIconY{};
		bool showSlotName{};
		std::uint32_t slotNameColor{};
		std::int32_t slotNameTextSize{};
		std::int32_t slotNameX{};
		std::int32_t slotNameY{};
		bool showSlotEmpty{};
		std::uint32_t slotEmptyColor{};
		std::int32_t slotEmptyTextSize{};
		std::uint32_t noSlotsColor{};
		std::int32_t noSlotsTextSize{};
		bool showSlotKeys{};
		bool showSlotKeysOnController{};
		std::uint32_t slotKeyColor{};
		std::uint32_t slotKeyBackgroundColor{};
		std::int32_t slotKeyTextSize{};
		std::int32_t slotKeyPosition{};
		bool showHand{};
		std::uint32_t handColor{};
		std::int32_t handTextSize{};
		std::int32_t handPosition{};
		bool showEquipped{};
		std::uint32_t equippedColor{};
		std::int32_t equippedTextSize{};
		std::int32_t equippedPosition{};
		bool showItemDescription{};
		std::uint32_t itemDescriptionColor{};
		std::int32_t itemDescriptionTitleTextSize{};
		std::int32_t itemDescriptionTextSize{};
		bool showItemIconDescription{};
		std::int32_t itemIconDescriptionSize{};
		bool showLastEquippedItem{};
		bool showLastEquippedItemBackground{};
		bool showItemDescriptionBackground{};
		bool showItemDescriptionBackgroundOnHighlight{};
		std::uint32_t itemDescriptionBackgroundColor{};
		std::int32_t itemDescriptionBackgroundSize{};
		bool staticItemDescription{};
		std::int32_t itemIconDescriptionX{};
		std::int32_t itemIconDescriptionY{};
		std::int32_t itemDescriptionTitleX{};
		std::int32_t itemDescriptionTitleY{};
		std::int32_t itemDescriptionTitleWidth{};
		std::int32_t itemDescriptionTextX{};
		std::int32_t itemDescriptionTextY{};
		bool itemDescriptionTextFollowsTitle{};
		std::int32_t itemDescriptionWidth{};
		float itemDescriptionLineSpacing{};
		bool showPointer{};
		std::uint32_t pointerColor{};
		std::int32_t pointerSize{};
		std::int32_t pointerDistance{};
		std::int32_t pointerRotation{};
		bool showControlsHint{};
		std::uint32_t controlsHintColor{};
		bool showControlsHintBackgroundColor{};
		std::uint32_t controlsHintBackgroundColor{};
		bool showControlsHintButtonColor{};
		std::uint32_t controlsHintButtonColor{};
		bool showControlsHintIconColor{};
		std::uint32_t controlsHintIconColor{};
		bool useControlsHintBorder{};
		std::uint32_t controlsHintBorderColor{};
		bool useControlsHintRoundedBackground{};
		bool showControlsHintInnerBorder{};
		std::uint32_t controlsHintInnerBorderColor{};
		std::int32_t controlsHintTextSize{};
		std::int32_t controlsHintX{};
		std::int32_t controlsHintY{};
		std::int32_t controlsHintOverflowWidth{};
		std::string skinPath;
		std::string fontPath;
		std::string fontTranslationPriority;
		std::string languagePath;
		bool useI4{};
		std::string i4Path;
		bool useImGuiIcons{};
		std::string imGuiIconsPath;
		bool showHudMessages{};
		static constexpr float kMinMouseSensitivity = 0.1f;
		static constexpr float kMaxMouseSensitivity = 5.0f;
		static constexpr std::int32_t kMinItemDescriptionToSlotDistance = 10;
		static constexpr std::int32_t kMaxItemDescriptionToSlotDistance = 1000;
		static constexpr std::int32_t kMinSlotToSlotDistance = 10;
		static constexpr std::int32_t kMaxSlotToSlotDistance = 500;
		static constexpr std::int32_t kMinNumberOfSlots = 1;
		static constexpr std::int32_t kMaxNumberOfSlots = Core::kMaxSlots;
		static constexpr std::int32_t kMinNumberOfPages = 2;
		static constexpr std::int32_t kMaxNumberOfPages = 15;
		static constexpr std::int32_t kMinPageIndicatorRotation = 0;
		static constexpr std::int32_t kMaxPageIndicatorRotation = 360;
		static constexpr std::int32_t kMinPageIndicatorColumns = 1;
		static constexpr std::int32_t kMinPageIndicatorSpacing = 0;
		static constexpr std::int32_t kMaxPageIndicatorSpacing = 100;
		static constexpr std::int32_t kMinPageIndicatorSize = 4;
		static constexpr std::int32_t kMaxPageIndicatorSize = 128;
		static constexpr float kMinSlowMotionTimeSpeed = 0.1f;
		static constexpr float kMaxSlowMotionTimeSpeed = 0.99f;
		static constexpr float kMinSlowMotionFade = 0.0f;
		static constexpr float kMaxSlowMotionFade = 1.0f;
		static constexpr float kMinOrbitMenuScale = 0.5f;
		static constexpr float kMaxOrbitMenuScale = 1.5f;
		static constexpr std::int32_t kMinPosition = -2880;
		static constexpr std::int32_t kMaxPosition = 2880;
		static constexpr std::int32_t kMinCurve = -30;
		static constexpr std::int32_t kMaxCurve = 30;
		static constexpr float kMinAnimationSpeed = 0.0f;
		static constexpr float kMaxAnimationSpeed = 2.0f;
		static constexpr std::int32_t kMinTextSize = 8;
		static constexpr std::int32_t kMaxTextSize = 32;
		static constexpr std::int32_t kMinSlotSize = 50;
		static constexpr std::int32_t kMaxSlotSize = 200;
		static constexpr std::int32_t kMinSlotDistance = 100;
		static constexpr std::int32_t kMaxSlotDistance = 800;
		static constexpr std::int32_t kMinSlotIconSize = 16;
		static constexpr std::int32_t kMaxSlotIconSize = 200;
		static constexpr std::int32_t kMinSlotPosition = -600;
		static constexpr std::int32_t kMaxSlotPosition = 600;
		static constexpr auto kLastSlotKeyPosition = static_cast<std::int32_t>(SlotTextPosition::kBottomRight);
		static constexpr auto kLastHandPosition = static_cast<std::int32_t>(SlotTextPosition::kNextToName);
		static constexpr auto kLastEquippedPosition = static_cast<std::int32_t>(SlotTextPosition::kNextToName);
		static constexpr std::int32_t kMinItemDescriptionBackgroundSize = 200;
		static constexpr std::int32_t kMaxItemDescriptionBackgroundSize = 1200;
		static constexpr std::int32_t kMinItemIconDescriptionSize = 16;
		static constexpr std::int32_t kMaxItemIconDescriptionSize = 128;
		static constexpr std::int32_t kMinItemDescriptionPosition = -600;
		static constexpr std::int32_t kMaxItemDescriptionPosition = 600;
		static constexpr std::int32_t kMinItemDescriptionWidth = 100;
		static constexpr std::int32_t kMaxItemDescriptionWidth = 1200;
		static constexpr std::int32_t kMinControlsHintOverflowWidth = 100;
		static constexpr std::int32_t kMaxControlsHintOverflowWidth = 3840;
		static constexpr float kMinItemDescriptionLineSpacing = 0.8f;
		static constexpr float kMaxItemDescriptionLineSpacing = 2.0f;
		static constexpr std::int32_t kMinPointerSize = 8;
		static constexpr std::int32_t kMaxPointerSize = 96;
		static constexpr std::int32_t kMinPointerDistance = -600;
		static constexpr std::int32_t kMaxPointerDistance = 600;
		static constexpr std::int32_t kMinPointerRotation = 0;
		static constexpr std::int32_t kMaxPointerRotation = 360;
		void Clamp(const Settings &a_valueDefaults);
		void CopyDisplay(const Settings &a_from);
		void CopySlot(const Settings &a_from);
		void CopyItemDescription(const Settings &a_from);
		void CopyPointer(const Settings &a_from);
		void CopyControlsHint(const Settings &a_from);
		void CopyPages(const Settings &a_from);
		void CopyItemSlotStacking(const Settings &a_from);
		void CopySlowMotion(const Settings &a_from);
		bool operator==(const Settings &) const = default;
	};

	class SettingsStore
	{
	public:
		static SettingsStore &Get();
		Settings Snapshot() const;
		Settings Defaults() const;
		void Set(Settings a_settings);
		void Load();
		bool Save() const;
		std::uint32_t ChangeCount() const { return _changes; }

	private:
		SettingsStore() = default;
		mutable std::mutex _lock;
		Settings _defaults;
		Settings _settings;
		std::atomic<std::uint32_t> _changes{0};
	};
}
