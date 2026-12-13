#ifndef BARTEXT_H
#define BARTEXT_H

#include "../AssetStore/AssetStore.h"
#include <SDL.h>
#include <memory>
#include <string>
#include <unordered_map>

// Shared text drawing for the health/mana/experience bars: the same font, the same
// missing-font guard, the same alpha handling, and the same caption cache.
namespace BarText{
	static constexpr const char* FontAssetId = "bar-font";

	// Alpha is spelled out on purpose: SDL_Color's three-value aggregate init leaves
	// a = 0, and blended text at zero alpha renders completely invisible.
	static constexpr SDL_Color TextColor = { 0, 0, 0, 255 };	//black

	// One rendered caption: its texture and size in pixels.
	struct Caption{
		SDL_Texture* texture = nullptr;
		int width = 0;
		int height = 0;
	};

	// Returns nullptr when the font was never loaded. The caller owns the texture.
	inline SDL_Texture* CreateTexture(SDL_Renderer* renderer, std::unique_ptr<AssetStore>& assetStore, const std::string& text){
		TTF_Font* font = assetStore->GetFont(FontAssetId);
		if (font == nullptr){
			return nullptr;
		}

		SDL_Surface* surface = TTF_RenderText_Blended(font, text.c_str(), TextColor);
		if (surface == nullptr){
			return nullptr;
		}

		SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
		SDL_FreeSurface(surface);
		return texture;
	}

	// Caption textures kept between frames, keyed by their text. Making a texture is the
	// expensive part of a bar (measured 2026-12-13: 0.15-1.4 ms each, the first one in a
	// frame the most), while looking one up costs microseconds - so a texture is made only
	// when a new number appears, not every frame.
	// It holds renderer textures: it must be emptied before SDL_DestroyRenderer
	// (Game::Destroy resets the bar systems that own one).
	class CaptionCache{
		public:
			CaptionCache() = default;

			//Owns SDL textures: a copy would destroy them twice
			CaptionCache(const CaptionCache&) = delete;
			CaptionCache& operator=(const CaptionCache&) = delete;

			~CaptionCache(){
				Clear();
			}

			// Call once at the start of a bar system's Update, before any Get. Emptying only
			// here keeps every pointer Get returns valid for the rest of that frame.
			void Trim(){
				if (captions.size() >= MaxCaptions){
					Clear();
				}
			}

			// The texture for this text, made on first use. nullptr when the font is missing,
			// so the bar is drawn without a caption.
			const Caption* Get(SDL_Renderer* renderer, std::unique_ptr<AssetStore>& assetStore, const std::string& text){
				auto it = captions.find(text);
				if (it != captions.end()){
					return &it->second;
				}

				SDL_Texture* texture = CreateTexture(renderer, assetStore, text);
				if (texture == nullptr){
					return nullptr;
				}

				Caption caption;
				caption.texture = texture;
				SDL_QueryTexture(texture, NULL, NULL, &caption.width, &caption.height);

				auto [inserted, added] = captions.emplace(text, caption);
				return &inserted->second;
			}

			void Clear(){
				for (auto& [text, caption] : captions){
					SDL_DestroyTexture(caption.texture);
				}
				captions.clear();
			}

		private:
			//Every new HP/mana number is a new entry; past this many the whole cache is dropped
			static constexpr size_t MaxCaptions = 512;
			std::unordered_map<std::string, Caption> captions;
		};

	// Width of a caption, 0 when there is none - a bar then keeps its fixed size.
	inline int Width(const Caption* caption){
		return caption != nullptr ? caption->width : 0;
	}

	// Draws the caption centred inside the bar rectangle.
	inline void DrawCentered(SDL_Renderer* renderer, const Caption* caption, const SDL_Rect& bar){
		if (caption == nullptr){
			return;
		}

		SDL_Rect destination = {
			static_cast<int>(bar.x + (bar.w - caption->width) / 2.0),
			static_cast<int>(bar.y + (bar.h - caption->height) / 2.0),
			caption->width,
			caption->height
		};
		SDL_RenderCopy(renderer, caption->texture, NULL, &destination);
	}

	// Draws the caption against the left edge of the bar, vertically centred.
	inline void DrawLeftAligned(SDL_Renderer* renderer, const Caption* caption, const SDL_Rect& bar, int padding){
		if (caption == nullptr){
			return;
		}

		SDL_Rect destination = {
			bar.x + padding,
			static_cast<int>(bar.y + (bar.h - caption->height) / 2.0),
			caption->width,
			caption->height
		};
		SDL_RenderCopy(renderer, caption->texture, NULL, &destination);
	}
}

#endif // !BARTEXT_H