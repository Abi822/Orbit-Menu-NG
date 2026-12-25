#include "UI/OrbitMenu/Icons/SwfIcon.h"

namespace Orbit::UI::OrbitMenu
{
	constexpr std::string_view kSkyUIItemIcons = "skyui/icons_item_psychosteve.swf";

	static float GetNumber(const RE::GFxValue &a_object, const char *a_name)
	{
		RE::GFxValue value;
		return a_object.GetMember(a_name, &value) && value.IsNumber() ? static_cast<float>(value.GetNumber()) : 0.0f;
	}

	static RE::GRectF GetBounds(RE::GFxValue &a_clip)
	{
		RE::GFxValue bounds;
		if (!a_clip.Invoke("getBounds", &bounds, &a_clip, 1) || !bounds.IsObject())
		{
			return {};
		}
		return {GetNumber(bounds, "xMin"), GetNumber(bounds, "yMin"), GetNumber(bounds, "xMax"), GetNumber(bounds, "yMax")};
	}

	static RE::GRenderer::Cxform GetColorTransform(std::uint32_t a_color)
	{
		RE::GRenderer::Cxform transform;
		for (const auto channel : {RE::GRenderer::Cxform::kR, RE::GRenderer::Cxform::kG, RE::GRenderer::Cxform::kB})
		{
			transform.matrix[channel][RE::GRenderer::Cxform::kMult] = 0.0f;
			transform.matrix[channel][RE::GRenderer::Cxform::kAdd] = static_cast<float>((a_color >> (16 - 8 * channel)) & 0xFF);
		}
		return transform;
	}

	static void ColorChildren(const RE::GFxValue &a_clip, const RE::GRenderer::Cxform &a_transform, int a_depth = 0)
	{
		constexpr int kMaxDepth = 8;
		if (a_depth >= kMaxDepth)
		{
			return;
		}
		std::vector<RE::GFxValue> children;
		a_clip.VisitMembers([&children](const char *, const RE::GFxValue &a_value)
							{
			if (a_value.IsDisplayObject())
			{
				children.push_back(a_value);
			} });
		for (auto &child : children)
		{
			child.SetCxform(a_transform);
			ColorChildren(child, a_transform, a_depth + 1);
		}
	}

	static void FitIntoFrame(RE::GFxValue &a_clip, const RE::GRectF &a_bounds, const RE::GRectF &a_frame)
	{
		const float longerSide = std::max(a_bounds.Width(), a_bounds.Height());
		const float scaleX = a_frame.Width() / longerSide;
		const float scaleY = a_frame.Height() / longerSide;
		const float x = (a_frame.left + a_frame.right) * 0.5f - (a_bounds.left + a_bounds.right) * 0.5f * scaleX;
		const float y = (a_frame.top + a_frame.bottom) * 0.5f - (a_bounds.top + a_bounds.bottom) * 0.5f * scaleY;

		RE::GFxValue::DisplayInfo info;
		info.SetPosition(x, y);
		info.SetScale(scaleX * 100.0, scaleY * 100.0);
		a_clip.SetDisplayInfo(info);
	}

	SwfIcon::SwfIcon(const Core::ItemIcon &a_icon, SwfFileCache &a_files)
	{
		if (a_icon.label.empty())
		{
			return;
		}
		const std::string source{a_icon.source.empty() ? kSkyUIItemIcons : a_icon.source};
		auto *file = a_files.LoadOnce(source);
		if (!file)
		{
			return;
		}

		RE::GPtr<RE::GFxMovieView> movie{file->CreateInstance(true, 0)};
		if (!movie)
		{
			return;
		}
		movie->Release();
		movie->SetViewScaleMode(RE::GFxMovieView::ScaleModeType::kExactFit);
		movie->SetBackgroundAlpha(0.0f);

		RE::GFxValue root;
		RE::GRectF bounds{};
		if (movie->GotoLabeledFrame(a_icon.label.c_str()))
		{
			movie->SetPlayState(RE::GFxMovie::PlayState::kStopped);
			movie->Advance(0.0f);
			if (movie->GetVariable(&root, "_root"))
			{
				bounds = GetBounds(root);
			}
		}
		const auto frame = file->GetFrameRect();
		if (bounds.IsEmpty() || frame.IsEmpty())
		{
			a_files.ReportMissingIcon(source, a_icon.label);
			return;
		}

		if (a_icon.color)
		{
			ColorChildren(root, GetColorTransform(*a_icon.color));
		}
		FitIntoFrame(root, bounds, frame);
		_movie = std::move(movie);
	}

	void SwfIcon::Render(int a_x, int a_y, int a_size, int a_targetWidth, int a_targetHeight) const
	{
		if (!_movie || a_size < 1)
		{
			return;
		}
		_movie->SetViewport(a_targetWidth, a_targetHeight, a_x, a_y, a_size, a_size);
		_movie->Display();
	}
}
