#ifndef RENDERHEALTHBARSYSTEM_H
#define RENDERHEALTHBARSYSTEM_H

#include "../ECS/ECS.h"
#include "../AssetStore/AssetStore.h"
#include "../Components/HealthComponent.h"
#include "../Components/TransformComponent.h"
#include "../Components/SpriteComponent.h"
#include "./BarText.h"

#include <SDL.h>
#include <string>

// Health bar with an "hp/max" caption under every entity that has health.
// Entities off screen are skipped before any text work, and captions come from a
// cache, so a texture is only made when a new number appears.
class RenderHealthBarSystem
{
	public:
		RenderHealthBarSystem() = default;

		void Update(Registry& registry, SDL_Renderer* renderer, std::unique_ptr<AssetStore>& assetStore, const SDL_Rect& camera)
		{
			captions.Trim();

			for (auto rawEntity : registry.Raw().view<HealthComponent, TransformComponent, SpriteComponent>())
			{
				Entity entity(rawEntity, &registry);

				const auto& transform = entity.GetComponent<TransformComponent>();
				const auto& sprite = entity.GetComponent<SpriteComponent>();
				const auto& health = entity.GetComponent<HealthComponent>();

				//Screen position first: off screen we stop here, before the caption is built.
				//The margin covers a bar widened by a long caption such as "8593/10000"
				const double spriteCenterX = transform.position.x + (sprite.width * transform.scale.x) / 2.0 - camera.x;
				const double healthBarY = (transform.position.y + sprite.height * transform.scale.y) - camera.y + 2;

				if (spriteCenterX < -OffScreenMargin || spriteCenterX > camera.w + OffScreenMargin ||
					healthBarY < -BarHeight || healthBarY > camera.h) {
					continue;
				}

				//(healthPoints isn't necessarily 0-100 - normalize against maxHealthPoints first)
				double healthPercent = (health.healthPoints / (double)health.maxHealthPoints) * 100.0;
				//overkill damage can push healthPoints negative for the one frame before
				//the entity is actually destroyed (Kill() is deferred) - clamp it
				healthPercent = healthPercent < 0.0 ? 0.0 : (healthPercent > 100.0 ? 100.0 : healthPercent);

				SDL_Color healthBarColor = { 0, 255, 0, 255 };			//green
				if (healthPercent < 30) {
					healthBarColor = { 255, 0, 0, 255 };				//red
				}
				else if (healthPercent < 70) {
					healthBarColor = { 255, 255, 0, 255 };				//yellow
				}

				const std::string healthText = std::to_string(health.healthPoints) + "/" + std::to_string(health.maxHealthPoints);
				const BarText::Caption* caption = captions.Get(renderer, assetStore, healthText);

				//Fixed size, and it only grows when the caption would otherwise be clipped
				int healthBarWidth = BarWidth;
				if (BarText::Width(caption) + 2 * TextPadding > healthBarWidth) {
					healthBarWidth = BarText::Width(caption) + 2 * TextPadding;
				}

				//centred under the sprite, so a widened bar grows evenly to both sides
				const double healthBarX = spriteCenterX - healthBarWidth / 2.0;

				SDL_Rect healthBarBackRectangle = {
					static_cast<int>(healthBarX),
					static_cast<int>(healthBarY),
					healthBarWidth,
					BarHeight
				};
				SDL_Rect healthBarRectangle = healthBarBackRectangle;
				healthBarRectangle.w = static_cast<int>(healthBarWidth * (healthPercent / 100.0));

				SDL_SetRenderDrawColor(renderer, 128, 128, 128, 255);
				SDL_RenderFillRect(renderer, &healthBarBackRectangle);

				SDL_SetRenderDrawColor(renderer, healthBarColor.r, healthBarColor.g, healthBarColor.b, 255);
				SDL_RenderFillRect(renderer, &healthBarRectangle);

				BarText::DrawCentered(renderer, caption, healthBarBackRectangle);
			}
		}

	private:
		BarText::CaptionCache captions;

		static constexpr int BarWidth = 70;				//the size every bar keeps unless its caption doesn't fit
		static constexpr int BarHeight = 12;
		static constexpr int TextPadding = 3;			//breathing room either side of the caption
		static constexpr double OffScreenMargin = 100.0;	//half of the widest bar a caption can make
	};

#endif // !RENDERHEALTHBARSYSTEM_H