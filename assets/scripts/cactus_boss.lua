-- Cactus boss: its only attack is the projectile emitter set up as a shotgun - pellets
-- in a cone, aimed at the player, fired while it chases and the player is within attack_tiles.
-- Below summon_below health it calls cacti (cactus_enemies.lua) around itself, once.
-- Loaded with dofile from the level script, so every level load resets its state.

local cacti = dofile("./assets/scripts/cactus_enemies.lua")

local TILE = 16 * 4		-- tileSize * tileScale from luaLoadLevel1

local BOSS = {
	texture = "cactus-boss-idle",
	attack_texture = "cactus-boss-attack",
	bullet = "cactus-bullet",
	size = 16,			-- sprite frame px
	scale = 8,
	frames = 2,

	hp = 20000,
	xp = 10000,
	loot = "cactus_boss_table",

	-- shotgun (the emitter does the shooting)
	pellets = 3,
	spread_degrees = 30,		-- the whole cone, from the first pellet to the last
	shot_speed = 350,			-- px per second
	shot_seconds = 3,			-- bullet lifetime
	shot_every = 1.2,			-- seconds between volleys
	shot_damage = 150,			-- per pellet
	attack_tiles = 10,

	-- summon, once, the first frame at or below summon_below health
	summon_below = 0.50,
	summon_count = 6,
	summon_tiles = 3,			-- how far from the cactus centre they appear
	summon_difficulty = 2,		-- cactus_enemies.lua DIFFICULTY
}

local boss_state = {}	-- one entry per boss, by entity id; local = reset on every load


-- summon_count cacti evenly on a circle around the boss
local function summon(entity)
	if spawn_entity == nil then
		print("cactus_boss: spawn_entity is not bound in C++ yet, nothing summoned")
		return
	end

	local boss_x, boss_y = get_center(entity)
	local distance = BOSS.summon_tiles * TILE

	for i = 0, BOSS.summon_count - 1 do
		local angle = i * (2 * math.pi / BOSS.summon_count)
		local x = boss_x + math.cos(angle) * distance
		local y = boss_y + math.sin(angle) * distance
		spawn_entity(cacti.cactus(x, y, BOSS.summon_difficulty))
	end
end


local function update(entity, delta_time, elapsed_ms)
	local id = entity:get_id()
	local state = boss_state[id]
	if state == nil then
		state = { summoned = false }
		boss_state[id] = state
	end

	local hp, max_hp = get_health(entity)
	local ratio = hp / math.max(max_hp, 1)

	if not state.summoned and ratio <= BOSS.summon_below then
		state.summoned = true
		summon(entity)
	end
end


-- x, y is the centre (what the editor's placeables pass)
local function make(x, y)
	local half = BOSS.size * BOSS.scale / 2

	return {
		group = "enemies",
		components = {
			transform =
			{
				-- the transform wants the top-left corner
				position = { x = x - half, y = y - half },
				scale = { x = BOSS.scale, y = BOSS.scale },
				rotation = 0.0,
			},
			rigidbody =
			{
				velocity = { x = 0, y = 0 },
				mass = 50.0,
			},
			sprite =
			{
				texture_asset_id = BOSS.texture,
				width = BOSS.size,
				height = BOSS.size,
				layer = 8,
				fixed = false,
				src_rect_x = 0,
				src_rect_y = 0,
			},
			animation =
			{
				num_frames = BOSS.frames,
				speed_rate = 4,
				is_loop = true,
				only_when_moving = true,
				attack =
				{
					attack_texture_asset_id = BOSS.attack_texture,
					attack_frames = 2,
					attack_speed_rate = 2,
				},
			},
			boxcollider =
			{
				width = 8,
				height = 8,
				offset = { x = 4, y = 4 },
			},
			health =
			{
				health_points = BOSS.hp,
				max_health_points = BOSS.hp,
			},
			experience_reward =
			{
				experience = BOSS.xp,
			},
			sounds =
			{
				hurt = "enemy-hurt",
				death = "",
			},
			projectile_emitter =
			{
				-- only the length counts when aiming at the player: it is the bullet speed
				projectile_velocity = { x = BOSS.shot_speed, y = 0 },
				projectile_duration = BOSS.shot_seconds,
				repeat_frequency = BOSS.shot_every,
				projectile_damage = BOSS.shot_damage,
				aim_at_player = true,
				attack_range = BOSS.attack_tiles,
				friendly = false,
				projectile_texture = BOSS.bullet,
				pellet_count = BOSS.pellets,
				spread_degrees = BOSS.spread_degrees,
			},
			movement_type =
			{
				type = "ground",
			},
			on_update_script =
			{
				[0] = update,
			},
			ai = 
			{
				detection_range = 25, 
				stop_distance = 1.0, 
				leash_range = 140,
				move_speed = 100, 
				patrol_radius = 15, 
				patrol_pause = 2.0,
			},
			loot = { table = BOSS.loot },
			boss_music = { music = "cactus-fight", engage_tiles = 25 },
		}
	}
end

return { make = make }
