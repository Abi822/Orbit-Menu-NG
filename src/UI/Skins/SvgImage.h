#pragma once

struct NSVGimage;

namespace Orbit::UI::Skins
{
	class SvgImage
	{
	public:
		explicit SvgImage(const std::filesystem::path &a_file);
		float WidthPerHeight() const;
		std::vector<std::uint8_t> Rasterize(int a_width, int a_height) const;

	private:
		struct Delete
		{
			void operator()(NSVGimage *a_image) const;
		};

		std::unique_ptr<NSVGimage, Delete> _image;
	};
}
