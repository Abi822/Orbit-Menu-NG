#pragma once

#include "Config/Settings.h"
#include "Integration/ImGuiIcons/KeyIcons.h"
#include "UI/Graphics/GpuTexture.h"
#include "UI/OrbitMenu/Animation/Animation.h"
#include "UI/OrbitMenu/Content/Content.h"
#include "UI/OrbitMenu/Layout/Curve.h"
#include "UI/OrbitMenu/Icons/IconCache.h"
#include "UI/OrbitMenu/Layout/Layout.h"
#include "UI/OrbitMenu/MenuInput.h"
#include "UI/Skins/SkinImages.h"

namespace Orbit::UI::OrbitMenu
{
	struct Scene
	{
		const Config::Settings &settings;
		const MenuInput &input;
		const Motion &motion;
		const Content &content;
		const IconCache &icons;
		const Skins::SkinImages &skin;
		const Integration::ImGuiIcons::KeyIcons &keyIcons;
	};

	class Painter
	{
	public:
		Painter(ImDrawList &a_drawList, ImFont &a_font, ImVec2 a_display, const Scene &a_scene);
		void Paint() const;

	private:
		struct HintBar
		{
			std::size_t firstAction;
			std::size_t endAction;
			ImVec2 topLeft;
			ImVec2 size;
		};

		static constexpr std::size_t kEdgeSegments = 8;
		static constexpr float kSlotInnerRingInset = 6.0f;
		static constexpr float kHidden = 0.01f;
		float Scaled(float a_size) const;
		ImVec2 ScaledOffset(std::int32_t a_x, std::int32_t a_y) const;
		float TextSize(std::int32_t a_size) const;
		float LineThickness(float a_thickness) const;
		float SlotHover(int a_slot) const;
		float SlotGrowth(int a_slot) const;
		ImVec2 SlotCenter(int a_slot) const;
		float SlotRadius(int a_slot) const;
		float SlotAlpha(int a_slot) const;
		void Bend(int a_firstVertex, int a_controlsHintVertex) const;
		void TextAt(float a_size, ImVec2 a_topLeft, ImVec4 a_color, std::string_view a_text) const;
		void Text(float a_size, ImVec2 a_topCenter, ImVec4 a_color, const TextLine &a_line) const;
		void TextCentered(float a_size, ImVec2 a_center, ImVec4 a_color, const TextLine &a_line) const;
		void Line(ImVec2 a_from, ImVec2 a_to, ImU32 a_color, float a_thickness) const;
		void Image(const Graphics::CachedImage &a_image, ImVec2 a_center, float a_size, ImU32 a_color) const;
		void RotatedImage(const Graphics::CachedImage &a_image, ImVec2 a_center, ImVec2 a_up, ImVec2 a_right, ImU32 a_color) const;
		void DrawBackground() const;
		float ItemDescriptionBackgroundAlpha() const;
		void DrawItemDescriptionBackground() const;
		void DrawItemDescriptionHighlight(const Core::PerSlot<ImVec2> &a_outer) const;
		void DrawItemDescriptionIcon() const;
		void DrawItemDescription() const;
		void DrawPointer() const;
		void DrawSlots() const;
		void DrawSlot(int a_slot) const;
		std::vector<int> SlotsTopToBottom() const;
		bool IsHighlighted(int a_slot) const;
		void DrawSlotGlow(int a_slot) const;
		void DrawSlotBackground(int a_slot) const;
		void DrawSlotShape(int a_slot) const;
		void DrawSlotImage(int a_slot) const;
		void DrawSlotIcon(int a_slot) const;
		ImVec2 NameAt(int a_slot) const;
		void DrawSlotName(int a_slot) const;
		ImVec2 KeySide() const;
		void DrawSlotKey(int a_slot) const;
		void DrawSlotText(int a_slot, const TextLine &a_line, std::int32_t a_position, float a_size, ImVec4 a_color) const;
		void DrawHand(int a_slot) const;
		void DrawEquipped(int a_slot) const;
		void DrawNoSlotsText() const;
		float ControlsHintTextKeyWidth(const HintKey &a_key, float a_textSize) const;
		void DrawControlsHintTextKey(const HintKey &a_key, ImVec2 a_leftCenter, float a_textSize) const;
		void DrawControlsHintText() const;
		float ControlsHintIconKeyWidth(const HintKey &a_key, float a_textSize) const;
		void DrawControlsHintIconKey(const HintKey &a_key, ImVec2 a_leftCenter, float a_textSize) const;
		void DrawControlsHintIcon() const;
		float HintBarPadding(float a_padding, float a_height) const;
		std::vector<HintBar> HintBars(const std::vector<float> &a_actionWidths, float a_gap, float a_padding, float a_height) const;
		void DrawHintBar(ImVec2 a_topLeft, ImVec2 a_size) const;
		void DrawHintBarImage(const Graphics::CachedImage &a_image, ImVec2 a_topLeft, ImVec2 a_size) const;
		void DrawHintBarImagePart(const Graphics::CachedImage &a_image, int a_part, ImVec2 a_topLeft, ImVec2 a_size) const;
		void DrawControlsHint() const;
		std::vector<ImVec2> PageIndicatorSpots(ImVec2 a_across, ImVec2 a_down, float a_distance) const;
		void DrawPageIndicator() const;
		ImDrawList &_drawList;
		ImFont &_font;
		ImVec2 _display;
		const Scene &_scene;
		const Palette &_colors;
		Layout _layout;
		Curve _curve;
		float _alpha;
		int _mostHoveredSlot;
		float _hoverAmount;
		int _descriptionSlot;
		float _descriptionAlpha;
		bool _hasLastEquipped;
	};
}
