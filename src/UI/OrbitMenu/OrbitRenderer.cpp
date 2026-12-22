#include "UI/OrbitMenu/OrbitRenderer.h"
#include "Input/InputManager.h"
#include "UI/OrbitMenu/Layout.h"
#include "UI/OrbitMenu/Painter/Painter.h"

namespace Orbit::UI::OrbitMenu
{
	constexpr MenuInput kPreloadInput{.open = true, .justOpened = true};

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
		const auto input = _animation.Track(Input::InputManager::Get().Snapshot());
		UpdateContent(a_font, input);
		UpdateImages(a_display, input.gamepad);
		const int slotCount = _content.SlotCount();
		const int hovered = input.previewing ? _content.FirstFilledSlot() : input.hoveredSlot;
		if (!_animation.Animate(hovered < slotCount ? hovered : Core::kSlotNone, slotCount, _settings.animationSpeed))
		{
			return;
		}
		const Scene scene{_settings, input, _animation.GetMotion(), _content, _icons, _skinImages, _keyIcons};
		Painter{a_drawList, a_font, a_display, scene}.Paint();
	}

	bool OrbitRenderer::SyncSettings()
	{
		const auto changes = Config::SettingsStore::Get().ChangeCount();
		if (changes == _seenSettingsChanges)
		{
			return false;
		}
		_seenSettingsChanges = changes;
		_settings = Config::SettingsStore::Get().Snapshot();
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
		_icons.Update(_content.IconRequests(), _content.IconChangeCount(), pixelScale, _settings, _content.PageCount());
	}
}
