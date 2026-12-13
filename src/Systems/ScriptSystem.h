#ifndef SCRIPTSYSTEM_H
#define SCRIPTSYSTEM_H

#include "../Components/ScriptComponent.h"
#include "../Components/TransformComponent.h"
#include "../Components/RigidBodyComponent.h"
#include "../Components/AnimationComponent.h"
#include "../Components/ProjectileEmitterComponent.h"
#include "../Components/AIComponent.h"
#include "../Components/HealthComponent.h"
#include "../Components/SpriteComponent.h"
#include "../Game/LevelLoader.h"
#include "../EventBus/EventBus.h"
#include "../Events/MusicEvent.h"
#include "../Utils/Projectile.h"
#include "../Utils/EntityGeometry.h"
#include "../TileMap/TileMap.h"
#include "../AssetStore/AssetStore.h"
#include "../Logger/Logger.h"	
#include "../ECS/ECS.h"
#include <tuple>
#include <random>

//delcaration of c++ function that will be binded with lua

std::tuple<double, double> GetEntityPosisiton(Entity entity)
{
	if (entity.HasComponent<TransformComponent>())
	{
		const auto transform = entity.GetComponent<TransformComponent>();
		return std::make_tuple(transform.position.x, transform.position.y);
	}
	else
	{
		Logger::Err("You trying to get positon of entity that has no transform component");
		return std::make_tuple(0.0, 0.0);
	}
}

std::tuple<double, double> GetEntityVelocity(Entity entity)
{
	if (entity.HasComponent<RigidBodyComponent>())
	{
		const auto rigid = entity.GetComponent<RigidBodyComponent>();
		return std::make_tuple(rigid.velocity.x, rigid.velocity.y);
	}
	else
	{
		Logger::Err("You trying to get velocity of entity that has no rigidbody component");
		return std::make_tuple(0.0, 0.0);
	}
}

std::tuple<double, double> GetEntityCenter(Entity entity) {
	if (entity.HasComponent<TransformComponent>() && entity.HasComponent<SpriteComponent>()) {
		glm::vec2 center = EntityCenter(entity.GetComponent<TransformComponent>(), entity.GetComponent<SpriteComponent>());
		return std::make_tuple(center.x, center.y);
	}
	else if (entity.HasComponent<TransformComponent>()) {
		return std::make_tuple(entity.GetComponent<TransformComponent>().position.x, entity.GetComponent<TransformComponent>().position.y);
	}
	else {
		Logger::Err("get_center: your entity do not have transform nor sprite return (0.0 , 0.0)");
		return std::make_tuple(0.0, 0.0);
	}
}

std::tuple<int, int>GetEntityHealth (Entity entity){
	if (entity.HasComponent<HealthComponent>()) {
		const auto& healthComp = entity.GetComponent<HealthComponent>();
		return std::make_tuple(healthComp.healthPoints, healthComp.maxHealthPoints);
	}
	else {
		Logger::Err("get_health: your entity: "+ std::to_string(entity.GetId()) +" do not have health component return (0, 1)");
		return std::make_tuple(0, 1);
	}
}

void SetEntityPosition(Entity entity, double x, double y)
{
	if (entity.HasComponent<TransformComponent>())
	{
		auto& transform = entity.GetComponent<TransformComponent>();
		transform.position.x = x;
		transform.position.y = y;
	}
	else
	{
		Logger::Err("Trying to set position of entity that do not have transform component");
	}
}

void SetSpriteAnimation(Entity entity, const std::string& assetId, int frames, int speedRate, bool onlyWhenMoving) {
	if (entity.HasComponent<SpriteComponent>() && entity.HasComponent<AnimationComponent>()) {
		auto& sprite = entity.GetComponent<SpriteComponent>();
		auto& animation = entity.GetComponent<AnimationComponent>();

		sprite.assetId = assetId;
		animation.numFrames = std::max(1, frames);
		animation.frameSpeedRate = std::max(1, speedRate);
		animation.onlyWhenMoving = onlyWhenMoving;
		animation.isAttacking = false;		//end the pose right now
		animation.walkAssetId = assetId;	//a pose ending later must not bring the old sheet back
		animation.startTime = SDL_GetTicks();
		sprite.srcRect.x = 0;
	}

	else {
		Logger::Err("set_sprite_animation: entity " + std::to_string(entity.GetId()) +
			" needs both a sprite and an animation component");
	}
}

void SetEmitterPaused(Entity entity, bool paused) {
	if (entity.HasComponent<ProjectileEmitterComponent>()) {
		entity.GetComponent<ProjectileEmitterComponent>().paused = paused;
	}
	else {
		Logger::Err("set_emitter_paused: entity " + std::to_string(entity.GetId()) + " has no projectile emitter");
	}
}

void SetEntityVelocity(Entity entity, double x, double y)
{
	if (entity.HasComponent<RigidBodyComponent>())
	{
		auto& rigidbody = entity.GetComponent<RigidBodyComponent>();
		rigidbody.velocity.x = x;
		rigidbody.velocity.y = y;
	}
	else
	{
		Logger::Err("Trying to set velocity of entity that do not have rigidbody component");
	}
}

void SetEntityAIPaused(Entity entity, bool paused) {
	if (entity.HasComponent<AIComponent>()) {
		auto& ai = entity.GetComponent<AIComponent>();
		ai.scriptControlsVelocity = paused;
	}
	else {
		Logger::Err("Trying to pause AI of entity that does not have an AI component");
	}
}

void SetEntityRotation(Entity entity, double angle)
{
	if (entity.HasComponent<TransformComponent>())
	{
		auto& transform = entity.GetComponent<TransformComponent>();
		transform.rotation = angle;
	}
	else
	{
		Logger::Err("Trying to set rotation of entity that do not have transform component");
	}
}

void SetAnimationFrame(Entity entity, int frame)
{
	if (entity.HasComponent<AnimationComponent>())
	{
		auto& animation = entity.GetComponent<AnimationComponent>();
		animation.currentFrame = frame;
	}
	else
	{
		Logger::Err("Trying to set animation frame of entity that do not have animation component");
	}
}

void SetProjectileVelocity(Entity entity, double x, double y)
{
	if (entity.HasComponent<ProjectileEmitterComponent>())
	{
		auto& projectile = entity.GetComponent<ProjectileEmitterComponent>();
		projectile.projectileVelocity.x = x;
		projectile.projectileVelocity.y = y;
	}
	else
	{
		Logger::Err("Trying to set velocity of projectile of entity that do not have projectileEmitterComponent component");
	}
}



class ScriptSystem
{
	public:
		ScriptSystem() = default;

		void CreateLuaBindings(sol::state& lua, Registry& registry,
			AssetStore& assetStore, const TileMap& tileMap, std::unique_ptr<EventBus>& eventBus,
			const std::unique_ptr<Registry>& registryOwner, const ItemDatabase& itemDatabase, const LootDatabase& lootDatabase)
		{
			//Create the entity user type so lua knows what is
			lua.new_usertype<Entity>(
				"entity",
				"get_id", &Entity::GetId,
				"destroy", &Entity::Kill,
				"has_tag", &Entity::HasTag,
				"belongs_to_group", &Entity::BelongsToGroup
				);

			//Create all the bindings between c++ and lua
			lua.set_function("get_position", GetEntityPosisiton);
			lua.set_function("get_velocity", GetEntityVelocity);
			lua.set_function("get_center", GetEntityCenter);
			lua.set_function("get_health", GetEntityHealth);
			lua.set_function("set_position", SetEntityPosition);
			lua.set_function("set_velocity", SetEntityVelocity);
			lua.set_function("set_rotation", SetEntityRotation);
			lua.set_function("set_animation_frame", SetAnimationFrame);
			lua.set_function("set_projectile_velocity", SetProjectileVelocity);
			lua.set_function("set_ai_paused", SetEntityAIPaused);
			lua.set_function("set_sprite_animation", SetSpriteAnimation);
			lua.set_function("set_emitter_paused", SetEmitterPaused);
			lua.set_function("play_music", [&eventBus](const std::string& musicId) {
				if (musicId.empty()) {
					Logger::Warn("play_music: no music id given (nil or \"\"), ignored - use stop_music to stop");
					return;
				}
				eventBus->EmitEvent<MusicEvent>(musicId, 0.0);
				});
			lua.set_function("stop_music", [&eventBus](double fadeSeconds) {
				eventBus->EmitEvent<MusicEvent>("", fadeSeconds);
				});
			lua.set_function("resume_music", [&eventBus](const std::string& musicId) {
				eventBus->EmitEvent<MusicEvent>(musicId, 0.0, true);
				});

			lua.set_function("set_ai_movement", [&tileMap](Entity entity, double speed, double stopTiles) {
				if (!entity.HasComponent<AIComponent>()) {
					Logger::Err("set_ai_movement: your entity: "+std::to_string(entity.GetId()) + " doest have ai");
					return;
				}
				auto& ai = entity.GetComponent<AIComponent>();
				ai.movementSpeed = speed;
				ai.stopRange = stopTiles * tileMap.TileWorldSize();
				});

			//roll_damage(caster, min, max): rolled and scaled by the caster's attack, like weapon shots
			lua.set_function("roll_damage", [this](Entity caster, int minDamage, int maxDamage) {return RollScaledDamage(caster, minDamage, maxDamage, rng);});

			//apply_buff(caster, source, { attack = 50, speed = 20 }, seconds)
			//a recast with the same source refreshes that buff instead of stacking a second one
			lua.set_function("apply_buff", [](Entity caster, const std::string& source, sol::table stats, double seconds) {
				if (!caster.IsAlive()) {
					Logger::Err("apply_buff: the caster is not alive");
					return;
				}
				if (seconds <= 0.0) {
					Logger::Warn("apply_buff: " + source + ": seconds must be above 0, skipped");
					return;
				}

				ActiveBuff buff;
				buff.source = source;
				buff.secondsLeft = seconds;

				for (const auto& [statKey, statValue] : stats) {
					if (statKey.get_type() != sol::type::string) {
						continue;
					}
					std::string statName = statKey.as<std::string>();
					int statIndex = SkillFromLuaName(statName);

					if (statIndex == -1) {
						Logger::Warn("apply_buff: " + source + ": unknown stat '" + statName + "', skipped");
						continue;
					}
					if (statValue.get_type() != sol::type::number) {
						Logger::Warn("apply_buff: " + source + ": '" + statName + "' is not a number, skipped");
						continue;
					}
					buff.amount[statIndex] = statValue.as<int>();
				}

				if (!caster.HasComponent<BuffComponent>()) {
					caster.AddComponent<BuffComponent>();
				}
				auto& buffs = caster.GetComponent<BuffComponent>().buffs;

				for (auto& existing : buffs) {
					if (existing.source == source) {
						existing = buff;		//refresh: new time and amounts
						return;
					}
				}
				buffs.push_back(buff);
				});

			//spawn_projectile{owner, x, y, velocity_x, velocity_y, damage, range_tiles | lifetime_seconds, texture}
			lua.set_function("spawn_projectile", [&registry, &assetStore, &tileMap](sol::table args) {
					sol::optional<Entity> owner = args["owner"];

					if (!owner || !owner->IsAlive()) {
						Logger::Err("spawn_projectile: the owner is missing or is not alive");
						return;
					}
					float x = args["x"].get_or(0.0f);
					float y = args["y"].get_or(0.0f);
					float velocityX = args["velocity_x"].get_or(0.0f);
					float velocityY = args["velocity_y"].get_or(0.0f);
					int damage = static_cast<int>(std::lround(args["damage"].get_or(1.0)));
					std::string texture = args["texture"].get_or(std::string("bullet-texture"));
					int lifetimeMs = static_cast<int>(std::lround(args["lifetime_seconds"].get_or(3.0) * 1000.0));

					const glm::vec2 velocity(velocityX, velocityY);
					const float speed = glm::length(velocity);

					sol::optional<double> rangeTiles = args["range_tiles"];
					if (rangeTiles && speed > 0.0f) {
						lifetimeMs = static_cast<int>(std::lround(*rangeTiles * tileMap.TileWorldSize() / speed * 1000.0));
					}

					SpawnProjectile(registry, assetStore, *owner, glm::vec2(x, y), velocity, damage, lifetimeMs, texture);
				});

			//spawn_entity(table): builds an entity from the same table as Level.entities
			//(e.g. twarog.twarog_chudy(x, y)) while the game runs, and returns it
			lua.set_function("spawn_entity", [&registryOwner, &tileMap, &itemDatabase, &lootDatabase](const sol::table& table) {
				return LevelLoader::CreateEntityFromTable(table, registryOwner, tileMap, itemDatabase, lootDatabase);
				});

			lua.set_function("get_player_center", [&registry]() {
				if (!registry.HasEntityWithTag("player")) {
					Logger::Err("get_player_center: you do not have eneity with a tag 'player'");
					return std::make_tuple(0.0f, 0.0f, false);
				}
				Entity player = registry.GetEntityByTag("player");
				if (player.HasComponent<TransformComponent>() && player.HasComponent<SpriteComponent>()) {
					glm::vec2 center = EntityCenter(player.GetComponent<TransformComponent>(), player.GetComponent<SpriteComponent>());
					return std::make_tuple(center.x, center.y, true);
				}
				
				Logger::Err("get_player_center: your player do not contain some of this components : transform , sprite");
				return std::make_tuple(0.0f, 0.0f, false);
				});


		}

		void Update(Registry& registry, double deltaTime, int ellapsedTime)
		{
			//loop all the entites with script component and invoke their lua function
			for (auto rawEntity : registry.Raw().view<ScriptComponent>())
			{
				Entity entity(rawEntity, &registry);
				auto& script = entity.GetComponent<ScriptComponent>();
				if (script.failed) {
					continue;
				}
				auto result = script.func(entity, deltaTime, ellapsedTime);
				if (!result.valid()) {
					sol::error err = result;
					Logger::Err("Script of entity " + std::to_string(entity.GetId()) + " stopped: " + err.what());
					script.failed = true;
				}
			}
		}

	private:
		std::mt19937 rng{ std::random_device{}() };
};


#endif