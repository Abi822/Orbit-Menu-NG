#include "UI/OrbitMenu/OrbitRenderer.h"
#include "Input/InputManager.h"
#include "UI/OrbitMenu/Layout.h"
#include "UI/OrbitMenu/Painter/Painter.h"

namespace Orbit::UI::OrbitMenu
{
	constexpr MenuInput kPreloadInput{.open = true, .justOpened = true};

	static int Pixels(float a_base, float a_pixelScale)
	{
		return static_cast<int>(std::ceil(a_base * a_pixelScale));
	}

	OrbitRenderer &OrbitRenderer::Get()
	{
		static auto *renderer = new OrbitRenderer;
		return *renderer;
	}

	void OrbitRenderer::LoadSkin()
	{
		_skin.Load(Config::SettingsStore::Get().Snapshot().skinPath);
	}

	void OrbitRenderer::PreloadContent(ImFont &a_font)
	{
		UpdateContent(a_font, kPreloadInput);
		_content.PreloadPageIcons(_settings, _skin);
	}

	void OrbitRenderer::PreloadImages(ImVec2 a_display)
	{
		UpdateImages(a_display, kPreloadInput.gamepad);
		_icons.Preload(_content.PageIcons());
	}

	void OrbitRenderer::Draw(ImDrawList &a_drawList, ImFont &a_font, ImVec2 a_display)
	{
		const auto input = _animation.Track(Input::InputManager::Get().GetSnapshot());
		UpdateContent(a_font, input);
		UpdateImages(a_display, input.gamepad);
		const int hovered = input.previewing ? _content.FirstFilledSlot() : input.hoveredSlot;
		if (!_animation.Animate(hovered, _settings.SlotCount(), _settings.animationSpeed))
		{
			return;
		}
		const Scene scene{_settings, input, _animation.GetMotion(), _content, _icons, _skinImages, _keyIcons};
		Painter{a_drawList, a_font, a_display, scene}.Paint();
	}

	bool OrbitRenderer::SyncSettings()
	{
		auto &store = Config::SettingsStore::Get();
		const auto changes = store.ChangeCount();
		if (changes == _seenSettingsChanges)
		{
			return false;
		}
		_seenSettingsChanges = changes;
		_settings = store.Snapshot();
		return true;
	}

	void OrbitRenderer::UpdateContent(ImFont &a_font, const MenuInput &a_input)
	{
		const bool settingsChanged = SyncSettings();
		if (settingsChanged)
		{
			_skin.Load(_settings.skinPath);
		}
		_content.Refresh(a_font, _settings, settingsChanged, _skin, a_input);
	}

	void OrbitRenderer::UpdateImages(ImVec2 a_display, bool a_gamepad)
	{
		const float pixelScale = Layout::ScreenScale(a_display) * _settings.orbitMenuScale;
		_skinImages.Update(_skin, pixelScale, _settings);
		_keyIcons.Update(_settings, _seenSettingsChanges.value_or(0), a_gamepad);
		const float slotIcon = static_cast<float>(_settings.slotIconSize) * (1.0f + Layout::kSlotHoverGrowth);
		const int pages = _settings.enablePages ? _settings.numberOfPages : 1;
		_icons.Update(_content.IconRequests(), _content.IconChangeCount(), _settings.SlotCount(), pages, Pixels(slotIcon, pixelScale), Pixels(static_cast<float>(_settings.itemIconDescriptionSize), pixelScale));
	}
}
